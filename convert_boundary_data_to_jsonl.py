#!/usr/bin/env python3
"""Convert mutation manifest pairs into boundary-localized JSONL.

This script does not feed the whole broken file to the model. It crops a window
around the mutation boundary and inserts a marker in the invalid input so the
model can focus on the local repair region.
"""

from __future__ import annotations

import argparse
import json
import random
import statistics
import sys
from pathlib import Path
from typing import Any

SCRIPT_DIR = Path(__file__).resolve().parent
if str(SCRIPT_DIR) not in sys.path:
    sys.path.insert(0, str(SCRIPT_DIR))

try:
    from transformers import RobertaTokenizer
except Exception:
    RobertaTokenizer = None

try:
    from epsilonrepair_compat import BoundaryResult, epsilonrepair_fault_boundary
    EPSILON_BOUNDARY_AVAILABLE = True
except Exception:
    BoundaryResult = None
    EPSILON_BOUNDARY_AVAILABLE = False



DEFAULT_MANIFEST_PATH = Path("data/invalid/mutation_manifest.jsonl")
DEFAULT_OUTPUT_DIR = Path("data/jsonl_boundary")
VALID_SPLIT = 0.10
SEED = 42


def detect_split(source_file: Path, invalid_file: Path) -> str | None:
    parts = set(source_file.parts) | set(invalid_file.parts)

    if "train" in parts:
        return "train"
    if "test" in parts:
        return "test"
    return None


def read_bytes(path: Path) -> bytes | None:
    try:
        return path.read_bytes()
    except Exception:
        return None


def decode(data: bytes) -> str:
    return data.decode("utf-8", errors="replace")


def first_diff_boundary(valid_data: bytes, invalid_data: bytes) -> tuple[int, int]:
    limit = min(len(valid_data), len(invalid_data))
    for idx in range(limit):
        if valid_data[idx] != invalid_data[idx]:
            return idx, idx
    return limit, limit


def manifest_boundaries(item: dict[str, Any], valid_data: bytes, invalid_data: bytes) -> tuple[int, int]:
    """Return (valid_boundary, invalid_boundary) byte offsets."""

    details = item.get("details") or {}
    mutation_type = item.get("mutation_type", "")

    if mutation_type == "truncation" and "cut_position" in details:
        cut = int(details["cut_position"])
        return min(cut, len(valid_data)), min(cut, len(invalid_data))

    if mutation_type == "single" and "position" in details:
        pos = int(details["position"])
        return min(pos, len(valid_data)), min(pos, len(invalid_data))

    if mutation_type == "double":
        positions = [
            int(details[key])
            for key in ("position_1", "position_2")
            if key in details
        ]
        if positions:
            pos = min(positions)
            return min(pos, len(valid_data)), min(pos, len(invalid_data))

    return first_diff_boundary(valid_data, invalid_data)


def offset_to_line_col(data: bytes, offset: int) -> tuple[int, int]:
    prefix = decode(data[:offset])
    line = prefix.count("\n") + 1
    last_newline = prefix.rfind("\n")
    col = len(prefix) + 1 if last_newline == -1 else len(prefix) - last_newline
    return line, col


def token_count(tokenizer, text: str) -> int:
    return len(
        tokenizer(
            text,
            add_special_tokens=True,
            truncation=False,
            verbose=False,
        )["input_ids"]
    )


def clamp(value: int, lo: int, hi: int) -> int:
    return max(lo, min(value, hi))


def first_diff_valid_boundary_for_invalid_boundary(
    valid_data: bytes,
    invalid_data: bytes,
    invalid_boundary: int,
) -> int:
    """Best-effort valid offset for an invalid-file boundary without manifest metadata."""

    first_valid, first_invalid = first_diff_boundary(valid_data, invalid_data)
    delta = invalid_boundary - first_invalid
    return clamp(first_valid + delta, 0, len(valid_data))


def choose_boundaries(
    item: dict[str, Any],
    valid_data: bytes,
    invalid_data: bytes,
    *,
    boundary_source: str,
    fallback_to_manifest: bool,
) -> tuple[int, int, int, int, str, dict[str, Any]]:
    """Return selected and manifest boundaries.

    The selected invalid boundary is where ``<BOUNDARY>`` is inserted. The
    selected valid boundary is the paired location used to crop the target.
    """

    manifest_valid, manifest_invalid = manifest_boundaries(item, valid_data, invalid_data)
    meta: dict[str, Any] = {
        "boundary_source_requested": boundary_source,
        "manifest_valid_boundary_byte": manifest_valid,
        "manifest_invalid_boundary_byte": manifest_invalid,
    }

    if boundary_source == "manifest":
        meta["boundary_source_used"] = "manifest"
        return manifest_valid, manifest_invalid, manifest_valid, manifest_invalid, "manifest", meta

    if boundary_source == "first-diff":
        valid_boundary, invalid_boundary = first_diff_boundary(valid_data, invalid_data)
        meta["boundary_source_used"] = "first-diff"
        return (
            valid_boundary,
            invalid_boundary,
            manifest_valid,
            manifest_invalid,
            "first-diff",
            meta,
        )

    if not EPSILON_BOUNDARY_AVAILABLE:
        if not fallback_to_manifest:
            raise RuntimeError("epsilonrepair oracle boundary helper is unavailable")
        meta["boundary_source_used"] = "manifest"
        meta["oracle_boundary_error"] = "epsilonrepair_compat unavailable"
        return manifest_valid, manifest_invalid, manifest_valid, manifest_invalid, "manifest", meta

    try:
        result = epsilonrepair_fault_boundary(invalid_data, item.get("format", ""))
        assert BoundaryResult is None or isinstance(result, BoundaryResult)

        invalid_boundary = clamp(int(result.boundary), 0, len(invalid_data))
        # Map the oracle-discovered invalid offset into the valid file using the
        # known manifest offset as the anchor. Before the first mutation the
        # offsets are identical; after insert/delete mutations this preserves the
        # local displacement around the anchor.
        valid_boundary = clamp(
            manifest_valid + (invalid_boundary - manifest_invalid),
            0,
            len(valid_data),
        )

        meta.update(
            {
                "boundary_source_used": "oracle",
                "oracle_boundary_byte": invalid_boundary,
                "oracle_initial_status": result.initial_status,
                "oracle_latest_status": result.latest_status,
                "oracle_runs": result.oracle_runs,
            }
        )
        return valid_boundary, invalid_boundary, manifest_valid, manifest_invalid, "oracle", meta
    except Exception as exc:
        if not fallback_to_manifest:
            raise
        meta["boundary_source_used"] = "manifest"
        meta["oracle_boundary_error"] = str(exc)[:200]
        return manifest_valid, manifest_invalid, manifest_valid, manifest_invalid, "manifest", meta


def make_marked_window(data: bytes, boundary: int, start: int, end: int, marker: str) -> str:
    rel_boundary = boundary - start
    return decode(data[start : start + rel_boundary]) + marker + decode(data[start + rel_boundary : end])


def make_window(data: bytes, boundary: int, before: int, after: int, marker: str = "") -> tuple[str, int, int]:
    start = max(0, boundary - before)
    end = min(len(data), boundary + after)

    if marker:
        window = make_marked_window(data, boundary, start, end, marker)
    else:
        window = decode(data[start:end])

    return window, start, end


def make_token_budgeted_input_window(
    data: bytes,
    boundary: int,
    *,
    fmt: str,
    before: int,
    after: int,
    marker: str,
    tokenizer,
    max_input_tokens: int,
) -> tuple[str, int, int, int]:
    max_left = min(before, boundary)
    max_right = min(after, len(data) - boundary)
    max_scale = max(max_left, max_right)

    def bounds(scale: int) -> tuple[int, int]:
        left = min(max_left, scale)
        right = min(max_right, scale)
        return boundary - left, boundary + right

    def candidate(scale: int) -> tuple[str, int, int, int]:
        start, end = bounds(scale)
        text = f"{fmt}: {make_marked_window(data, boundary, start, end, marker)}"
        return text, start, end, token_count(tokenizer, text)

    # Binary-search the largest symmetric byte context that fits the token cap.
    # This avoids repeatedly tokenizing almost-identical oversized windows.
    best = candidate(0)
    lo = 0
    hi = max_scale

    while lo <= hi:
        mid = (lo + hi) // 2
        current = candidate(mid)
        if current[3] <= max_input_tokens:
            best = current
            lo = mid + 1
        else:
            hi = mid - 1

    return best


def convert_item(
    item: dict[str, Any],
    *,
    context_before: int,
    context_after: int,
    marker: str,
    tokenizer,
    max_input_tokens: int,
    max_target_tokens: int | None,
    boundary_source: str,
    fallback_to_manifest: bool,
) -> tuple[dict[str, Any] | None, str | None]:
    source_file = Path(item["source_file"])
    invalid_file = Path(item["output_file"])
    fmt = item.get("format", "")
    mutation_type = item.get("mutation_type", "")

    split = detect_split(source_file, invalid_file)
    if split is None:
        return None, "missing_split"

    valid_data = read_bytes(source_file)
    invalid_data = read_bytes(invalid_file)
    if valid_data is None or invalid_data is None:
        return None, "missing_file"

    try:
        (
            valid_boundary,
            invalid_boundary,
            manifest_valid_boundary,
            manifest_invalid_boundary,
            boundary_source_used,
            boundary_meta,
        ) = choose_boundaries(
            item,
            valid_data,
            invalid_data,
            boundary_source=boundary_source,
            fallback_to_manifest=fallback_to_manifest,
        )
    except Exception as exc:
        return None, f"boundary_error:{str(exc)[:80]}"

    input_text, invalid_start, invalid_end, input_tokens = make_token_budgeted_input_window(
        invalid_data,
        invalid_boundary,
        fmt=fmt,
        before=context_before,
        after=context_after,
        marker=marker,
        tokenizer=tokenizer,
        max_input_tokens=max_input_tokens,
    )

    valid_before = invalid_boundary - invalid_start
    valid_after = invalid_end - invalid_boundary
    if mutation_type == "truncation":
        valid_after = context_after

    valid_window, valid_start, valid_end = make_window(
        valid_data,
        valid_boundary,
        valid_before,
        valid_after,
        marker="",
    )
    target_tokens = token_count(tokenizer, valid_window)
    if max_target_tokens is not None and target_tokens > max_target_tokens:
        return None, "target_over_limit"

    line, col = offset_to_line_col(invalid_data, invalid_boundary)

    return {
        "input": input_text,
        "target": valid_window,
        "format": fmt,
        "mutation_type": mutation_type,
        "split": split,
        "boundary_byte": invalid_boundary,
        "boundary_source": boundary_source_used,
        "boundary_line": line,
        "boundary_col": col,
        "input_tokens": input_tokens,
        "target_tokens": target_tokens,
        "invalid_window": {"start": invalid_start, "end": invalid_end},
        "valid_window": {"start": valid_start, "end": valid_end},
        "manifest_boundary": {
            "valid_byte": manifest_valid_boundary,
            "invalid_byte": manifest_invalid_boundary,
        },
        "boundary_metadata": boundary_meta,
        "source_file": str(source_file),
        "output_file": str(invalid_file),
    }, None


def write_jsonl(path: Path, rows: list[dict[str, Any]]) -> None:
    with path.open("w", encoding="utf-8") as handle:
        for row in rows:
            handle.write(json.dumps(row, ensure_ascii=False) + "\n")


def percentiles(values: list[int]) -> dict[str, float | int]:
    if not values:
        return {}
    ordered = sorted(values)

    def pct(p: float) -> int:
        idx = min(len(ordered) - 1, max(0, round((len(ordered) - 1) * p)))
        return ordered[idx]

    return {
        "count": len(ordered),
        "min": ordered[0],
        "p50": pct(0.50),
        "p90": pct(0.90),
        "p95": pct(0.95),
        "p99": pct(0.99),
        "max": ordered[-1],
        "mean": statistics.mean(ordered),
    }


def token_stats(rows: list[dict[str, Any]]) -> dict[str, Any]:
    stats: dict[str, Any] = {
        "input_tokens": percentiles([int(row["input_tokens"]) for row in rows]),
        "target_tokens": percentiles([int(row["target_tokens"]) for row in rows]),
        "by_mutation_type": {},
    }
    for mutation_type in sorted({str(row["mutation_type"]) for row in rows}):
        group = [row for row in rows if row["mutation_type"] == mutation_type]
        stats["by_mutation_type"][mutation_type] = {
            "input_tokens": percentiles([int(row["input_tokens"]) for row in group]),
            "target_tokens": percentiles([int(row["target_tokens"]) for row in group]),
            "targets_over_512": sum(1 for row in group if int(row["target_tokens"]) > 512),
        }
    return stats


def main() -> int:
    parser = argparse.ArgumentParser(description="Create boundary-localized repair JSONL from mutation manifest.")
    parser.add_argument("--manifest", type=Path, default=DEFAULT_MANIFEST_PATH)
    parser.add_argument("--output-dir", type=Path, default=DEFAULT_OUTPUT_DIR)
    parser.add_argument("--context-before", type=int, default=4096)
    parser.add_argument("--context-after", type=int, default=4096)
    parser.add_argument("--max-input-tokens", type=int, default=480)
    parser.add_argument(
        "--max-target-tokens",
        type=int,
        default=480,
        help="Discard examples whose target window is longer than this many tokenizer tokens. Use 0 to disable.",
    )
    parser.add_argument("--tokenizer-name", default="Salesforce/codet5-base")
    parser.add_argument("--marker", default="<BOUNDARY>")
    parser.add_argument(
        "--boundary-source",
        choices=("oracle", "manifest", "first-diff"),
        default="oracle",
        help=(
            "How to place the boundary marker. The default 'oracle' uses only the "
            "EpsilonRepair-style first INCORRECT boundary; 'manifest' uses mutation "
            "metadata; 'first-diff' uses the first valid/invalid byte difference."
        ),
    )
    parser.add_argument(
        "--oracle-fallback-to-manifest",
        action="store_true",
        help="When --boundary-source oracle fails, fall back to manifest boundaries instead of skipping the row.",
    )
    parser.add_argument("--valid-split", type=float, default=VALID_SPLIT)
    parser.add_argument("--seed", type=int, default=SEED)
    args = parser.parse_args()

    if args.context_before < 0 or args.context_after < 0:
        raise SystemExit("context sizes must be non-negative")
    if args.max_target_tokens < 0:
        raise SystemExit("--max-target-tokens must be non-negative")
    if not 0 <= args.valid_split < 1:
        raise SystemExit("--valid-split must be in [0, 1)")

    random.seed(args.seed)
    args.output_dir.mkdir(parents=True, exist_ok=True)
    if RobertaTokenizer is None:
        raise SystemExit(
            "transformers is required for token-budgeted boundary conversion. "
            "Run this in the same environment used for train.py or install transformers."
        )
    tokenizer = RobertaTokenizer.from_pretrained(args.tokenizer_name)
    tokenizer.model_max_length = 10**9

    train_rows: list[dict[str, Any]] = []
    test_rows: list[dict[str, Any]] = []
    skipped = 0
    skip_reasons: dict[str, int] = {}
    max_target_tokens = args.max_target_tokens if args.max_target_tokens > 0 else None

    with args.manifest.open("r", encoding="utf-8") as handle:
        for line in handle:
            item = json.loads(line)
            row, skip_reason = convert_item(
                item,
                context_before=args.context_before,
                context_after=args.context_after,
                marker=args.marker,
                tokenizer=tokenizer,
                max_input_tokens=args.max_input_tokens,
                max_target_tokens=max_target_tokens,
                boundary_source=args.boundary_source,
                fallback_to_manifest=args.oracle_fallback_to_manifest,
            )
            if row is None:
                skipped += 1
                reason = skip_reason or "unknown"
                skip_reasons[reason] = skip_reasons.get(reason, 0) + 1
                continue

            split = row.pop("split")
            if split == "train":
                train_rows.append(row)
            else:
                test_rows.append(row)

    random.shuffle(train_rows)
    val_size = int(len(train_rows) * args.valid_split)
    valid_rows = train_rows[:val_size]
    train_rows = train_rows[val_size:]

    write_jsonl(args.output_dir / "train.jsonl", train_rows)
    write_jsonl(args.output_dir / "val.jsonl", valid_rows)
    write_jsonl(args.output_dir / "test.jsonl", test_rows)

    all_rows = train_rows + valid_rows + test_rows
    stats = {
        "tokenizer_name": args.tokenizer_name,
        "max_input_tokens": args.max_input_tokens,
        "max_target_tokens": max_target_tokens,
        "context_before": args.context_before,
        "context_after": args.context_after,
        "boundary_source": args.boundary_source,
        "oracle_fallback_to_manifest": args.oracle_fallback_to_manifest,
        "epsilon_boundary_available": EPSILON_BOUNDARY_AVAILABLE,
        "train": token_stats(train_rows),
        "valid": token_stats(valid_rows),
        "test": token_stats(test_rows),
        "all": token_stats(all_rows),
        "targets_over_512": sum(1 for row in all_rows if int(row["target_tokens"]) > 512),
        "skipped": skipped,
        "skip_reasons": skip_reasons,
    }
    with (args.output_dir / "token_stats.json").open("w", encoding="utf-8") as handle:
        json.dump(stats, handle, indent=2, ensure_ascii=False)

    print("Done.")
    print(f"Train: {len(train_rows)}")
    print(f"Valid: {len(valid_rows)}")
    print(f"Test : {len(test_rows)}")
    print(f"Skipped: {skipped}")
    print(f"Skip reasons: {json.dumps(skip_reasons, sort_keys=True)}")
    print(f"Max target tokens: {max_target_tokens}")
    print(f"Saved in: {args.output_dir}")
    print("Token stats:")
    print(json.dumps(stats["all"], indent=2, ensure_ascii=False))
    print(f"Targets over 512 tokens: {stats['targets_over_512']}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
