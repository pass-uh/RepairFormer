"""Known local validator locations."""

from __future__ import annotations

from pathlib import Path

ORACLE_ROOT = Path(__file__).resolve().parent
SUBJECTS_ROOT = ORACLE_ROOT / "subjects"

FORMAT_COMMANDS = {
    "c": "tiny/tiny",
    "csv": "csv/csvparser",
    "dot": "dot/dot_parser",
    "ini": "ini/ini",
    "json": "cjson/cjson",
    "lisp": "sexp-parser/sexp",
    "mjs": "mjs/mjs",
    "obj": "obj/obj_parser",
    "tri": "tri/tri",
}


def resolve_format_command(fmt: str, *, subjects_root: str | Path | None = None) -> str:
    """Return the validator command for a known local format."""

    key = fmt.lower().lstrip(".")
    if key not in FORMAT_COMMANDS:
        supported = ", ".join(sorted(FORMAT_COMMANDS))
        raise KeyError(f"Unsupported format {fmt!r}. Supported formats: {supported}")

    root = Path(subjects_root).expanduser().resolve() if subjects_root is not None else SUBJECTS_ROOT
    return str(root / FORMAT_COMMANDS[key])
