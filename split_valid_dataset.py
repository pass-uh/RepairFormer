#!/usr/bin/env python3

from __future__ import annotations

import argparse
import json
import random
import shutil
from pathlib import Path


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description=(
            "Split data/valid into train and test folders with a random per-category split."
        )
    )
    parser.add_argument(
        "--input-root",
        type=Path,
        default=Path("data/raw"),
        help="Input dataset root (default: data/valid)",
    )
    parser.add_argument(
        "--train-root",
        type=Path,
        default=Path("data/train"),
        help="Output train split root; data is written to <train-root>/valid",
    )
    parser.add_argument(
        "--test-root",
        type=Path,
        default=Path("data/test"),
        help="Output test split root; data is written to <test-root>/valid",
    )
    parser.add_argument(
        "--test-ratio",
        type=float,
        default=0.1,
        help="Fraction of files to place in test for each category (default: 0.2)",
    )
    parser.add_argument(
        "--seed",
        type=int,
        default=42,
        help="Random seed for reproducibility (default: 42)",
    )
    parser.add_argument(
        "--overwrite",
        action="store_true",
        help="Delete existing train/test folders before writing outputs",
    )
    return parser.parse_args()


def ensure_clean_dir(path: Path, overwrite: bool) -> None:
    if path.exists():
        if not overwrite:
            raise FileExistsError(
                f"Output folder already exists: {path}. Use --overwrite to replace it."
            )
        shutil.rmtree(path)
    path.mkdir(parents=True, exist_ok=True)


def get_category_dirs(input_root: Path) -> list[Path]:
    return sorted([p for p in input_root.iterdir() if p.is_dir()])


def compute_test_count(total: int, test_ratio: float) -> int:
    if total <= 1:
        return 0

    raw = round(total * test_ratio)
    return min(max(raw, 1), total - 1)


def copy_files(files: list[Path], src_root: Path, dst_root: Path) -> set[str]:
    copied_rel_paths: set[str] = set()

    for src in files:
        rel = src.relative_to(src_root)
        dst = dst_root / rel
        dst.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(src, dst)
        copied_rel_paths.add(rel.as_posix())

    return copied_rel_paths


def split_metadata(
    input_root: Path,
    train_valid_root: Path,
    test_valid_root: Path,
    train_rel_paths: set[str],
    test_rel_paths: set[str],
) -> None:
    src_meta = input_root / "metadata.jsonl"
    if not src_meta.exists():
        return

    train_meta = train_valid_root / "metadata.jsonl"
    test_meta = test_valid_root / "metadata.jsonl"

    train_rows = 0
    test_rows = 0

    with src_meta.open("r", encoding="utf-8") as in_f, train_meta.open(
        "w", encoding="utf-8"
    ) as train_f, test_meta.open("w", encoding="utf-8") as test_f:
        for line in in_f:
            if not line.strip():
                continue

            obj = json.loads(line)
            saved_to = obj.get("saved_to")
            if not isinstance(saved_to, str):
                continue

            rel_path = _metadata_saved_to_relative(saved_to, input_root)
            if rel_path is None:
                continue

            if rel_path in train_rel_paths:
                train_f.write(line)
                train_rows += 1
            elif rel_path in test_rel_paths:
                test_f.write(line)
                test_rows += 1

    print(f"metadata rows -> train: {train_rows}, test: {test_rows}")


def _metadata_saved_to_relative(saved_to: str, input_root: Path) -> str | None:
    saved_path = Path(saved_to)

    try:
        rel_to_input = saved_path.relative_to(input_root)
        return rel_to_input.as_posix()
    except ValueError:
        pass

    marker = f"{input_root.as_posix().rstrip('/')}/"
    norm_saved = saved_path.as_posix()
    if marker in norm_saved:
        return norm_saved.split(marker, maxsplit=1)[1]

    return None


def main() -> None:
    args = parse_args()

    if not args.input_root.exists() or not args.input_root.is_dir():
        raise FileNotFoundError(f"Input root does not exist: {args.input_root}")

    if not 0 < args.test_ratio < 1:
        raise ValueError("--test-ratio must be between 0 and 1")

    random.seed(args.seed)

    ensure_clean_dir(args.train_root, args.overwrite)
    ensure_clean_dir(args.test_root, args.overwrite)

    train_valid_root = args.train_root / "valid"
    test_valid_root = args.test_root / "valid"
    train_valid_root.mkdir(parents=True, exist_ok=True)
    test_valid_root.mkdir(parents=True, exist_ok=True)

    categories = get_category_dirs(args.input_root)
    if not categories:
        raise RuntimeError(f"No category folders found under {args.input_root}")

    all_train_rel_paths: set[str] = set()
    all_test_rel_paths: set[str] = set()

    print(f"Splitting {len(categories)} categories from {args.input_root}...")

    for category_dir in categories:
        files = sorted([p for p in category_dir.rglob("*") if p.is_file()])
        random.shuffle(files)

        n_total = len(files)
        n_test = compute_test_count(n_total, args.test_ratio)
        test_files = files[:n_test]
        train_files = files[n_test:]

        train_rel = copy_files(train_files, args.input_root, train_valid_root)
        test_rel = copy_files(test_files, args.input_root, test_valid_root)

        all_train_rel_paths.update(train_rel)
        all_test_rel_paths.update(test_rel)

        print(
            f"{category_dir.name}: total={n_total}, "
            f"train={len(train_files)}, test={len(test_files)}"
        )

    split_metadata(
        args.input_root,
        train_valid_root,
        test_valid_root,
        all_train_rel_paths,
        all_test_rel_paths,
    )

    print(f"Done. Train data -> {train_valid_root}")
    print(f"Done. Test data  -> {test_valid_root}")


if __name__ == "__main__":
    main()