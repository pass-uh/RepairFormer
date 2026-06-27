#!/usr/bin/env python3

# Example:
# python train.py \
#   --train-file data/jsonl_boundary_oracle/train.jsonl \
#   --valid-file data/jsonl_boundary_oracle/val.jsonl \
#   --output-dir checkpoint \
#   --max-input-length 512 \
#   --max-target-length 512 \
#   --bf16 \
#   --use-gradient-checkpointing \
#   --use-lora \
#   --lora-r 8 \
#   --lora-alpha 16 \
#   --lora-dropout 0.1


from __future__ import annotations

import argparse
import configparser
import inspect
import io
import json
import math
import re
import sys
import time
import xml.etree.ElementTree as ET
from collections import defaultdict
from pathlib import Path

import matplotlib.pyplot as plt
import torch
from datasets import Dataset, DatasetDict, load_dataset
from transformers import RobertaTokenizer
from transformers import (
    AutoModelForSeq2SeqLM,
    AutoTokenizer,
    DataCollatorForSeq2Seq,
    EarlyStoppingCallback,
    Seq2SeqTrainer,
    Seq2SeqTrainingArguments,
    TrainerCallback,
    set_seed,
)

try:
    from peft import LoraConfig, TaskType, get_peft_model
    PEFT_AVAILABLE = True
except Exception:
    PEFT_AVAILABLE = False

try:
    from pycparser import CParser
    PYCPARSER_AVAILABLE = True
except Exception:
    PYCPARSER_AVAILABLE = False


def parse_args():
    parser = argparse.ArgumentParser(
        description="Train CodeT5 for boundary-localized input repair"
    )

    parser.add_argument("--train-file", type=str, default="data/jsonl_boundary_oracle/train.jsonl")
    parser.add_argument("--valid-file", type=str, default="data/jsonl_boundary_oracle/val.jsonl")

    parser.add_argument("--model-name", type=str, default="Salesforce/codet5-base")
    parser.add_argument("--output-dir", type=str, default="checkpoint")

    parser.add_argument("--max-input-length", type=int, default=512)
    parser.add_argument("--max-target-length", type=int, default=512)

    parser.add_argument("--use-sliding-window", action="store_true")
    parser.add_argument("--input-stride", type=int, default=256)
    parser.add_argument("--target-stride", type=int, default=256)

    parser.add_argument("--num-train-epochs", type=int, default=50)
    parser.add_argument("--per-device-train-batch-size", type=int, default=16)
    parser.add_argument("--per-device-eval-batch-size", type=int, default=16)

    parser.add_argument("--learning-rate", type=float, default=1e-4)
    parser.add_argument("--weight-decay", type=float, default=0.01)
    parser.add_argument("--warmup-ratio", type=float, default=0.05)
    parser.add_argument("--lr-scheduler-type", type=str, default="linear")

    parser.add_argument("--gradient-accumulation-steps", type=int, default=1)
    parser.add_argument("--max-grad-norm", type=float, default=1.0)

    parser.add_argument("--eval-steps", type=int, default=1000)
    parser.add_argument("--save-steps", type=int, default=1000)
    parser.add_argument("--logging-steps", type=int, default=10)

    parser.add_argument("--seed", type=int, default=42)

    parser.add_argument("--fp16", action="store_true")
    parser.add_argument("--bf16", action="store_true")
    parser.add_argument("--force-fp16", action="store_true")
    parser.add_argument("--use-gradient-checkpointing", action="store_true")

    parser.add_argument("--early-stopping-patience", type=int, default=3)

    parser.add_argument(
        "--allow-cpu",
        action="store_true",
        help="Allow CPU training if CUDA is unavailable.",
    )

    parser.add_argument("--use-lora", action="store_true", help="Enable LoRA fine tuning.")
    parser.add_argument("--lora-r", type=int, default=8)
    parser.add_argument("--lora-alpha", type=int, default=16)
    parser.add_argument("--lora-dropout", type=float, default=0.1)
    parser.add_argument(
        "--lora-target-modules",
        type=str,
        nargs="+",
        default=["q", "v"],
        help="Module names for LoRA. For T5 or ByT5, q and v are a common starting point.",
    )

    parser.add_argument(
        "--run-jsonl-sanity-check",
        action="store_true",
        help="Run the old full-file parser sanity check. Not recommended for boundary snippets.",
    )
    parser.add_argument(
        "--allow-token-truncation",
        action="store_true",
        help="Allow training even if tokenization would truncate boundary inputs or targets.",
    )
    parser.add_argument(
        "--boundary-marker",
        type=str,
        default="<BOUNDARY>",
        help="Marker that must appear in every boundary input.",
    )
    parser.add_argument(
        "--require-oracle-boundary-source",
        action="store_true",
        help="Require boundary_source=oracle in train/validation JSONL rows.",
    )

    return parser.parse_args()


def fmt_num(x):
    if x is None:
        return "None"
    if isinstance(x, float):
        if math.isnan(x):
            return "nan"
        if math.isinf(x):
            return "inf" if x > 0 else "-inf"
        return f"{x:.8e}"
    return str(x)


class TimingCallback(TrainerCallback):
    def __init__(self):
        self.train_start_time = None
        self.eval_times = []

    def on_train_begin(self, args, state, control, **kwargs):
        self.train_start_time = time.time()
        print("[INFO] Training loop started.", flush=True)

    def on_log(self, args, state, control, logs=None, **kwargs):
        if not logs:
            return

        parts = [f"[LOG] step={state.global_step}"]
        if state.epoch is not None:
            parts.append(f"epoch={state.epoch:.6f}")

        for key in sorted(logs.keys()):
            parts.append(f"{key}={fmt_num(logs[key])}")

        print(" | ".join(parts), flush=True)

    def on_save(self, args, state, control, **kwargs):
        print(f"[INFO] Checkpoint saved at step {state.global_step}.", flush=True)

    def on_evaluate(self, args, state, control, metrics=None, **kwargs):
        print(f"[INFO] Evaluation finished at step {state.global_step}.", flush=True)
        if metrics is not None:
            if "eval_runtime" in metrics:
                self.eval_times.append(
                    {
                        "step": int(state.global_step),
                        "epoch": float(state.epoch) if state.epoch is not None else None,
                        "eval_runtime_seconds": float(metrics["eval_runtime"]),
                        "eval_samples_per_second": float(metrics.get("eval_samples_per_second", 0.0)),
                        "eval_steps_per_second": float(metrics.get("eval_steps_per_second", 0.0)),
                    }
                )
            print("[INFO] Eval metrics:")
            for k in sorted(metrics.keys()):
                print(f"    {k}: {fmt_num(metrics[k])}", flush=True)

    def on_train_end(self, args, state, control, **kwargs):
        print("[INFO] Training loop finished.", flush=True)

    def get_total_train_time(self):
        if self.train_start_time is None:
            return None
        return time.time() - self.train_start_time


def save_json(path: Path, payload: dict | list):
    with path.open("w", encoding="utf-8") as f:
        json.dump(payload, f, indent=2, ensure_ascii=False)


def plot_losses(log_history: list[dict], output_dir: Path):
    plots_dir = output_dir / "plots"
    plots_dir.mkdir(parents=True, exist_ok=True)

    train_steps = []
    train_losses = []
    eval_steps = []
    eval_losses = []

    for row in log_history:
        if "loss" in row and "eval_loss" not in row:
            train_steps.append(row.get("step"))
            train_losses.append(row["loss"])

        if "eval_loss" in row:
            eval_steps.append(row.get("step"))
            eval_losses.append(row["eval_loss"])

    plt.figure(figsize=(10, 6))

    if train_steps:
        plt.plot(train_steps, train_losses, label="Train Loss")

    if eval_steps:
        plt.plot(eval_steps, eval_losses, label="Validation Loss")

    plt.xlabel("Step")
    plt.ylabel("Loss")
    plt.title("Train and Validation Loss")
    plt.legend()
    plt.grid(True, alpha=0.3)
    plt.tight_layout()

    plt.savefig(plots_dir / "loss_curve.png", dpi=200)
    plt.close()

    csv_path = plots_dir / "loss_curve_data.csv"
    with csv_path.open("w", encoding="utf-8") as f:
        f.write("type,step,loss\n")
        for s, l in zip(train_steps, train_losses):
            f.write(f"train,{s},{l}\n")
        for s, l in zip(eval_steps, eval_losses):
            f.write(f"valid,{s},{l}\n")


def print_gpu_status_or_exit(allow_cpu: bool):
    print("[INFO] Checking device status...", flush=True)
    cuda_available = torch.cuda.is_available()
    print(f"[INFO] torch.cuda.is_available(): {cuda_available}", flush=True)

    if cuda_available:
        device_count = torch.cuda.device_count()
        print(f"[INFO] CUDA device count: {device_count}", flush=True)
        for idx in range(device_count):
            props = torch.cuda.get_device_properties(idx)
            total_mem_gb = props.total_memory / (1024 ** 3)
            print(
                f"[INFO] GPU {idx}: {torch.cuda.get_device_name(idx)} | VRAM={total_mem_gb:.2f} GB",
                flush=True,
            )
        return

    print("[WARNING] CUDA is not available.", flush=True)
    if not allow_cpu:
        print("[ERROR] CUDA is unavailable. Use --allow-cpu only if you intentionally want CPU training.", flush=True)
        sys.exit(1)


def safe_from_pretrained_model(model_name: str):
    try:
        model = AutoModelForSeq2SeqLM.from_pretrained(
            model_name,
            use_safetensors=True,
        )
    except TypeError:
        model = AutoModelForSeq2SeqLM.from_pretrained(model_name)
    except Exception as e:
        print(f"[WARNING] First model load attempt failed: {e}", flush=True)
        print("[WARNING] Retrying without use_safetensors.", flush=True)
        model = AutoModelForSeq2SeqLM.from_pretrained(model_name)
    return model


def get_steps_per_epoch(num_examples: int, args) -> int:
    effective_batch_size = max(1, args.per_device_train_batch_size) * max(1, args.gradient_accumulation_steps)
    return max(1, math.ceil(num_examples / effective_batch_size))


def get_total_training_steps(num_examples: int, args) -> int:
    return get_steps_per_epoch(num_examples, args) * max(1, int(args.num_train_epochs))


def build_training_args(args, output_dir: Path, train_size: int):
    sig = inspect.signature(Seq2SeqTrainingArguments.__init__)
    valid_params = set(sig.parameters.keys())

    steps_per_epoch = get_steps_per_epoch(train_size, args)
    total_training_steps = get_total_training_steps(train_size, args)
    warmup_steps = int(total_training_steps * args.warmup_ratio)

    print(f"[INFO] Train size: {train_size}", flush=True)
    print(f"[INFO] Steps per epoch: {steps_per_epoch}", flush=True)
    print(f"[INFO] Total training steps: {total_training_steps}", flush=True)
    print(f"[INFO] Warmup steps: {warmup_steps}", flush=True)

    kwargs = {
        "output_dir": str(output_dir),
        "do_train": True,
        "do_eval": True,
        "save_strategy": "steps",
        "logging_strategy": "steps",
        "eval_steps": args.eval_steps,
        "save_steps": args.save_steps,
        "logging_steps": args.logging_steps,
        "num_train_epochs": args.num_train_epochs,
        "learning_rate": args.learning_rate,
        "weight_decay": args.weight_decay,
        "lr_scheduler_type": args.lr_scheduler_type,
        "per_device_train_batch_size": args.per_device_train_batch_size,
        "per_device_eval_batch_size": args.per_device_eval_batch_size,
        "gradient_accumulation_steps": args.gradient_accumulation_steps,
        "max_grad_norm": args.max_grad_norm,
        "predict_with_generate": False,
        "load_best_model_at_end": True,
        "metric_for_best_model": "eval_loss",
        "greater_is_better": False,
        "save_total_limit": 3,
        "fp16": args.fp16,
        "bf16": args.bf16,
        "report_to": "none",
        "seed": args.seed,
        "dataloader_pin_memory": torch.cuda.is_available(),
    }

    if "eval_strategy" in valid_params:
        kwargs["eval_strategy"] = "steps"
    elif "evaluation_strategy" in valid_params:
        kwargs["evaluation_strategy"] = "steps"

    if "warmup_steps" in valid_params:
        kwargs["warmup_steps"] = warmup_steps
    elif "warmup_ratio" in valid_params:
        kwargs["warmup_ratio"] = args.warmup_ratio

    if "overwrite_output_dir" in valid_params:
        kwargs["overwrite_output_dir"] = True

    if "save_safetensors" in valid_params:
        kwargs["save_safetensors"] = True

    filtered_kwargs = {k: v for k, v in kwargs.items() if k in valid_params}

    print("[INFO] Seq2SeqTrainingArguments accepted keys:", flush=True)
    for k in sorted(filtered_kwargs.keys()):
        print(f"    {k} = {filtered_kwargs[k]}", flush=True)

    return Seq2SeqTrainingArguments(**filtered_kwargs)


def build_trainer(
    model,
    training_args,
    train_dataset,
    eval_dataset,
    tokenizer,
    data_collator,
    callbacks,
):
    sig = inspect.signature(Seq2SeqTrainer.__init__)
    valid_params = set(sig.parameters.keys())

    kwargs = {
        "model": model,
        "args": training_args,
        "train_dataset": train_dataset,
        "eval_dataset": eval_dataset,
        "data_collator": data_collator,
        "compute_metrics": None,
        "callbacks": callbacks,
    }

    if "processing_class" in valid_params:
        kwargs["processing_class"] = tokenizer
    elif "tokenizer" in valid_params:
        kwargs["tokenizer"] = tokenizer

    filtered_kwargs = {k: v for k, v in kwargs.items() if k in valid_params}

    print("[INFO] Seq2SeqTrainer accepted keys:", flush=True)
    for k in sorted(filtered_kwargs.keys()):
        print(f"    {k}", flush=True)

    return Seq2SeqTrainer(**filtered_kwargs)


def check_dataset_columns(dataset):
    needed = {"input", "target"}
    train_cols = set(dataset["train"].column_names)
    valid_cols = set(dataset["validation"].column_names)

    if not needed.issubset(train_cols):
        raise ValueError(f"Train split must contain columns {needed}, found {train_cols}")
    if not needed.issubset(valid_cols):
        raise ValueError(f"Validation split must contain columns {needed}, found {valid_cols}")


def print_raw_sample(dataset):
    print("[INFO] Raw training sample preview:", flush=True)
    ex = dataset["train"][0]
    print(f"    input[:200]  = {repr(ex['input'][:200])}", flush=True)
    print(f"    target[:200] = {repr(ex['target'][:200])}", flush=True)


def validate_tokenized_sample(tokenized_dataset, tokenizer):
    ex = tokenized_dataset["train"][0]

    input_ids = ex["input_ids"]
    labels = ex["labels"]

    if not input_ids or len(input_ids) == 0:
        raise ValueError("Tokenized input_ids are empty.")
    if not labels or len(labels) == 0:
        raise ValueError("Tokenized labels are empty.")

    decoded_input = tokenizer.decode(input_ids, skip_special_tokens=True)
    safe_labels = [x for x in labels if x != -100]
    decoded_target = tokenizer.decode(safe_labels, skip_special_tokens=True)

    print("[INFO] Tokenized sample preview:", flush=True)
    print(f"    input token count  = {len(input_ids)}", flush=True)
    print(f"    label token count  = {len(labels)}", flush=True)
    print(f"    decoded input[:200]  = {repr(decoded_input[:200])}", flush=True)
    print(f"    decoded label[:200]  = {repr(decoded_target[:200])}", flush=True)

    non_ignored = sum(1 for x in labels if x != -100)
    if non_ignored == 0:
        raise ValueError("All label tokens are ignored. Training would produce useless loss.")


def validate_boundary_dataset(
    dataset,
    *,
    marker: str = "<BOUNDARY>",
    require_oracle_boundary_source: bool = False,
):
    for split_name in ("train", "validation"):
        if len(dataset[split_name]) == 0:
            raise ValueError(f"{split_name} split is empty.")

        missing_marker = 0
        multiple_markers = 0
        empty_targets = 0
        non_oracle_boundary_source = 0
        for ex in dataset[split_name]:
            marker_count = ex.get("input", "").count(marker)
            if marker_count == 0:
                missing_marker += 1
            elif marker_count > 1:
                multiple_markers += 1
            if not ex.get("target", ""):
                empty_targets += 1
            if require_oracle_boundary_source and ex.get("boundary_source") != "oracle":
                non_oracle_boundary_source += 1

        if missing_marker:
            raise ValueError(
                f"{split_name} has {missing_marker} rows without the {marker!r} marker."
            )
        if multiple_markers:
            raise ValueError(
                f"{split_name} has {multiple_markers} rows with more than one {marker!r} marker."
            )
        if empty_targets:
            raise ValueError(f"{split_name} has {empty_targets} rows with empty targets.")
        if non_oracle_boundary_source:
            raise ValueError(
                f"{split_name} has {non_oracle_boundary_source} rows where boundary_source is not 'oracle'."
            )


def enforce_no_token_truncation(train_stats: dict, valid_stats: dict, allow: bool):
    problems = []
    for stats in (train_stats, valid_stats):
        split = stats["split"]
        input_count = stats["examples_with_input_truncation_if_plain_cut"]
        target_count = stats["examples_with_target_truncation_if_plain_cut"]

        if input_count:
            problems.append(f"{split}: {input_count} inputs exceed max_input_length")
        if target_count:
            problems.append(f"{split}: {target_count} targets exceed max_target_length")

    if problems and not allow:
        joined = "; ".join(problems)
        raise ValueError(
            "Boundary dataset would be truncated during training: "
            f"{joined}. Regenerate with smaller token limits or pass --allow-token-truncation."
        )

    if problems:
        print("[WARNING] Token truncation allowed:", flush=True)
        for problem in problems:
            print(f"    {problem}", flush=True)


def maybe_fix_precision_flags(args):
    lower_name = args.model_name.lower()
    looks_like_t5 = "t5" in lower_name

    if looks_like_t5 and args.fp16 and not args.force_fp16:
        print("[WARNING] fp16 can be unstable for T5 or ByT5. Disabling fp16 automatically.", flush=True)
        args.fp16 = False

    if args.fp16 and args.bf16:
        raise ValueError("Choose only one of --fp16 or --bf16")

    if args.bf16 and not torch.cuda.is_available():
        print("[WARNING] bf16 requested but CUDA is unavailable. Disabling bf16.", flush=True)
        args.bf16 = False

    return args


def maybe_apply_lora(model, args):
    if not args.use_lora:
        print("[INFO] LoRA is disabled. Full model fine tuning will be used.", flush=True)
        return model

    if not PEFT_AVAILABLE:
        raise ImportError(
            "PEFT is not installed. Install it first, for example with: pip install peft"
        )

    print("[INFO] Applying LoRA...", flush=True)
    print(f"[INFO] LoRA target modules: {args.lora_target_modules}", flush=True)

    config = LoraConfig(
        task_type=TaskType.SEQ_2_SEQ_LM,
        inference_mode=False,
        r=args.lora_r,
        lora_alpha=args.lora_alpha,
        lora_dropout=args.lora_dropout,
        bias="none",
        target_modules=args.lora_target_modules,
    )

    model = get_peft_model(model, config)

    if hasattr(model, "print_trainable_parameters"):
        model.print_trainable_parameters()

    return model


def make_windows(token_ids, window_size, stride):
    if stride <= 0:
        raise ValueError("stride must be greater than 0")

    if len(token_ids) <= window_size:
        return [token_ids]

    windows = []
    start = 0

    while start < len(token_ids):
        end = start + window_size
        chunk = token_ids[start:end]
        if not chunk:
            break

        windows.append(chunk)

        if end >= len(token_ids):
            break

        start += stride

    return windows


def build_sliding_window_dataset(hf_dataset, tokenizer, args, split_name: str):
    rows = {
        "input_ids": [],
        "attention_mask": [],
        "labels": [],
    }

    stats = {
        "split": split_name,
        "original_examples": len(hf_dataset),
        "expanded_examples": 0,
        "examples_with_input_truncation_if_plain_cut": 0,
        "examples_with_target_truncation_if_plain_cut": 0,
        "examples_expanded_to_multiple_windows": 0,
        "max_input_tokens_seen": 0,
        "max_target_tokens_seen": 0,
        "sum_input_tokens_seen": 0,
        "sum_target_tokens_seen": 0,
        "sum_input_windows": 0,
        "sum_target_windows": 0,
    }

    for ex in hf_dataset:
        src = ex["input"]
        tgt = ex["target"]

        src_ids = tokenizer(
            src,
            add_special_tokens=True,
            truncation=False,
            verbose=False,
        )["input_ids"]
        tgt_ids = tokenizer(
            text_target=tgt,
            add_special_tokens=True,
            truncation=False,
            verbose=False,
        )["input_ids"]

        src_len = len(src_ids)
        tgt_len = len(tgt_ids)

        stats["max_input_tokens_seen"] = max(stats["max_input_tokens_seen"], src_len)
        stats["max_target_tokens_seen"] = max(stats["max_target_tokens_seen"], tgt_len)
        stats["sum_input_tokens_seen"] += src_len
        stats["sum_target_tokens_seen"] += tgt_len

        if src_len > args.max_input_length:
            stats["examples_with_input_truncation_if_plain_cut"] += 1
        if tgt_len > args.max_target_length:
            stats["examples_with_target_truncation_if_plain_cut"] += 1

        if args.use_sliding_window:
            src_windows = make_windows(src_ids, args.max_input_length, args.input_stride)
            tgt_windows = make_windows(tgt_ids, args.max_target_length, args.target_stride)
        else:
            src_windows = [src_ids[:args.max_input_length]]
            tgt_windows = [tgt_ids[:args.max_target_length]]

        stats["sum_input_windows"] += len(src_windows)
        stats["sum_target_windows"] += len(tgt_windows)

        num_pairs = min(len(src_windows), len(tgt_windows))

        if num_pairs > 1:
            stats["examples_expanded_to_multiple_windows"] += 1

        for i in range(num_pairs):
            chunk_input_ids = src_windows[i]
            chunk_labels = tgt_windows[i]

            rows["input_ids"].append(chunk_input_ids)
            rows["attention_mask"].append([1] * len(chunk_input_ids))
            rows["labels"].append(chunk_labels)

        stats["expanded_examples"] += num_pairs

    if stats["original_examples"] > 0:
        stats["avg_input_tokens_seen"] = stats["sum_input_tokens_seen"] / stats["original_examples"]
        stats["avg_target_tokens_seen"] = stats["sum_target_tokens_seen"] / stats["original_examples"]
        stats["avg_input_windows_per_original_example"] = stats["sum_input_windows"] / stats["original_examples"]
        stats["avg_target_windows_per_original_example"] = stats["sum_target_windows"] / stats["original_examples"]
        stats["avg_expanded_examples_per_original_example"] = stats["expanded_examples"] / stats["original_examples"]
        stats["input_truncation_rate_percent_if_plain_cut"] = 100.0 * stats["examples_with_input_truncation_if_plain_cut"] / stats["original_examples"]
        stats["target_truncation_rate_percent_if_plain_cut"] = 100.0 * stats["examples_with_target_truncation_if_plain_cut"] / stats["original_examples"]
    else:
        stats["avg_input_tokens_seen"] = 0.0
        stats["avg_target_tokens_seen"] = 0.0
        stats["avg_input_windows_per_original_example"] = 0.0
        stats["avg_target_windows_per_original_example"] = 0.0
        stats["avg_expanded_examples_per_original_example"] = 0.0
        stats["input_truncation_rate_percent_if_plain_cut"] = 0.0
        stats["target_truncation_rate_percent_if_plain_cut"] = 0.0

    tokenized_dataset = Dataset.from_dict(rows)
    return tokenized_dataset, stats


# ------------------------------------------------------------
# JSONL sanity check aligned with your validator logic
# ------------------------------------------------------------

def strip_format_prefix(text: str, fmt: str) -> str:
    prefix = f"{fmt}: "
    if text.startswith(prefix):
        return text[len(prefix):]
    return text


def validate_json_text(text: str) -> tuple[bool, str]:
    try:
        json.loads(text)
        return True, "valid"
    except json.JSONDecodeError as e:
        return False, f"JSON error: {str(e)[:120]}"
    except Exception as e:
        return False, f"Error: {str(e)[:120]}"


def validate_xml_text(text: str) -> tuple[bool, str]:
    try:
        ET.fromstring(text)
        return True, "valid"
    except ET.ParseError as e:
        return False, f"XML error: {str(e)[:120]}"
    except Exception as e:
        return False, f"Error: {str(e)[:120]}"


def validate_ini_text(text: str) -> tuple[bool, str]:
    try:
        parser = configparser.ConfigParser()
        parser.read_file(io.StringIO(text))
        return True, "valid"
    except configparser.Error as e:
        return False, f"INI error: {str(e)[:120]}"
    except Exception as e:
        return False, f"Error: {str(e)[:120]}"


def validate_dot_text(text: str) -> tuple[bool, str]:
    text = text.strip()

    if not text:
        return False, "Empty DOT file"

    if not (
        text.startswith("digraph")
        or text.startswith("graph")
        or text.startswith("strict")
    ):
        return False, "Missing digraph/graph/strict keyword at start"

    if "{" not in text or "}" not in text:
        return False, "Missing braces"

    stack = 0
    for ch in text:
        if ch == "{":
            stack += 1
        elif ch == "}":
            stack -= 1
            if stack < 0:
                return False, "Unmatched closing brace"

    if stack != 0:
        return False, f"Unbalanced braces (diff: {stack})"

    return True, "valid"


def validate_obj_text(text: str) -> tuple[bool, str]:
    valid_prefixes = {"v", "vt", "vn", "f", "o", "g", "s", "usemtl", "mtllib", "l"}

    has_any_structure = False

    for i, raw_line in enumerate(text.splitlines(), 1):
        line = raw_line.strip()
        if not line:
            continue

        if line.startswith("#"):
            continue

        parts = line.split()
        if not parts:
            continue

        prefix = parts[0]

        if prefix not in valid_prefixes:
            return False, f"Invalid OBJ prefix '{prefix}' at line {i}"

        has_any_structure = True

        if prefix == "v":
            if len(parts) < 4:
                return False, f"Vertex line too short at line {i}"
            try:
                for x in parts[1:4]:
                    float(x)
            except Exception:
                return False, f"Invalid vertex coordinates at line {i}"

        elif prefix == "vt":
            try:
                for x in parts[1:]:
                    float(x)
            except Exception:
                return False, f"Invalid texture coordinates at line {i}"

        elif prefix == "vn":
            if len(parts) != 4:
                return False, f"Normal line must have 3 values at line {i}"
            try:
                for x in parts[1:]:
                    float(x)
            except Exception:
                return False, f"Invalid normal coordinates at line {i}"

        elif prefix in {"f", "l"}:
            if len(parts) < 3:
                return False, f"Face/line statement too short at line {i}"

    if not has_any_structure:
        return False, "No recognizable OBJ statements found"

    return True, "valid"


def validate_lisp_text(text: str) -> tuple[bool, str]:
    stack = []
    in_string = False
    escape = False

    for ch in text:
        if ch == "\\" and in_string and not escape:
            escape = True
            continue

        if ch == '"' and not escape:
            in_string = not in_string

        if not in_string:
            if ch == "(":
                stack.append(ch)
            elif ch == ")":
                if not stack:
                    return False, "Unmatched closing parenthesis"

        if escape:
            escape = False
            continue

        if ch == ")" and stack and not in_string:
            stack.pop()

    if in_string:
        return False, "Unclosed string"

    if stack:
        return False, f"Unmatched opening parenthesis (count: {len(stack)})"

    return True, "valid"


def strip_c_comments(text: str) -> str:
    text = re.sub(r'//.*', '', text)
    text = re.sub(r'/\*.*?\*/', '', text, flags=re.DOTALL)
    return text


def strip_preprocessor_lines(text: str) -> str:
    lines = []
    for line in text.splitlines():
        if line.lstrip().startswith("#"):
            continue
        lines.append(line)
    return "\n".join(lines)


def validate_tinyc_balance_text(text: str) -> tuple[bool, str]:
    text = text.strip()
    if not text:
        return False, "Empty file"

    braces = 0
    parens = 0
    brackets = 0
    in_string = False
    in_char = False
    escape = False

    for ch in text:
        if in_string:
            if escape:
                escape = False
            elif ch == "\\":
                escape = True
            elif ch == '"':
                in_string = False
            continue

        if in_char:
            if escape:
                escape = False
            elif ch == "\\":
                escape = True
            elif ch == "'":
                in_char = False
            continue

        if ch == '"':
            in_string = True
        elif ch == "'":
            in_char = True
        elif ch == "{":
            braces += 1
        elif ch == "}":
            braces -= 1
            if braces < 0:
                return False, "Unmatched closing brace"
        elif ch == "(":
            parens += 1
        elif ch == ")":
            parens -= 1
            if parens < 0:
                return False, "Unmatched closing parenthesis"
        elif ch == "[":
            brackets += 1
        elif ch == "]":
            brackets -= 1
            if brackets < 0:
                return False, "Unmatched closing bracket"

    if in_string:
        return False, "Unclosed string"
    if in_char:
        return False, "Unclosed char literal"
    if braces != 0:
        return False, f"Unmatched braces (diff: {braces})"
    if parens != 0:
        return False, f"Unmatched parentheses (diff: {parens})"
    if brackets != 0:
        return False, f"Unmatched brackets (diff: {brackets})"

    signals = [";", "{", "}", "(", ")"]
    score = sum(1 for s in signals if s in text)
    if score < 2:
        return False, "Too little C-like structure"

    return True, "valid"


def validate_tinyc_text(text: str) -> tuple[bool, str]:
    cleaned = strip_preprocessor_lines(strip_c_comments(text))

    if PYCPARSER_AVAILABLE:
        try:
            parser = CParser()
            parser.parse(cleaned)
            return True, "valid by pycparser"
        except Exception:
            pass

    return validate_tinyc_balance_text(cleaned)


def validate_text_by_format(text: str, fmt: str) -> tuple[bool, str]:
    try:
        if fmt == "json":
            return validate_json_text(text)
        if fmt == "xml":
            return validate_xml_text(text)
        if fmt == "ini":
            return validate_ini_text(text)
        if fmt == "dot":
            return validate_dot_text(text)
        if fmt == "obj":
            return validate_obj_text(text)
        if fmt == "lisp":
            return validate_lisp_text(text)
        if fmt == "tinyc":
            return validate_tinyc_text(text)
        return False, f"Unknown format: {fmt}"
    except Exception as e:
        return False, f"Validation exception: {str(e)[:120]}"


def run_jsonl_sanity_check(split_name: str, dataset, logs_dir: Path):
    stats = defaultdict(lambda: {
        "rows": 0,
        "input_valid": 0,
        "input_invalid": 0,
        "target_valid": 0,
        "target_invalid": 0,
        "examples": [],
    })

    for idx, ex in enumerate(dataset, 1):
        fmt = ex.get("format")
        src = ex.get("input", "")
        tgt = ex.get("target", "")

        if fmt is None:
            continue

        src_clean = strip_format_prefix(src, fmt)
        tgt_clean = strip_format_prefix(tgt, fmt)

        input_ok, input_reason = validate_text_by_format(src_clean, fmt)
        target_ok, target_reason = validate_text_by_format(tgt_clean, fmt)

        stats[fmt]["rows"] += 1
        if input_ok:
            stats[fmt]["input_valid"] += 1
        else:
            stats[fmt]["input_invalid"] += 1

        if target_ok:
            stats[fmt]["target_valid"] += 1
        else:
            stats[fmt]["target_invalid"] += 1

        if (not input_ok or not target_ok) and len(stats[fmt]["examples"]) < 10:
            stats[fmt]["examples"].append(
                {
                    "row_index": idx,
                    "input_valid": input_ok,
                    "input_reason": input_reason,
                    "target_valid": target_ok,
                    "target_reason": target_reason,
                    "input_preview": src[:200],
                    "target_preview": tgt[:200],
                }
            )

    stats = dict(stats)

    print("\n" + "=" * 80)
    print(f"JSONL SANITY CHECK: {split_name}")
    print("=" * 80)
    for fmt in sorted(stats.keys()):
        s = stats[fmt]
        print(f"\n{fmt.upper()}:")
        print(f"  Rows          : {s['rows']}")
        print(f"  Input valid   : {s['input_valid']}")
        print(f"  Input invalid : {s['input_invalid']}")
        print(f"  Target valid  : {s['target_valid']}")
        print(f"  Target invalid: {s['target_invalid']}")
        if s["examples"]:
            print("  Sample problems:")
            for ex in s["examples"][:5]:
                print(f"    row {ex['row_index']}: input_valid={ex['input_valid']}, target_valid={ex['target_valid']}")
                if not ex["input_valid"]:
                    print(f"      input_reason : {ex['input_reason']}")
                if not ex["target_valid"]:
                    print(f"      target_reason: {ex['target_reason']}")

    save_json(logs_dir / f"{split_name}_jsonl_sanity_check.json", stats)
    return stats


def main():
    args = parse_args()
    args = maybe_fix_precision_flags(args)

    if args.max_target_length < args.max_input_length:
        print("[WARNING] max_target_length is smaller than max_input_length.", flush=True)
        print("[WARNING] For repair with insertions, this is usually not ideal.", flush=True)

    set_seed(args.seed)

    print("[INFO] Starting script...", flush=True)
    print(f"[INFO] Arguments: {vars(args)}", flush=True)

    print_gpu_status_or_exit(args.allow_cpu)

    output_dir = Path(args.output_dir)
    output_dir.mkdir(parents=True, exist_ok=True)

    logs_dir = output_dir / "logs"
    logs_dir.mkdir(parents=True, exist_ok=True)

    print("[INFO] Loading dataset...", flush=True)
    data_files = {
        "train": args.train_file,
        "validation": args.valid_file,
    }
    dataset = load_dataset("json", data_files=data_files)

    check_dataset_columns(dataset)
    validate_boundary_dataset(
        dataset,
        marker=args.boundary_marker,
        require_oracle_boundary_source=args.require_oracle_boundary_source,
    )

    print(
        f"[INFO] Dataset loaded. Train={len(dataset['train'])}, Validation={len(dataset['validation'])}",
        flush=True,
    )

    print_raw_sample(dataset)

    if args.run_jsonl_sanity_check:
        print(
            "[WARNING] --run-jsonl-sanity-check uses full-file validators and may reject boundary snippets.",
            flush=True,
        )
        run_jsonl_sanity_check("train", dataset["train"], logs_dir)
        run_jsonl_sanity_check("validation", dataset["validation"], logs_dir)

    print(f"[INFO] Loading tokenizer: {args.model_name}", flush=True)
    tokenizer = RobertaTokenizer.from_pretrained(args.model_name)
    tokenizer.model_max_length = 10**9
    print(f"[INFO] Loading model: {args.model_name}", flush=True)
    model = safe_from_pretrained_model(args.model_name)

    if args.use_gradient_checkpointing:
        print("[INFO] Enabling gradient checkpointing.", flush=True)
        model.gradient_checkpointing_enable()

    model = maybe_apply_lora(model, args)

    print(f"[INFO] Initial model parameter device: {next(model.parameters()).device}", flush=True)

    print("[INFO] Building tokenized datasets...", flush=True)
    train_tokenized, train_stats = build_sliding_window_dataset(dataset["train"], tokenizer, args, "train")
    valid_tokenized, valid_stats = build_sliding_window_dataset(dataset["validation"], tokenizer, args, "validation")

    tokenized_dataset = DatasetDict(
        {
            "train": train_tokenized,
            "validation": valid_tokenized,
        }
    )

    print("[INFO] Tokenization stats for train:")
    print(json.dumps(train_stats, indent=2, ensure_ascii=False), flush=True)

    print("[INFO] Tokenization stats for validation:")
    print(json.dumps(valid_stats, indent=2, ensure_ascii=False), flush=True)

    enforce_no_token_truncation(
        train_stats,
        valid_stats,
        allow=args.allow_token_truncation,
    )

    save_json(logs_dir / "train_window_stats.json", train_stats)
    save_json(logs_dir / "validation_window_stats.json", valid_stats)

    validate_tokenized_sample(tokenized_dataset, tokenizer)

    data_collator = DataCollatorForSeq2Seq(
        tokenizer=tokenizer,
        model=model,
        padding=True,
    )

    print("[INFO] Building training arguments...", flush=True)
    training_args = build_training_args(
        args=args,
        output_dir=output_dir,
        train_size=len(tokenized_dataset["train"]),
    )

    timing_callback = TimingCallback()

    print("[INFO] Building trainer...", flush=True)
    trainer = build_trainer(
        model=model,
        training_args=training_args,
        train_dataset=tokenized_dataset["train"],
        eval_dataset=tokenized_dataset["validation"],
        tokenizer=tokenizer,
        data_collator=data_collator,
        callbacks=[
            EarlyStoppingCallback(early_stopping_patience=args.early_stopping_patience),
            timing_callback,
        ],
    )

    print(f"[INFO] Model parameter device before trainer.train(): {next(trainer.model.parameters()).device}", flush=True)

    overall_start_time = time.time()

    print("[INFO] Starting trainer.train() ...", flush=True)
    try:
        train_result = trainer.train()
    except RuntimeError as e:
        print(f"[ERROR] RuntimeError during training: {e}", flush=True)
        err = str(e).lower()
        if "out of memory" in err:
            print("[ERROR] GPU memory issue. Reduce batch size, reduce max lengths, or use gradient checkpointing.", flush=True)
        if "nan" in err:
            print("[ERROR] NaN detected during training. Try lower LR, disable fp16, or use bf16.", flush=True)
        raise

    print("[INFO] trainer.train() finished.", flush=True)

    total_wall_time = time.time() - overall_start_time
    total_train_time = timing_callback.get_total_train_time()

    print("[INFO] Saving final model and tokenizer...", flush=True)
    trainer.save_model()
    tokenizer.save_pretrained(output_dir)

    print("[INFO] Running final validation evaluate() ...", flush=True)
    valid_metrics = trainer.evaluate()
    train_metrics = train_result.metrics

    print("[INFO] Writing logs...", flush=True)
    save_json(logs_dir / "train_metrics.json", train_metrics)
    save_json(logs_dir / "valid_metrics.json", valid_metrics)
    save_json(logs_dir / "eval_runtime_history.json", timing_callback.eval_times)
    save_json(logs_dir / "trainer_state_log.json", trainer.state.log_history)

    timing_summary = {
        "total_wall_time_seconds": total_wall_time,
        "total_wall_time_minutes": total_wall_time / 60.0,
        "total_train_time_seconds_from_callback": total_train_time,
        "total_train_time_minutes_from_callback": None if total_train_time is None else total_train_time / 60.0,
        "best_model_checkpoint": trainer.state.best_model_checkpoint,
        "best_metric": trainer.state.best_metric,
        "cuda_available": torch.cuda.is_available(),
        "gpu_name": torch.cuda.get_device_name(0) if torch.cuda.is_available() else None,
        "use_lora": args.use_lora,
        "lora_r": args.lora_r if args.use_lora else None,
        "lora_alpha": args.lora_alpha if args.use_lora else None,
        "lora_dropout": args.lora_dropout if args.use_lora else None,
        "lora_target_modules": args.lora_target_modules if args.use_lora else None,
        "use_sliding_window": args.use_sliding_window,
        "max_input_length": args.max_input_length,
        "max_target_length": args.max_target_length,
        "input_stride": args.input_stride if args.use_sliding_window else None,
        "target_stride": args.target_stride if args.use_sliding_window else None,
        "run_jsonl_sanity_check": args.run_jsonl_sanity_check,
        "boundary_marker": args.boundary_marker,
        "require_oracle_boundary_source": args.require_oracle_boundary_source,
    }
    save_json(logs_dir / "timing_summary.json", timing_summary)

    print("[INFO] Creating loss plot...", flush=True)
    plot_losses(trainer.state.log_history, output_dir)

    summary_text = [
        "Training finished.",
        f"Best checkpoint: {trainer.state.best_model_checkpoint}",
        f"Best validation loss: {trainer.state.best_metric}",
        f"Total wall time in minutes: {total_wall_time / 60.0:.2f}",
        f"CUDA available: {torch.cuda.is_available()}",
        f"LoRA enabled: {args.use_lora}",
        f"Sliding window enabled: {args.use_sliding_window}",
        f"Max input length: {args.max_input_length}",
        f"Max target length: {args.max_target_length}",
        f"JSONL sanity check enabled: {args.run_jsonl_sanity_check}",
        f"Boundary marker: {args.boundary_marker}",
        f"Require oracle boundary source: {args.require_oracle_boundary_source}",
    ]
    if torch.cuda.is_available():
        summary_text.append(f"GPU name: {torch.cuda.get_device_name(0)}")

    with (logs_dir / "summary.txt").open("w", encoding="utf-8") as f:
        f.write("\n".join(summary_text) + "\n")

    print("[INFO] Finished successfully.", flush=True)
    print(f"[INFO] Outputs saved to: {output_dir}", flush=True)
    print(f"[INFO] Logs saved to: {logs_dir}", flush=True)
    print(f"[INFO] Plots saved to: {output_dir / 'plots'}", flush=True)


if __name__ == "__main__":
    main()
