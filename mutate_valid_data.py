#!/usr/bin/env python3
# python3 mutate_valid_data.py \
#   --input-root data \
#   --formats all \
#   --mutation-types single,double,truncation \
#   --keep-per-file 3 \
#   --max-attempts 200 \
#   --seed 42
from __future__ import annotations

import argparse
import hashlib
import json
import random
import sys
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent
if str(SCRIPT_DIR) not in sys.path:
    sys.path.insert(0, str(SCRIPT_DIR))

from oracle import OracleResult, validate

PRINTABLE_ASCII = ["!", "^", "$", "%", "&"]
MUTATION_TYPES = {"single", "double", "truncation"}
DATASET_FORMATS = {"dot", "ini", "json", "obj", "sexp", "tinyc"}

ORACLE_FORMATS = {
    "dot": "dot",
    "ini": "ini",
    "json": "json",
    "obj": "obj",
    "sexp": "lisp",
    "tinyc": "c",
}
ORACLE_SUFFIXES = {
    "dot": ".dot",
    "ini": ".ini",
    "json": ".json",
    "obj": ".obj",
    "sexp": ".sexp",
    "tinyc": ".c",
}


def oracle_details(
    fmt: str,
    candidate: str | bytes | Path,
    *,
    candidate_is_path: bool = False,
) -> OracleResult:
    oracle_fmt = ORACLE_FORMATS.get(fmt)
    if oracle_fmt is None:
        raise ValueError(f"unsupported oracle format: {fmt}")

    result = validate(
        candidate,
        fmt=oracle_fmt,
        candidate_is_path=candidate_is_path,
        mode="details",
        suffix=ORACLE_SUFFIXES.get(fmt, ""),
    )
    assert isinstance(result, OracleResult)
    return result


def is_oracle_valid(
    fmt: str,
    candidate: str | bytes | Path,
    *,
    candidate_is_path: bool = False,
) -> bool:
    return oracle_details(fmt, candidate, candidate_is_path=candidate_is_path).valid


def mutate_single(data: bytes) -> tuple[bytes, dict[str, int | str]]:
    if not data:
        raise ValueError("cannot mutate empty file")

    pos = random.randrange(len(data) + 1)
    buf = bytearray(data)

    if pos >= len(buf):
        op = "insert"
    else:
        op = random.choice(["replace", "delete", "insert"])

    if op == "replace":
        original = buf[pos]
        ch = random.choice(PRINTABLE_ASCII)
        while ord(ch) == original:
            ch = random.choice(PRINTABLE_ASCII)
        buf[pos] = ord(ch)
    elif op == "delete":
        del buf[pos]
    else:
        ch = random.choice(PRINTABLE_ASCII)
        buf.insert(pos, ord(ch))

    return bytes(buf), {"operation": op, "position": pos}


def mutate_double(data: bytes) -> tuple[bytes, dict[str, int | str]]:
    if len(data) < 2:
        raise ValueError("file too small for double mutation")

    p1, p2 = sorted(random.sample(range(len(data)), 2))
    out = bytearray(data)
    offset = 0
    operations: list[str] = []

    for pos in (p1, p2):
        idx = pos + offset
        if idx >= len(out):
            op = "insert"
        else:
            op = random.choice(["replace", "delete", "insert"])

        if op == "replace" and idx < len(out):
            original = out[idx]
            ch = random.choice(PRINTABLE_ASCII)
            while ord(ch) == original:
                ch = random.choice(PRINTABLE_ASCII)
            out[idx] = ord(ch)
        elif op == "delete" and idx < len(out):
            del out[idx]
            offset -= 1
        else:
            ch = random.choice(PRINTABLE_ASCII)
            out.insert(idx, ord(ch))
            offset += 1
            op = "insert"

        operations.append(op)

    return bytes(out), {
        "position_1": p1,
        "position_2": p2,
        "operation_1": operations[0],
        "operation_2": operations[1],
    }


def mutate_truncation(data: bytes) -> tuple[bytes, dict[str, int]]:
    if len(data) < 4:
        raise ValueError("file too small for truncation")

    lo = len(data) // 2
    hi = len(data) - 1

    cut = int(random.triangular(lo, hi, hi))

    while cut < len(data) and data[cut] == ord('"'):
        cut = int(random.triangular(lo, hi, hi))

    return data[:cut], {"cut_position": cut}


def mutation_variant_limit(kind: str, data_len: int) -> int | None:
    if kind == "truncation":
        if data_len < 4:
            return 0
        lo = data_len // 2
        hi = data_len - 1
        return hi - lo + 1
    return None


def decode_text(data: bytes) -> str | None:
    try:
        return data.decode("utf-8")
    except UnicodeDecodeError:
        return None


def collect_formats(input_root: Path, requested: list[str], allowed_formats: set[str]) -> list[str]:
    available = sorted([d.name for d in input_root.iterdir() if d.is_dir()])
    supported = DATASET_FORMATS & set(ORACLE_FORMATS) & allowed_formats

    if not requested or requested == ["all"]:
        return [fmt for fmt in available if fmt in supported]

    unknown = [fmt for fmt in requested if fmt not in supported]
    for fmt in unknown:
        print(f"[warn] skipping unsupported or unavailable format: {fmt}", file=sys.stderr)

    return [fmt for fmt in requested if (input_root / fmt).is_dir() and fmt in supported]


def dataset_formats_for_splits(input_root: Path) -> set[str]:
    """Formats present in the train/test valid dataset, if that layout exists."""

    split_format_sets = []
    for split in ("train", "test"):
        valid_root = input_root / split / "valid"
        if not valid_root.is_dir():
            continue
        split_format_sets.append({p.name for p in valid_root.iterdir() if p.is_dir()})

    if not split_format_sets:
        return DATASET_FORMATS

    # Require a format to be present in every existing split so train/test stay aligned.
    return set.intersection(*split_format_sets) & DATASET_FORMATS


def pick_mutators(requested: list[str]) -> list[str]:
    if not requested or requested == ["all"]:
        return ["single", "double", "truncation"]

    unknown = [m for m in requested if m not in MUTATION_TYPES]
    if unknown:
        raise ValueError(f"unknown mutation types: {', '.join(unknown)}")

    return requested


def run_mutator(kind: str, data: bytes) -> tuple[bytes, dict[str, int | str]]:
    if kind == "single":
        return mutate_single(data)
    if kind == "double":
        return mutate_double(data)
    if kind == "truncation":
        return mutate_truncation(data)
    raise ValueError(f"unsupported mutation type: {kind}")


def write_manifest_line(path: Path, payload: dict[str, object]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("a", encoding="utf-8") as f:
        f.write(json.dumps(payload, ensure_ascii=True) + "\n")


def mutate_file(
    src_path: Path,
    fmt: str,
    fmt_root: Path,
    mutation_kind: str,
    out_root: Path,
    max_attempts: int,
    keep_per_file: int,
    manifest_path: Path,
) -> int:
    raw = src_path.read_bytes()
    source_text = decode_text(raw)

    if source_text is None:
        return 0

    try:
        source_is_valid = is_oracle_valid(fmt, src_path, candidate_is_path=True)
    except Exception as exc:
        print(f"[warn] oracle failed on source {src_path}: {exc}", file=sys.stderr)
        return 0

    if not source_is_valid:
        return 0

    successes = 0
    seen_outputs: set[str] = set()
    variant_limit = mutation_variant_limit(mutation_kind, len(raw))
    target_outputs = keep_per_file if variant_limit is None else min(keep_per_file, variant_limit)

    rel_path_in_format = src_path.relative_to(fmt_root)

    for idx_out in range(1, target_outputs + 1):
        produced = False

        for attempt in range(1, max_attempts + 1):
            try:
                mutated_bytes, mutation_details = run_mutator(mutation_kind, raw)
            except ValueError:
                break

            mutated_text = decode_text(mutated_bytes)
            if mutated_text is None:
                invalid = True
                oracle_result = "UNDECODABLE"
            else:
                try:
                    oracle_check = oracle_details(fmt, mutated_text)
                except Exception as exc:
                    print(f"[warn] oracle failed on mutation from {src_path}: {exc}", file=sys.stderr)
                    continue
                invalid = not oracle_check.valid
                oracle_result = oracle_check.result

            if not invalid:
                continue

            digest = hashlib.sha1(mutated_bytes).hexdigest()
            if digest in seen_outputs:
                continue
            seen_outputs.add(digest)

            out_dir = out_root / mutation_kind / fmt / rel_path_in_format.parent
            out_dir.mkdir(parents=True, exist_ok=True)

            out_name = f"{src_path.stem}_{idx_out}{src_path.suffix}"
            out_path = out_dir / out_name
            out_path.write_bytes(mutated_bytes)

            write_manifest_line(
                manifest_path,
                {
                    "source_file": str(src_path),
                    "output_file": str(out_path),
                    "format": fmt,
                    "mutation_type": mutation_kind,
                    "attempt": attempt,
                    "details": mutation_details,
                    "oracle_result": oracle_result,
                },
            )

            successes += 1
            produced = True
            break

        if not produced:
            break

    return successes


def parse_csv(value: str) -> list[str]:
    items = [item.strip() for item in value.split(",") if item.strip()]
    return items if items else ["all"]


def main() -> None:
    parser = argparse.ArgumentParser(
        description=(
            "Generate invalid files from valid files using single, double, "
            "and truncation mutations in one script."
        )
    )
    parser.add_argument(
        "--input-root",
        default="data",
        help="input root: either a single valid root such as data/valid or dataset root containing train/valid and test/valid",
    )
    parser.add_argument(
        "--output-root",
        default="data/invalid",
        help="output root for invalid outputs; if using dataset root mode and left as default, writes to data/train/invalid and data/test/invalid",
    )
    parser.add_argument(
        "--formats",
        default="all",
        help="comma-separated formats to process such as json,sexp,tinyc or all",
    )
    parser.add_argument(
        "--mutation-types",
        default="all",
        help="comma-separated mutations: single,double,truncation or all",
    )
    parser.add_argument("--max-attempts", type=int, default=200, help="max mutation attempts per output")
    parser.add_argument("--keep-per-file", type=int, default=1, help="invalid outputs per file and mutation type")
    parser.add_argument("--seed", type=int, default=42, help="random seed for reproducibility")
    parser.add_argument(
        "--manifest",
        default="data/invalid/mutation_manifest.jsonl",
        help="jsonl log file for generated invalid samples",
    )
    args = parser.parse_args()

    input_root = Path(args.input_root).resolve()
    output_root = Path(args.output_root).resolve()
    manifest_path = Path(args.manifest).resolve()

    if not input_root.exists():
        print(f"[err] input root not found: {input_root}", file=sys.stderr)
        sys.exit(1)

    split_jobs: list[tuple[str, Path, Path]] = []
    train_valid = input_root / "train" / "valid"
    test_valid = input_root / "test" / "valid"

    if train_valid.is_dir() or test_valid.is_dir():
        for split in ("train", "test"):
            valid_root = input_root / split / "valid"
            if not valid_root.is_dir():
                continue

            if args.output_root == "data/invalid":
                split_out = input_root / split / "invalid"
            else:
                split_out = output_root / split

            split_jobs.append((split, valid_root, split_out))
    else:
        split_jobs.append(("all", input_root, output_root))

    if not split_jobs:
        print("[err] no valid input roots found", file=sys.stderr)
        sys.exit(1)

    random.seed(args.seed)
    allowed_formats = dataset_formats_for_splits(input_root)

    try:
        mutation_kinds = pick_mutators(parse_csv(args.mutation_types))
    except ValueError as exc:
        print(f"[err] {exc}", file=sys.stderr)
        sys.exit(1)

    total_out = 0

    for split_name, split_input_root, split_output_root in split_jobs:
        formats = collect_formats(split_input_root, parse_csv(args.formats), allowed_formats)
        if not formats:
            print(f"[warn] no matching formats found under input root: {split_input_root}")
            continue

        print(f"[info] split={split_name} input={split_input_root}")

        for fmt in formats:
            fmt_dir = split_input_root / fmt
            files = sorted([p for p in fmt_dir.rglob("*") if p.is_file()])
            if not files:
                continue

            print(f"[info] format={fmt} files={len(files)}")

            for mutation_kind in mutation_kinds:
                created_for_kind = 0

                for file_path in files:
                    created = mutate_file(
                        src_path=file_path,
                        fmt=fmt,
                        fmt_root=fmt_dir,
                        mutation_kind=mutation_kind,
                        out_root=split_output_root,
                        max_attempts=args.max_attempts,
                        keep_per_file=args.keep_per_file,
                        manifest_path=manifest_path,
                    )
                    created_for_kind += created

                total_out += created_for_kind
                print(f"  [done] mutation={mutation_kind} generated={created_for_kind}")

    print(f"[done] total invalid files generated: {total_out}")
    print(f"[done] manifest: {manifest_path}")


if __name__ == "__main__":
    main()
