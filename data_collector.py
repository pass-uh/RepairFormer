#!/usr/bin/env python3
"""Collect GitHub files with the strict RepairFormer oracle.

This collector is for benchmark-style data, matching the epsilonrepair flow:
download a candidate, run the subject parser, save CORRECT candidates under
data/valid, and save oracle-rejected real-world candidates under
data/realworld_invalid.

GITHUB_TOKEN=..... python3 data_collector.py \
  --formats dot ini json obj sexp tinyc \
  --target 1000 \
  --pages-per-query 50

"""

from __future__ import annotations

import argparse
import base64
import hashlib
import json
import os
import random
import re
import sys
import time
from dataclasses import dataclass
from pathlib import Path
from typing import Iterable, Optional, Sequence

import requests

SCRIPT_DIR = Path(__file__).resolve().parent
if str(SCRIPT_DIR) not in sys.path:
    sys.path.insert(0, str(SCRIPT_DIR))

from oracle import OracleResult, validate


API_ROOT = "https://api.github.com"
USER_AGENT = "repairformer-strict-oracle-collector/1.0"

FORMAT_MAP = {
    "dot": "dot",
    "ini": "ini",
    "json": "json",
    "obj": "obj",
    "sexp": "lisp",
    "tinyc": "c",
}

DEFAULT_TARGETS = {
    "json": 1000,
    "ini": 1000,
    "sexp": 1000,
    "tinyc": 1000,
    "obj": 1000,
    "dot": 1000,
}

SEARCH_SPECS = {
    "json": [
        'extension:json size:10..20000',
        'extension:jsonl size:10..20000',
    ],
    "ini": [
        'extension:ini size:10..20000',
        'extension:cfg size:10..20000',
        'extension:conf size:10..20000',
    ],
    "sexp": [
        'extension:sexp size:10..20000',
    ],
    "tinyc": [
        'extension:c "int main" "return" size:10..20000',
        'extension:c "while" "return" size:10..20000',
    ],
    "obj": [
        'extension:obj "v " "f " size:10..20000',
    ],
    "dot": [
        'extension:dot "digraph" size:10..20000',
        'extension:dot "graph" size:10..20000',
    ],
}

FALLBACK_EXTENSIONS = {
    "json": ".json",
    "ini": ".ini",
    "sexp": ".sexp",
    "tinyc": ".c",
    "obj": ".obj",
    "dot": ".dot",
}

REPO_BLACKLIST_PATTERNS = [
    r"/vendor/",
    r"/third_party/",
    r"/node_modules/",
    r"/build/",
    r"/dist/",
    r"/target/",
    r"/generated/",
]


@dataclass(frozen=True)
class Candidate:
    text: str
    source_path: str
    source_url: str
    chunk_index: Optional[int] = None


def make_session(token: str) -> requests.Session:
    session = requests.Session()
    session.headers.update(
        {
            "Accept": "application/vnd.github+json",
            "User-Agent": USER_AGENT,
            "X-GitHub-Api-Version": "2022-11-28",
            "Authorization": "Bearer " + token,
        }
    )
    return session


def sha256_text(text: str) -> str:
    return hashlib.sha256(text.encode("utf-8", errors="ignore")).hexdigest()


def looks_blacklisted(path_str: str) -> bool:
    lowered = path_str.lower()
    return any(re.search(pattern, lowered) for pattern in REPO_BLACKLIST_PATTERNS)


def sanitize_ext(fmt: str, original_path: str) -> str:
    suffix = Path(original_path).suffix.lower()
    if suffix:
        return suffix
    return FALLBACK_EXTENSIONS.get(fmt, ".txt")


def count_existing_files(root: Path, fmt: str) -> int:
    fmt_dir = root / fmt
    if not fmt_dir.exists():
        return 0
    return sum(1 for path in fmt_dir.iterdir() if path.is_file())


def load_existing_hashes(meta_path: Path) -> set[str]:
    hashes: set[str] = set()
    if not meta_path.exists():
        return hashes

    with meta_path.open("r", encoding="utf-8") as handle:
        for line in handle:
            try:
                row = json.loads(line)
            except json.JSONDecodeError:
                continue
            if "sha256" in row:
                hashes.add(row["sha256"])
    return hashes


def append_metadata(meta_path: Path, row: dict) -> None:
    meta_path.parent.mkdir(parents=True, exist_ok=True)
    with meta_path.open("a", encoding="utf-8") as handle:
        handle.write(json.dumps(row, ensure_ascii=True) + "\n")


def search_code(session: requests.Session, query: str, page: int, per_page: int) -> list[dict]:
    response = session.get(
        API_ROOT + "/search/code",
        params={"q": query, "per_page": per_page, "page": page},
    )
    if response.status_code != 200:
        print(f"[search-skip] status={response.status_code} query={query!r} page={page}")
        return []
    return response.json().get("items", [])


def fetch_file(
    session: requests.Session,
    owner: str,
    repo: str,
    path: str,
    *,
    max_bytes: int,
) -> Optional[tuple[bytes, str]]:
    response = session.get(API_ROOT + f"/repos/{owner}/{repo}/contents/{path}")
    if response.status_code != 200:
        return None

    payload = response.json()
    if isinstance(payload, list) or payload.get("type") != "file":
        return None
    if payload.get("size", 0) > max_bytes:
        return None

    download_url = payload.get("download_url")
    if download_url:
        raw = session.get(download_url)
        if raw.status_code == 200 and len(raw.content) <= max_bytes:
            return raw.content, download_url
        return None

    encoded = payload.get("content")
    if encoded:
        data = base64.b64decode(encoded)
        if len(data) <= max_bytes:
            return data, ""
    return None


def decode_text(data: bytes) -> Optional[str]:
    try:
        return data.decode("utf-8")
    except UnicodeDecodeError:
        return None


def iter_candidates(
    data: bytes,
    *,
    source_path: str,
    source_url: str,
    split_blank_lines: bool,
    min_chars: int,
    max_chars: int,
) -> Iterable[Candidate]:
    text = decode_text(data)
    if text is None:
        return

    if split_blank_lines:
        parts = [part.strip() for part in text.split("\n\n") if part.strip()]
    else:
        parts = [text.strip()]

    for idx, part in enumerate(parts, 1):
        if min_chars <= len(part) <= max_chars:
            yield Candidate(
                text=part,
                source_path=source_path,
                source_url=source_url,
                chunk_index=idx if split_blank_lines else None,
            )


def oracle_check(fmt: str, text: str) -> OracleResult:
    oracle_fmt = FORMAT_MAP[fmt]
    suffix = FALLBACK_EXTENSIONS.get(fmt, "")
    result = validate(text, fmt=oracle_fmt, suffix=suffix, mode="details")
    assert isinstance(result, OracleResult)
    return result


def save_candidate(root: Path, fmt: str, text: str, idx: int, ext: str) -> Path:
    fmt_dir = root / fmt
    fmt_dir.mkdir(parents=True, exist_ok=True)
    out_path = fmt_dir / f"{fmt}_{idx:06d}{ext}"
    out_path.write_text(text, encoding="utf-8")
    return out_path


def parse_args(argv: Optional[Sequence[str]] = None) -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Download GitHub files and split them with the strict oracle."
    )
    parser.add_argument(
        "--valid-root",
        type=Path,
        default=SCRIPT_DIR / "data/valid",
        help="Output root for strict-oracle-valid files (default: RepairFormer/data/valid)",
    )
    parser.add_argument(
        "--invalid-root",
        type=Path,
        default=SCRIPT_DIR / "data/realworld_invalid",
        help="Output root for strict-oracle-rejected files (default: RepairFormer/data/realworld_invalid)",
    )
    parser.add_argument(
        "--formats",
        nargs="+",
        choices=sorted(FORMAT_MAP),
        default=["ini", "json", "sexp", "tinyc"],
        help="Formats to collect (default: ini json sexp tinyc)",
    )
    parser.add_argument(
        "--target",
        type=int,
        help="Strict-oracle-valid files per selected format. Defaults to built-in per-format targets.",
    )
    parser.add_argument("--pages-per-query", type=int, default=20)
    parser.add_argument("--per-page", type=int, default=100)
    parser.add_argument("--max-bytes", type=int, default=20000)
    parser.add_argument("--min-chars", type=int, default=5)
    parser.add_argument("--max-chars", type=int, default=20000)
    parser.add_argument("--pause", type=float, default=0.7)
    parser.add_argument(
        "--max-invalid-per-format",
        type=int,
        default=1000,
        help="Maximum rejected files to save per format (default: 1000). Use 0 to disable saving invalid files.",
    )
    parser.add_argument(
        "--split-blank-lines",
        action="store_true",
        help="Also try blank-line separated chunks from each downloaded file.",
    )
    parser.add_argument(
        "--token",
        default=os.environ.get("GITHUB_TOKEN", "").strip(),
        help="GitHub token. Defaults to GITHUB_TOKEN.",
    )
    parser.add_argument("--seed", type=int, default=42)
    return parser.parse_args(argv)


def main(argv: Optional[Sequence[str]] = None) -> int:
    args = parse_args(argv)
    if not args.token:
        raise SystemExit("GitHub token missing. Set GITHUB_TOKEN or pass --token.")

    random.seed(args.seed)
    session = make_session(args.token)
    valid_root = args.valid_root.resolve()
    invalid_root = args.invalid_root.resolve()
    valid_meta_path = valid_root / "metadata.jsonl"
    invalid_meta_path = invalid_root / "metadata.jsonl"
    seen_hashes = load_existing_hashes(valid_meta_path) | load_existing_hashes(invalid_meta_path)
    next_valid_indices = {fmt: count_existing_files(valid_root, fmt) for fmt in args.formats}
    next_invalid_indices = {fmt: count_existing_files(invalid_root, fmt) for fmt in args.formats}
    kept_counts = {fmt: 0 for fmt in args.formats}
    saved_invalid_counts = {fmt: 0 for fmt in args.formats}
    rejected_counts = {fmt: 0 for fmt in args.formats}
    error_counts = {fmt: 0 for fmt in args.formats}
    seen_paths: set[str] = set()

    for fmt in args.formats:
        (valid_root / fmt).mkdir(parents=True, exist_ok=True)
        if args.max_invalid_per_format != 0:
            (invalid_root / fmt).mkdir(parents=True, exist_ok=True)

    print(f"Saving strict-oracle-valid files under: {valid_root}")
    if args.max_invalid_per_format == 0:
        print("Not saving strict-oracle-rejected files (--max-invalid-per-format 0)")
    else:
        print(f"Saving strict-oracle-rejected files under: {invalid_root}")

    for fmt in args.formats:
        target = args.target if args.target is not None else DEFAULT_TARGETS[fmt]
        print(
            f"\nFORMAT {fmt}: existing_valid={next_valid_indices[fmt]}, "
            f"existing_invalid={next_invalid_indices[fmt]}, new_valid_target={target}"
        )

        for query in SEARCH_SPECS[fmt]:
            if kept_counts[fmt] >= target:
                break

            print(f"SEARCH: {query}")
            for page in range(1, args.pages_per_query + 1):
                if kept_counts[fmt] >= target:
                    break

                items = search_code(session, query, page, args.per_page)
                if not items:
                    break

                random.shuffle(items)

                for item in items:
                    if kept_counts[fmt] >= target:
                        break

                    repo_full_name = item.get("repository", {}).get("full_name", "")
                    source_path = item.get("path", "")
                    path_key = repo_full_name + ":" + source_path
                    if not repo_full_name or not source_path or path_key in seen_paths:
                        continue
                    seen_paths.add(path_key)

                    if looks_blacklisted(source_path):
                        continue

                    try:
                        owner, repo = repo_full_name.split("/", 1)
                    except ValueError:
                        continue

                    fetched = fetch_file(
                        session,
                        owner,
                        repo,
                        source_path,
                        max_bytes=args.max_bytes,
                    )
                    time.sleep(args.pause)
                    if not fetched:
                        continue

                    data, download_url = fetched
                    for candidate in iter_candidates(
                        data,
                        source_path=source_path,
                        source_url=item.get("html_url") or download_url,
                        split_blank_lines=args.split_blank_lines,
                        min_chars=args.min_chars,
                        max_chars=args.max_chars,
                    ):
                        if kept_counts[fmt] >= target:
                            break

                        digest = sha256_text(candidate.text)
                        if digest in seen_hashes:
                            continue

                        try:
                            details = oracle_check(fmt, candidate.text)
                        except Exception as exc:
                            error_counts[fmt] += 1
                            print(f"[oracle-error] {fmt} {source_path}: {exc}")
                            continue

                        if not details.valid:
                            rejected_counts[fmt] += 1
                            if (
                                args.max_invalid_per_format > 0
                                and saved_invalid_counts[fmt] < args.max_invalid_per_format
                            ):
                                seen_hashes.add(digest)
                                ext = sanitize_ext(fmt, source_path)
                                invalid_path = save_candidate(
                                    invalid_root,
                                    fmt,
                                    candidate.text,
                                    next_invalid_indices[fmt],
                                    ext,
                                )
                                append_metadata(
                                    invalid_meta_path,
                                    {
                                        "format": fmt,
                                        "oracle_format": FORMAT_MAP[fmt],
                                        "repo": repo_full_name,
                                        "path": source_path,
                                        "chunk_index": candidate.chunk_index,
                                        "saved_to": str(invalid_path),
                                        "sha256": digest,
                                        "chars": len(candidate.text),
                                        "url": candidate.source_url,
                                        "oracle_status": details.result,
                                        "oracle_exit_code": details.exit_code,
                                        "oracle_signal": details.signal,
                                        "oracle_command": details.command,
                                    },
                                )
                                next_invalid_indices[fmt] += 1
                                saved_invalid_counts[fmt] += 1
                            continue

                        seen_hashes.add(digest)
                        ext = sanitize_ext(fmt, source_path)
                        out_path = save_candidate(
                            valid_root,
                            fmt,
                            candidate.text,
                            next_valid_indices[fmt],
                            ext,
                        )

                        append_metadata(
                            valid_meta_path,
                            {
                                "format": fmt,
                                "oracle_format": FORMAT_MAP[fmt],
                                "repo": repo_full_name,
                                "path": source_path,
                                "chunk_index": candidate.chunk_index,
                                "saved_to": str(out_path),
                                "sha256": digest,
                                "chars": len(candidate.text),
                                "url": candidate.source_url,
                                "oracle_status": details.result,
                                "oracle_exit_code": details.exit_code,
                                "oracle_signal": details.signal,
                                "oracle_command": details.command,
                            },
                        )

                        next_valid_indices[fmt] += 1
                        kept_counts[fmt] += 1
                        if kept_counts[fmt] % 10 == 0:
                            print(
                                f"saved {kept_counts[fmt]} {fmt} "
                                f"(rejected={rejected_counts[fmt]}, errors={error_counts[fmt]})"
                            )

        print(
            f"DONE {fmt}: saved={kept_counts[fmt]} "
            f"rejected={rejected_counts[fmt]} saved_invalid={saved_invalid_counts[fmt]} "
            f"errors={error_counts[fmt]}"
        )

    summary_path = valid_root / "oracle_collection_summary.json"
    with summary_path.open("w", encoding="utf-8") as handle:
        json.dump(
            {
                "valid_root": str(valid_root),
                "invalid_root": str(invalid_root),
                "kept": kept_counts,
                "rejected": rejected_counts,
                "saved_invalid": saved_invalid_counts,
                "errors": error_counts,
            },
            handle,
            indent=2,
        )

    print("\nSUMMARY")
    print(
        json.dumps(
            {
                "kept": kept_counts,
                "rejected": rejected_counts,
                "saved_invalid": saved_invalid_counts,
                "errors": error_counts,
            },
            indent=2,
        )
    )
    print("valid metadata saved to", valid_meta_path)
    print("invalid metadata saved to", invalid_meta_path)
    print("summary saved to", summary_path)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
