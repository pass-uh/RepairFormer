#!/usr/bin/env python3
"""
Boundary-based iterative inference for repair.

Reads broken files, identifies error boundaries using binary search,
performs inference on boundary regions only, validates with oracle,
and repeats until file is valid or max iterations reached.

Example:
python inference.py \
  --model-dir checkpoint \
  --base-model Salesforce/codet5-base \
  --test-dir data/test/invalid \
  --output-dir outputs/boundary_inference2
"""

from __future__ import annotations

import argparse
import json
import math
import sys
import time
import csv
from collections import defaultdict
from dataclasses import dataclass
from pathlib import Path
from typing import Optional, Tuple
import sqlite3

try:
    import psutil
    PSUTIL_AVAILABLE = True
except ImportError:
    PSUTIL_AVAILABLE = False

import torch
from transformers import AutoModelForSeq2SeqLM, AutoTokenizer, set_seed

try:
    from peft import PeftModel
    PEFT_AVAILABLE = True
except Exception:
    PEFT_AVAILABLE = False

try:
    from oracle import validate, resolve_format_command, FORMAT_COMMANDS
    ORACLE_AVAILABLE = True
except Exception:
    ORACLE_AVAILABLE = False
    FORMAT_COMMANDS = {}

try:
    from Levenshtein import distance as lev_distance
    LEVENSHTEIN_AVAILABLE = True
except Exception:
    LEVENSHTEIN_AVAILABLE = False


@dataclass
class BoundaryRepairMetrics:
    filename: str
    format_type: str
    input_size: int
    
    # Time metrics (seconds)
    runtime_total: float = 0.0
    runtime_inference_only: float = 0.0
    runtime_oracle_total: float = 0.0
    runtime_stringify: float = 0.0
    runtime_boundary_detection: float = 0.0
    
    # Memory metrics (MB)
    memory_peak: float = 0.0
    memory_initial: float = 0.0
    
    # Repair metrics
    num_repair_iterations: int = 0
    repaired: bool = False
    input_valid_initial: bool = False
    final_valid: bool = False
    final_size: int = 0
    num_generation_calls: int = 0
    max_prompt_tokens_raw: int = 0
    max_prompt_tokens_used: int = 0
    prompts_over_limit: int = 0
    
    # Distance metrics
    levenshtein_distance: float = 0.0
    num_modifications: int = 0
    
    def to_dict(self) -> dict:
        return {
            "filename": self.filename,
            "format_type": self.format_type,
            "input_size": self.input_size,
            "final_size": self.final_size,
            "runtime_total": self.runtime_total,
            "runtime_inference_only": self.runtime_inference_only,
            "runtime_oracle_total": self.runtime_oracle_total,
            "runtime_stringify": self.runtime_stringify,
            "runtime_boundary_detection": self.runtime_boundary_detection,
            "memory_peak": self.memory_peak,
            "memory_initial": self.memory_initial,
            "num_repair_iterations": self.num_repair_iterations,
            "repaired": self.repaired,
            "input_valid_initial": self.input_valid_initial,
            "final_valid": self.final_valid,
            "num_generation_calls": self.num_generation_calls,
            "max_prompt_tokens_raw": self.max_prompt_tokens_raw,
            "max_prompt_tokens_used": self.max_prompt_tokens_used,
            "prompts_over_limit": self.prompts_over_limit,
            "levenshtein_distance": self.levenshtein_distance,
            "num_modifications": self.num_modifications,
        }


@dataclass
class CandidateSelection:
    prediction: str
    spliced_text: str
    oracle_status: str | None
    new_boundary: int | None
    boundary_improvement: int | None
    made_progress: bool
    full_repair: bool
    oracle_runtime: float = 0.0


def parse_args():
    parser = argparse.ArgumentParser(
        description="Boundary-based iterative inference for structured data repair"
    )

    parser.add_argument(
        "--model-dir",
        type=str,
        default="checkpoint",
    )
    parser.add_argument("--test-dir", type=str, default="data/test/invalid")
    parser.add_argument("--output-dir", type=str, required=True)

    parser.add_argument("--base-model", type=str, default="Salesforce/codet5-base")
    parser.add_argument("--max-input-length", type=int, default=512)
    parser.add_argument("--max-new-tokens", type=int, default=512)

    parser.add_argument("--num-beams", type=int, default=2)
    parser.add_argument("--num-return-sequences", type=int, default=2)
    parser.add_argument("--max-output-to-check", type=int, default=2)

    parser.add_argument("--do-sample", action="store_true")
    parser.add_argument("--temperature", type=float, default=1.0)
    parser.add_argument("--top-p", type=float, default=1.0)

    parser.add_argument("--device", type=str, default=None)
    parser.add_argument("--fp16", action="store_true")
    parser.add_argument("--bf16", action="store_true")
    parser.add_argument("--seed", type=int, default=42)

    parser.add_argument("--max-repair-iterations", type=int, default=2)
    parser.add_argument("--boundary-context-ratio", type=float, default=0.1)
    # Used only by char-based fallback if token-offset extraction fails.
    parser.add_argument("--min-boundary-context", type=int, default=0)
    parser.add_argument("--boundary-before-tokens", type=int, default=240)
    parser.add_argument("--boundary-after-tokens", type=int, default=240)
    parser.add_argument("--boundary-token-gap", type=int, default=32)

    parser.add_argument("--marker", type=str, default="<BOUNDARY>")
    parser.add_argument("--add-repair-prefix", action="store_true")
    parser.add_argument("--repair-prefix-text", type=str, default="repair: ")

    parser.add_argument("--skip-oracle", action="store_true")
    parser.add_argument("--mutations-db", type=str, default=None,
                        help="Path to sqlite .db with a `mutations` table to use as input instead of files")
    parser.add_argument("--auto-detect-mutations-db", action="store_true",
                        help="Auto-detect epsilonrepair artifact mutation DBs when --mutations-db is not set")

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


def get_current_memory_usage() -> float:
    """Get current process memory in MB."""
    if not PSUTIL_AVAILABLE:
        return 0.0
    try:
        process = psutil.Process()
        return process.memory_info().rss / (1024 ** 2)
    except Exception:
        return 0.0


def save_json(path: Path, payload: dict | list):
    with path.open("w", encoding="utf-8") as f:
        json.dump(payload, f, indent=2, ensure_ascii=False)


def write_jsonl(path: Path, rows):
    with path.open("w", encoding="utf-8") as f:
        for row in rows:
            f.write(json.dumps(row, ensure_ascii=False) + "\n")


def write_csv(path: Path, rows):
    if not rows:
        return
    fieldnames = list(rows[0].keys())
    with path.open("w", encoding="utf-8", newline="") as f:
        writer = csv.DictWriter(f, fieldnames=fieldnames)
        writer.writeheader()
        writer.writerows(rows)


def print_gpu_status(allow_cpu: bool = True):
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
        raise RuntimeError("CUDA is unavailable.")


def get_device(device_arg: str | None) -> torch.device:
    if device_arg:
        return torch.device(device_arg)
    return torch.device("cuda" if torch.cuda.is_available() else "cpu")


def safe_from_pretrained_model(model_name_or_path: str, torch_dtype=None):
    kwargs = {}
    if torch_dtype is not None:
        kwargs["torch_dtype"] = torch_dtype

    try:
        model = AutoModelForSeq2SeqLM.from_pretrained(
            model_name_or_path,
            use_safetensors=True,
            **kwargs,
        )
    except TypeError:
        model = AutoModelForSeq2SeqLM.from_pretrained(model_name_or_path, **kwargs)
    except Exception as e:
        print(f"[WARNING] First model load attempt failed: {e}", flush=True)
        print("[WARNING] Retrying without use_safetensors.", flush=True)
        model = AutoModelForSeq2SeqLM.from_pretrained(model_name_or_path, **kwargs)
    return model


def looks_like_adapter_dir(model_dir: Path) -> bool:
    return (
        (model_dir / "adapter_config.json").exists()
        or (model_dir / "adapter_model.safetensors").exists()
        or (model_dir / "adapter_model.bin").exists()
    )


def get_torch_dtype(args):
    if args.bf16:
        return torch.bfloat16
    if args.fp16:
        return torch.float16
    return None


def load_model_and_tokenizer(args, device: torch.device):
    model_dir = Path(args.model_dir)
    torch_dtype = get_torch_dtype(args)

    if looks_like_adapter_dir(model_dir):
        if not PEFT_AVAILABLE:
            raise ImportError(
                "This looks like a PEFT adapter directory, but peft is not installed."
            )
        if not args.base_model:
            raise ValueError(
                "--base-model is required when model-dir contains adapter weights only. "
                "Example: --base-model Salesforce/codet5-base"
            )

        print(f"[INFO] Detected adapter style save in: {model_dir}", flush=True)
        print(f"[INFO] Loading tokenizer from base model: {args.base_model}", flush=True)
        tokenizer = AutoTokenizer.from_pretrained(args.base_model)

        print(f"[INFO] Loading base model from: {args.base_model}", flush=True)
        base_model = safe_from_pretrained_model(args.base_model, torch_dtype=torch_dtype)

        print(f"[INFO] Loading adapter from: {model_dir}", flush=True)
        model = PeftModel.from_pretrained(base_model, str(model_dir))

        if hasattr(model, "merge_and_unload"):
            print("[INFO] Merging adapter into base model for inference.", flush=True)
            model = model.merge_and_unload()

        if hasattr(model, "config"):
            model.config.tie_word_embeddings = False
    else:
        print(f"[INFO] Loading tokenizer from: {model_dir}", flush=True)
        tokenizer = AutoTokenizer.from_pretrained(str(model_dir))

        print(f"[INFO] Loading model from: {model_dir}", flush=True)
        model = safe_from_pretrained_model(str(model_dir), torch_dtype=torch_dtype)

    if hasattr(model, "config"):
        model.config.tie_word_embeddings = False

    model = model.to(device)
    model.eval()
    return model, tokenizer


def detect_format_from_extension(filepath: Path) -> str:
    """Detect format from file extension, match oracle format names."""
    suffix = filepath.suffix.lower().lstrip(".")
    extension_map = {
        "json": "json",
        "jsonl": "json",
        "ini": "ini",
        "cfg": "ini",
        "conf": "ini",
        "dot": "dot",
        "sexp": "lisp",
        "lisp": "lisp",
        "lsp": "lisp",
        "scm": "lisp",
        "obj": "obj",
        "c": "c",
        "csv": "csv",
        "mjs": "mjs",
        "tri": "tri",
    }
    return extension_map.get(suffix, "unknown")


def binary_search_boundary(
    text: str,
    oracle_fmt: str,
    check_valid: bool = True,
) -> Tuple[int, bool]:
    """
    Binary search to find the error boundary (like epsilon-repair BSearch).
    Returns (boundary_index, is_valid_initial).
    
    Boundary is the largest index where prefix[:boundary] is CORRECT.
    """
    if not ORACLE_AVAILABLE or oracle_fmt == "unknown":
        return len(text), True

    try:
        # Epsilon-style full-string check:
        # CORRECT -> done, INCOMPLETE -> boundary at end, INCORRECT -> binary search.
        full_status = validate(text, fmt=oracle_fmt, mode="status")
        if full_status == "CORRECT":
            return len(text), True
        if full_status != "INCORRECT":
            return len(text), False

        # Epsilon-style boundary search:
        # treat CORRECT and INCOMPLETE as "non-incorrect" prefixes.
        left, right = 0, len(text)

        while left < right - 1:
            middle = (left + right) // 2
            prefix = text[:middle]

            try:
                prefix_status = validate(prefix, fmt=oracle_fmt, mode="status")
                if prefix_status != "INCORRECT":
                    left = middle
                else:
                    right = middle
            except Exception:
                # If oracle fails on prefix, assume it's part of error.
                right = middle

        return left, False
    except Exception as e:
        print(f"[WARNING] Oracle error in binary search: {e}", flush=True)
        return 0, False


def get_boundary_region(
    text: str,
    boundary: int,
    context_ratio: float = 0.1,
    min_context: int = 50,
) -> Tuple[str, int, int]:
    """
    Extract region around boundary for inference.
    Returns (region_text, start_idx, end_idx).
    
    start_idx: where to start extracting (in original text)
    """
    text_len = len(text)
    context_size = max(min_context, int(text_len * context_ratio))
    
    start_idx = max(0, boundary - context_size)
    end_idx = min(text_len, boundary + context_size)
    
    region = text[start_idx:end_idx]
    return region, start_idx, end_idx


def get_boundary_region_by_tokens(
    text: str,
    boundary: int,
    tokenizer,
    tokens_before: int,
    tokens_after: int,
    max_input_length: int,
    token_gap: int,
    prefix_text: str,
) -> Tuple[str, int, int]:
    """
    Extract a token-window around the boundary.

    Keeps a budget under max_input_length by reserving:
    - token_gap tokens for truncation/overhead
    - prefix tokens when --add-repair-prefix is enabled
    """
    if not text:
        return "", 0, 0

    safe_gap = max(0, token_gap)
    prefix_tokens = 0
    if prefix_text:
        try:
            prefix_tokens = len(
                tokenizer(prefix_text, add_special_tokens=False, verbose=False).get("input_ids", [])
            )
        except Exception:
            prefix_tokens = 0

    token_budget = max(1, max_input_length - safe_gap - prefix_tokens)

    try:
        enc = tokenizer(
            text,
            add_special_tokens=False,
            return_offsets_mapping=True,
            truncation=False,
            verbose=False,
        )
        input_ids = enc.get("input_ids", [])
        offsets = enc.get("offset_mapping", [])

        if not input_ids or not offsets:
            raise ValueError("No token offsets available")

        boundary_token_idx = len(offsets)
        for idx, (_, end_char) in enumerate(offsets):
            if end_char > boundary:
                boundary_token_idx = idx
                break

        left = max(0, boundary_token_idx - max(0, tokens_before))
        right = min(len(offsets), boundary_token_idx + max(0, tokens_after))

        if right <= left:
            left = max(0, min(boundary_token_idx, len(offsets) - 1))
            right = min(len(offsets), left + 1)

        while (right - left) > token_budget:
            if (boundary_token_idx - left) > (right - boundary_token_idx):
                left += 1
            else:
                right -= 1

        while (right - left) < token_budget:
            grew = False
            if left > 0:
                left -= 1
                grew = True
            if (right - left) < token_budget and right < len(offsets):
                right += 1
                grew = True
            if not grew:
                break

        start_idx = offsets[left][0]
        end_idx = offsets[right - 1][1]
        return text[start_idx:end_idx], start_idx, end_idx
    except Exception:
        # Fallback: existing character-based extraction.
        return get_boundary_region(text, boundary, context_ratio=0.1, min_context=0)


def generate_predictions(
    model,
    tokenizer,
    text: str,
    device: torch.device,
    max_input_length: int,
    max_new_tokens: int,
    num_beams: int,
    num_return_sequences: int,
    do_sample: bool,
    temperature: float,
    top_p: float,
) -> Tuple[list[str], float, int]:
    """Generate predictions and return (predictions, runtime_seconds, input_tokens)."""
    enc = tokenizer(
        text,
        return_tensors="pt",
        truncation=True,
        max_length=max_input_length,
    )
    enc = {k: v.to(device) for k, v in enc.items()}

    if device.type == "cuda":
        torch.cuda.synchronize(device)
    t0 = time.perf_counter()

    gen_kwargs = {
        "max_new_tokens": max_new_tokens,
        "num_beams": max(num_beams, num_return_sequences) if not do_sample else num_beams,
        "num_return_sequences": num_return_sequences,
        "do_sample": do_sample,
    }

    if do_sample:
        gen_kwargs["temperature"] = temperature
        gen_kwargs["top_p"] = top_p

    out = model.generate(**enc, **gen_kwargs)

    if device.type == "cuda":
        torch.cuda.synchronize(device)
    t1 = time.perf_counter()

    preds = tokenizer.batch_decode(out, skip_special_tokens=True)
    return preds, (t1 - t0), int(enc["input_ids"].shape[1])


def count_tokens(tokenizer, text: str) -> int:
    return len(
        tokenizer(
            text,
            add_special_tokens=True,
            truncation=False,
            verbose=False,
        )["input_ids"]
    )


def select_best_candidate(
    candidates: list[str],
    original_text: str,
    start_idx: int,
    end_idx: int,
    oracle_fmt: str,
    current_boundary: int,
    max_output_to_check: int = 2,
) -> CandidateSelection | None:
    """
    Select best candidate by evaluating full spliced strings.

    Preference order:
    1) Candidate that makes full file CORRECT.
    2) Candidate that maximizes boundary improvement (epsilon-style progress signal).
    3) Fallback to first candidate.
    """
    if not candidates:
        return None

    if not ORACLE_AVAILABLE or oracle_fmt == "unknown":
        candidate = candidates[0]
        return CandidateSelection(
            prediction=candidate,
            spliced_text=original_text[:start_idx] + candidate + original_text[end_idx:],
            oracle_status=None,
            new_boundary=None,
            boundary_improvement=None,
            made_progress=True,
            full_repair=False,
        )

    check_limit = max(1, max_output_to_check)
    best_selection: CandidateSelection | None = None

    for cand in candidates[:check_limit]:
        oracle_runtime = 0.0
        try:
            spliced = original_text[:start_idx] + cand + original_text[end_idx:]
            t_oracle = time.perf_counter()
            status = validate(spliced, fmt=oracle_fmt, mode="status")
            oracle_runtime += time.perf_counter() - t_oracle
            if status == "CORRECT":
                return CandidateSelection(
                    prediction=cand,
                    spliced_text=spliced,
                    oracle_status=status,
                    new_boundary=len(spliced),
                    boundary_improvement=len(spliced) - current_boundary,
                    made_progress=True,
                    full_repair=True,
                    oracle_runtime=oracle_runtime,
                )

            t_oracle = time.perf_counter()
            new_boundary, _ = binary_search_boundary(spliced, oracle_fmt)
            oracle_runtime += time.perf_counter() - t_oracle
            improvement = new_boundary - current_boundary
            selection = CandidateSelection(
                prediction=cand,
                spliced_text=spliced,
                oracle_status=status,
                new_boundary=new_boundary,
                boundary_improvement=improvement,
                made_progress=improvement > 0,
                full_repair=False,
                oracle_runtime=oracle_runtime,
            )
            if best_selection is None or improvement > (best_selection.boundary_improvement or -10**9):
                best_selection = selection
        except Exception:
            continue

    if best_selection is not None and best_selection.made_progress:
        return best_selection

    return None


def splice_boundary_back(
    original: str,
    region: str,
    repaired_region: str,
    start_idx: int,
    end_idx: int,
) -> Tuple[str, int]:
    """
    Splice the repaired region back into original text.
    Returns (new_text, num_modifications).
    """
    new_text = original[:start_idx] + repaired_region + original[end_idx:]
    
    # Calculate modifications (simple: count different characters)
    num_mods = 0
    if region != repaired_region:
        # Use simple heuristic: count operations
        if LEVENSHTEIN_AVAILABLE:
            num_mods = lev_distance(region, repaired_region)
        else:
            num_mods = abs(len(region) - len(repaired_region))
    
    return new_text, num_mods


def calculate_levenshtein_distance(original: str, repaired: str) -> float:
    """
    Calculate epsilon-style normalized Levenshtein distance.
    Returns distance / max(1, len(original)). Lower is better.
    """
    if not LEVENSHTEIN_AVAILABLE:
        # Fallback distance when Levenshtein package is unavailable.
        dist = abs(len(original) - len(repaired))
        return float(dist) / float(max(1, len(original)))

    dist = lev_distance(original, repaired)
    denom = max(1, len(original))
    return float(dist) / float(denom)


def repair_file_iteratively(
    text: str,
    fmt: str,
    model,
    tokenizer,
    device: torch.device,
    args,
) -> Tuple[str, BoundaryRepairMetrics]:
    """
    Repair file using iterative boundary-based inference.
    Returns (repaired_text, metrics).
    """
    metrics = BoundaryRepairMetrics(
        filename="unknown",
        format_type=fmt,
        input_size=len(text),
    )
    
    metrics.memory_initial = get_current_memory_usage()
    time_start = time.perf_counter()
    
    original_text = text
    current_text = text

    # Validate format is known to oracle up front.
    if fmt not in FORMAT_COMMANDS and fmt != "unknown":
        oracle_fmt = "unknown"
    else:
        oracle_fmt = fmt
    
    # Check initial validity
    if not args.skip_oracle and ORACLE_AVAILABLE and oracle_fmt != "unknown":
        t_oracle_start = time.perf_counter()
        try:
            is_valid = validate(current_text, fmt=oracle_fmt, mode="valid")
            metrics.runtime_oracle_total += time.perf_counter() - t_oracle_start
            metrics.input_valid_initial = is_valid
            if is_valid:
                metrics.final_valid = True
                metrics.repaired = False
                metrics.final_size = len(current_text)
                metrics.runtime_total = time.perf_counter() - time_start
                return current_text, metrics
        except Exception as e:
            metrics.runtime_oracle_total += time.perf_counter() - t_oracle_start
            print(f"[WARNING] Initial oracle check failed: {e}", flush=True)
    
    for iteration in range(args.max_repair_iterations):
        # Find boundary
        t_bd_start = time.perf_counter()
        boundary, is_valid_initial = binary_search_boundary(current_text, oracle_fmt)
        boundary_runtime = time.perf_counter() - t_bd_start
        metrics.runtime_boundary_detection += boundary_runtime
        if not args.skip_oracle and ORACLE_AVAILABLE and oracle_fmt != "unknown":
            metrics.runtime_oracle_total += boundary_runtime

        if is_valid_initial:
            # Already valid.
            break

        if not current_text:
            break

        if boundary >= len(current_text):
            # Epsilon-style behavior: boundary at end for INCOMPLETE cases.
            boundary = len(current_text)
        
        # Extract token-window around boundary (defaults: 240 before + 240 after).
        # Keep format prefix in prompt to match boundary training data style: "<format>: <text>".
        format_prefix = f"{fmt}: "
        prefix_for_budget = format_prefix + args.marker
        if args.add_repair_prefix:
            prefix_for_budget = args.repair_prefix_text + prefix_for_budget
        region, start_idx, end_idx = get_boundary_region_by_tokens(
            current_text,
            boundary,
            tokenizer=tokenizer,
            tokens_before=args.boundary_before_tokens,
            tokens_after=args.boundary_after_tokens,
            max_input_length=args.max_input_length,
            token_gap=args.boundary_token_gap,
            prefix_text=prefix_for_budget,
        )
        
        # Generate inference prompt. The boundary model was trained with a
        # marker inserted at the local corruption boundary.
        rel_boundary = max(0, min(boundary - start_idx, len(region)))
        marked_region = region[:rel_boundary] + args.marker + region[rel_boundary:]
        prompt_text = format_prefix + marked_region
        if args.add_repair_prefix:
            prompt_text = args.repair_prefix_text + prompt_text

        prompt_tokens_raw = count_tokens(tokenizer, prompt_text)
        metrics.max_prompt_tokens_raw = max(metrics.max_prompt_tokens_raw, prompt_tokens_raw)
        if prompt_tokens_raw > args.max_input_length:
            metrics.prompts_over_limit += 1
        
        print(
            f"[DEBUG] iteration={iteration + 1} boundary={boundary} "
            f"window=({start_idx},{end_idx}) prompt_tokens_raw={prompt_tokens_raw} "
            f"prompt_tokens_budget={args.max_input_length}",
            flush=True,
        )

        # Run inference
        try:
            predictions, inf_runtime, prompt_tokens_used = generate_predictions(
                model=model,
                tokenizer=tokenizer,
                text=prompt_text,
                device=device,
                max_input_length=args.max_input_length,
                max_new_tokens=args.max_new_tokens,
                num_beams=args.num_beams,
                num_return_sequences=args.num_return_sequences,
                do_sample=args.do_sample,
                temperature=args.temperature,
                top_p=args.top_p,
            )
            metrics.runtime_inference_only += inf_runtime
            metrics.num_generation_calls += 1
            metrics.max_prompt_tokens_used = max(metrics.max_prompt_tokens_used, prompt_tokens_used)
        except Exception as e:
            print(f"[WARNING] Inference failed: {e}", flush=True)
            break
        
        # Select a prediction that either repairs the whole file or advances the
        # oracle boundary. If no candidate advances the boundary, stop instead
        # of repeatedly repairing the same location.
        selection = select_best_candidate(
            predictions,
            original_text=current_text,
            start_idx=start_idx,
            end_idx=end_idx,
            oracle_fmt=oracle_fmt,
            current_boundary=boundary,
            max_output_to_check=args.max_output_to_check,
        )
        if selection is None:
            print(
                f"[WARNING] No candidate advanced oracle boundary at iteration {iteration + 1}.",
                flush=True,
            )
            break
        metrics.runtime_oracle_total += selection.oracle_runtime
        
        # Splice back
        previous_text = current_text
        current_text, num_mods = splice_boundary_back(
            previous_text,
            region,
            selection.prediction,
            start_idx,
            end_idx,
        )
        # Keep the exact text that was oracle-checked during candidate selection.
        current_text = selection.spliced_text
        metrics.num_modifications += num_mods
        metrics.num_repair_iterations += 1

        if selection.full_repair:
            metrics.final_valid = True
            metrics.repaired = True
            break
        
        # Oracle check
        if not args.skip_oracle and ORACLE_AVAILABLE and oracle_fmt != "unknown":
            t_oracle_start = time.perf_counter()
            try:
                is_valid = validate(current_text, fmt=oracle_fmt, mode="valid")
                metrics.runtime_oracle_total += time.perf_counter() - t_oracle_start
                
                if is_valid:
                    metrics.final_valid = True
                    metrics.repaired = True
                    break
            except Exception as e:
                print(f"[WARNING] Oracle check failed: {e}", flush=True)
                metrics.runtime_oracle_total += time.perf_counter() - t_oracle_start
    
    # Final oracle check
    if not args.skip_oracle and ORACLE_AVAILABLE and oracle_fmt != "unknown":
        t_oracle_start = time.perf_counter()
        try:
            is_valid = validate(current_text, fmt=oracle_fmt, mode="valid")
            metrics.runtime_oracle_total += time.perf_counter() - t_oracle_start
            metrics.final_valid = is_valid
        except Exception as e:
            metrics.runtime_oracle_total += time.perf_counter() - t_oracle_start
            print(f"[WARNING] Final oracle check failed: {e}", flush=True)
            metrics.final_valid = False
    
    metrics.final_size = len(current_text)
    metrics.levenshtein_distance = calculate_levenshtein_distance(original_text, current_text)
    metrics.repaired = metrics.final_valid and not metrics.input_valid_initial
    metrics.runtime_total = time.perf_counter() - time_start
    
    metrics.memory_peak = max(metrics.memory_peak, get_current_memory_usage())
    
    return current_text, metrics


def process_test_directory(args, model, tokenizer, device: torch.device):
    """Process all files in test directory."""
    test_dir = Path(args.test_dir)
    output_dir = Path(args.output_dir)
    output_dir.mkdir(parents=True, exist_ok=True)
    process_start = time.perf_counter()
    
    all_metrics = []
    metrics_by_format = defaultdict(list)
    # Prepare entries: either from filesystem or from a mutations DB.
    entries: list[tuple[Path, str]] = []
    dataset_source = ""
    if args.mutations_db:
        db_path = Path(args.mutations_db)
        if not db_path.exists():
            raise ValueError(f"Mutations DB path not found: {db_path}")
        dataset_source = f"mutations DB: {db_path.resolve()}"

        # Support either a single .db file or a directory containing many .db files.
        db_files = []
        if db_path.is_dir():
            db_files = sorted(db_path.glob("*.db"))
            if not db_files:
                raise ValueError(f"No .db files found in directory: {db_path}")
        elif db_path.is_file():
            db_files = [db_path]
        else:
            raise ValueError(f"Mutations DB path is neither file nor directory: {db_path}")

        total_loaded = 0
        for db_file in db_files:
            conn = sqlite3.connect(str(db_file))
            cur = conn.cursor()
            # Expect a table named `mutations` with at least `file_path` and `mutated_text` columns.
            cur.execute("SELECT file_path, mutated_text FROM mutations")
            rows = cur.fetchall()
            print(f"[INFO]   DB {db_file}: {len(rows)} mutation row(s)", flush=True)
            for row in rows:
                raw_path = row[0] if row[0] is not None else ""
                text = row[1] if row[1] is not None else ""
                rel_obj = Path(raw_path)
                # If DB contains absolute paths (e.g. /Users/...), avoid
                # writing into absolute locations. Place under a folder
                # named by the DB file to keep outputs organized and safe.
                if rel_obj.is_absolute():
                    rel = Path(db_file.stem) / rel_obj.name
                else:
                    rel = rel_obj
                entries.append((rel, text))
            total_loaded += len(rows)
            conn.close()

        print(f"[INFO] Loaded {total_loaded} entries from {len(db_files)} DB(s): {[str(p) for p in db_files]}", flush=True)
    else:
        # Collect files recursively (supports structures like invalid/{mutation}/{format}/file).
        dataset_source = f"filesystem directory: {test_dir.resolve()}"
        all_files = sorted(p for p in test_dir.rglob("*") if p.is_file())
        for p in all_files:
            try:
                text = p.read_text(encoding="utf-8", errors="replace")
            except Exception:
                text = ""
            entries.append((p.relative_to(test_dir), text))

    print(f"[INFO] Dataset source: {dataset_source}", flush=True)
    print(f"[INFO] Dataset entries queued: {len(entries)}", flush=True)
    if entries:
        preview_count = min(5, len(entries))
        preview = ", ".join(str(relpath) for relpath, _ in entries[:preview_count])
        suffix = " ..." if len(entries) > preview_count else ""
        print(f"[INFO] Dataset preview ({preview_count}/{len(entries)}): {preview}{suffix}", flush=True)

    file_count = 0
    current_format = None

    for relpath, text in entries:
        # Prefer extension-based detection; fallback to nearest known format folder.
        fmt_name = detect_format_from_extension(relpath)
        if fmt_name == "unknown":
            # Try to fall back to format folder name when files are on disk
            for part in reversed(relpath.parts[:-1]):
                if part in FORMAT_COMMANDS:
                    fmt_name = part
                    break

        if fmt_name != current_format:
            current_format = fmt_name
            print(f"\n[INFO] Processing format: {fmt_name}", flush=True)

        file_count += 1
        print(f"[INFO] Processing file {file_count}: {relpath.name}", flush=True)
        
        try:
            file_wall_start = time.perf_counter()

            repaired_text, metrics = repair_file_iteratively(
                text, fmt_name, model, tokenizer, device, args
            )
            metrics.filename = str(relpath)

            # Save repaired file
            # Preserve the same relative directory structure as the invalid input tree.
            repaired_rel = relpath
            repaired_path = output_dir / repaired_rel
            repaired_path.parent.mkdir(parents=True, exist_ok=True)
            repaired_path.write_text(repaired_text, encoding="utf-8")

            # Practical per-file wall-clock runtime including read/write/logging overhead.
            metrics.runtime_total = time.perf_counter() - file_wall_start

            all_metrics.append(metrics)
            metrics_by_format[fmt_name].append(metrics)

            processed_so_far = len(all_metrics)
            repaired_so_far = sum(1 for m in all_metrics if m.repaired)
            valid_so_far = sum(1 for m in all_metrics if m.final_valid)
            elapsed = time.perf_counter() - process_start
            avg_per_file = elapsed / processed_so_far if processed_so_far else 0.0
            
            print(
                f"[INFO]   Status: {'REPAIRED' if metrics.repaired else 'NOT REPAIRED'} "
                f"| Valid: {metrics.final_valid} "
                f"| Iterations: {metrics.num_repair_iterations} "
                f"| Runtime: {metrics.runtime_total:.2f}s",
                flush=True,
            )
            print(
                f"[LIVE] Repaired: {repaired_so_far}/{processed_so_far} "
                f"({(100.0 * repaired_so_far / processed_so_far):.2f}%) "
                f"| Valid: {valid_so_far}/{processed_so_far} "
                f"({(100.0 * valid_so_far / processed_so_far):.2f}%) "
                f"| Elapsed: {elapsed:.2f}s "
                f"| Avg/File: {avg_per_file:.2f}s",
                flush=True,
            )
            
        except Exception as e:
            print(f"[ERROR] Failed to process {relpath}: {e}", flush=True)
            continue

    process_wallclock_seconds = time.perf_counter() - process_start
    return all_metrics, metrics_by_format, process_wallclock_seconds


def check_dependencies():
    """Verify required/optional dependencies and warn if missing."""
    if not PSUTIL_AVAILABLE:
        print("[WARNING] psutil not available - memory metrics will be 0. Install with: pip install psutil", flush=True)
    if not LEVENSHTEIN_AVAILABLE:
        print("[WARNING] python-Levenshtein not available - using fallback distance calculation. Install with: pip install python-Levenshtein", flush=True)
    if not ORACLE_AVAILABLE:
        print("[ERROR] oracle module not available - oracle validation disabled", flush=True)
    if not PEFT_AVAILABLE:
        print("[WARNING] peft not available - adapter models won't work", flush=True)


def build_summary(all_metrics: list[BoundaryRepairMetrics], metrics_by_format: dict) -> dict:
    """Build comprehensive summary statistics."""
    if not all_metrics:
        return {}
    
    # Overall stats
    total_files = len(all_metrics)
    valid_count = sum(1 for m in all_metrics if m.final_valid)
    already_valid = sum(1 for m in all_metrics if m.input_valid_initial)
    
    # Time stats
    runtimes_total = [m.runtime_total for m in all_metrics]
    runtimes_inf = [m.runtime_inference_only for m in all_metrics]
    runtimes_oracle = [m.runtime_oracle_total for m in all_metrics]
    prompts_within_512 = sum(1 for m in all_metrics if m.max_prompt_tokens_raw <= 512)
    prompts_over_512 = sum(1 for m in all_metrics if m.max_prompt_tokens_raw > 512)
    
    def mean(lst):
        return sum(lst) / len(lst) if lst else 0
    
    def std(lst):
        if len(lst) < 2:
            return 0
        m = mean(lst)
        return math.sqrt(sum((x - m) ** 2 for x in lst) / len(lst))
    
    # Per-format stats
    by_format = {}
    for fmt_name, fmt_metrics in sorted(metrics_by_format.items()):
        if not fmt_metrics:
            continue
        
        fmt_valid = sum(1 for m in fmt_metrics if m.final_valid)
        fmt_runtimes = [m.runtime_total for m in fmt_metrics]
        fmt_lev = [m.levenshtein_distance for m in fmt_metrics]
        fmt_iters = [m.num_repair_iterations for m in fmt_metrics]
        fmt_prompt_raw = [m.max_prompt_tokens_raw for m in fmt_metrics]
        fmt_prompts_within_512 = sum(1 for m in fmt_metrics if m.max_prompt_tokens_raw <= 512)
        fmt_prompts_over_512 = sum(1 for m in fmt_metrics if m.max_prompt_tokens_raw > 512)
        
        by_format[fmt_name] = {
            "count": len(fmt_metrics),
            "repaired": fmt_valid,
            "repaired_percent": 100.0 * fmt_valid / len(fmt_metrics) if fmt_metrics else 0,
            "runtime_mean": mean(fmt_runtimes),
            "runtime_std": std(fmt_runtimes),
            "levenshtein_mean": mean(fmt_lev),
            "levenshtein_std": std(fmt_lev),
            "iterations_mean": mean(fmt_iters),
            "iterations_std": std(fmt_iters),
            "max_prompt_tokens_raw_mean": mean(fmt_prompt_raw),
            "max_prompt_tokens_raw_max": max(fmt_prompt_raw) if fmt_prompt_raw else 0,
            "files_with_prompt_within_512": fmt_prompts_within_512,
            "files_with_prompt_over_512": fmt_prompts_over_512,
            "files_with_prompt_within_512_percent": 100.0 * fmt_prompts_within_512 / len(fmt_metrics) if fmt_metrics else 0,
        }
    
    summary = {
        "total_files": total_files,
        "repaired_count": valid_count,
        "repaired_percent": 100.0 * valid_count / total_files if total_files else 0,
        "already_valid_count": already_valid,
        "files_with_prompt_within_512": prompts_within_512,
        "files_with_prompt_over_512": prompts_over_512,
        "files_with_prompt_within_512_percent": 100.0 * prompts_within_512 / total_files if total_files else 0,
        "max_prompt_tokens_raw_mean": mean([m.max_prompt_tokens_raw for m in all_metrics]),
        "max_prompt_tokens_raw_max": max([m.max_prompt_tokens_raw for m in all_metrics]) if all_metrics else 0,
        "max_prompt_tokens_used_mean": mean([m.max_prompt_tokens_used for m in all_metrics]),
        "max_prompt_tokens_used_max": max([m.max_prompt_tokens_used for m in all_metrics]) if all_metrics else 0,
        
        "runtime_total_mean": mean(runtimes_total),
        "runtime_total_std": std(runtimes_total),
        "runtime_inference_only_mean": mean(runtimes_inf),
        "runtime_inference_only_std": std(runtimes_inf),
        "runtime_oracle_mean": mean(runtimes_oracle),
        "runtime_oracle_std": std(runtimes_oracle),
        
        "levenshtein_distance_mean": mean([m.levenshtein_distance for m in all_metrics]),
        "levenshtein_distance_std": std([m.levenshtein_distance for m in all_metrics]),
        
        "iterations_mean": mean([m.num_repair_iterations for m in all_metrics]),
        "iterations_std": std([m.num_repair_iterations for m in all_metrics]),
        
        "memory_peak_mean_mb": mean([m.memory_peak for m in all_metrics]),
        "memory_peak_std_mb": std([m.memory_peak for m in all_metrics]),
        
        "by_format": by_format,
    }
    
    return summary


def main():
    args = parse_args()

    # Use filesystem input by default. Mutation DB input is opt-in via
    # --mutations-db, or via this explicit auto-detect flag.
    if args.auto_detect_mutations_db and not args.mutations_db:
        candidates = [
            Path("epsilonrepair-artifact/artifacts/mutated_files"),
            Path("../epsilonrepair-artifact/artifacts/mutated_files"),
            Path("artifacts/mutated_files"),
        ]
        found_dir = None
        for base in candidates:
            try:
                if base.exists():
                    dbs = sorted(base.glob("*.db"))
                    if dbs:
                        found_dir = base
                        break
            except Exception:
                continue
        if found_dir:
            args.mutations_db = str(found_dir)
            print(f"[INFO] Auto-detected mutations DB directory: {args.mutations_db}", flush=True)
        else:
            print("[INFO] No mutations DB auto-detected; defaulting to filesystem input.", flush=True)
    elif args.mutations_db:
        print(f"[INFO] Using explicit mutations DB input: {args.mutations_db}", flush=True)
    else:
        print("[INFO] Using filesystem input from --test-dir.", flush=True)

    set_seed(args.seed)
    
    check_dependencies()
    print_gpu_status()

    if args.fp16 and args.bf16:
        raise ValueError("Choose only one of --fp16 or --bf16")

    output_dir = Path(args.output_dir)
    output_dir.mkdir(parents=True, exist_ok=True)

    print("[INFO] Loading dataset...", flush=True)
    test_dir = Path(args.test_dir)
    if not args.mutations_db and not test_dir.exists():
        raise ValueError(f"Test directory not found: {test_dir}")

    device = get_device(args.device)
    print(f"[INFO] Using device: {device}", flush=True)

    print("[INFO] Loading model and tokenizer...", flush=True)
    model, tokenizer = load_model_and_tokenizer(args, device)

    print("[INFO] Processing test files...", flush=True)
    all_metrics, metrics_by_format, process_wallclock_seconds = process_test_directory(args, model, tokenizer, device)

    if all_metrics:
        summary = build_summary(all_metrics, metrics_by_format)
        summary["process_wallclock_seconds"] = process_wallclock_seconds
        
        # Save results
        metrics_rows = [m.to_dict() for m in all_metrics]
        write_jsonl(output_dir / "metrics.jsonl", metrics_rows)
        save_json(output_dir / "metrics_summary.json", summary)
        write_csv(output_dir / "metrics.csv", metrics_rows)
        
        print("\n[INFO] Final Summary", flush=True)
        print(json.dumps(summary, indent=2, ensure_ascii=False), flush=True)
        print(f"[INFO] Metrics JSONL saved to: {output_dir / 'metrics.jsonl'}", flush=True)
        print(f"[INFO] Summary saved to: {output_dir / 'metrics_summary.json'}", flush=True)
        print(f"[INFO] Metrics CSV saved to: {output_dir / 'metrics.csv'}", flush=True)
    else:
        print("[WARNING] No files were processed.", flush=True)


if __name__ == "__main__":
    main()
