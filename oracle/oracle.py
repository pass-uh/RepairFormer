"""Python API for validation backed by a C++ runner."""

from __future__ import annotations

import json
import subprocess
from dataclasses import dataclass
from pathlib import Path

try:
    from typing import Literal
except ImportError:  # Python < 3.8 compatibility
    from typing_extensions import Literal

try:
    from .formats import resolve_format_command
except ImportError:  # Allows running oracle.py directly from this folder.
    from formats import resolve_format_command

ParseResult = Literal["CORRECT", "INCORRECT", "INCOMPLETE"]
ReturnMode = Literal["valid", "invalid", "status", "details"]

PACKAGE_ROOT = Path(__file__).resolve().parent
RUNNER_PATH = PACKAGE_ROOT / "oracle_runner"
RUNNER_SOURCE = PACKAGE_ROOT / "oracle.cpp"


@dataclass(frozen=True)
class OracleResult:
    result: ParseResult
    valid: bool
    invalid: bool
    incomplete: bool
    exit_code: int
    signal: int
    command: str


def ensure_runner(*, rebuild: bool = False) -> Path:
    """Build the C++ runner if it is missing or stale."""

    if rebuild or not RUNNER_PATH.exists() or RUNNER_PATH.stat().st_mtime < RUNNER_SOURCE.stat().st_mtime:
        subprocess.run(
            ["c++", "-std=c++17", "-O2", "-Wall", "-Wextra", str(RUNNER_SOURCE), "-o", str(RUNNER_PATH)],
            check=True,
        )
    return RUNNER_PATH


def validate(
    candidate: str | bytes | Path,
    *,
    fmt: str | None = None,
    validator_command: str | None = None,
    candidate_is_path: bool = False,
    mode: ReturnMode = "details",
    suffix: str = "",
    subjects_root: str | Path | None = None,
    runner_path: str | Path | None = None,
    rebuild_runner: bool = False,
) -> bool | ParseResult | OracleResult:
    """Validate a candidate using the C++ runner.

    Provide either ``fmt`` for a known local format or ``validator_command`` for
    a custom validator. Candidate text is sent to the C++ runner over stdin so
    the runner performs temp-file creation and validator invocation.
    """

    if validator_command is None:
        if fmt is None:
            raise ValueError("fmt or validator_command is required")
        validator_command = resolve_format_command(fmt, subjects_root=subjects_root)

    runner = Path(runner_path) if runner_path is not None else ensure_runner(rebuild=rebuild_runner)
    command = [str(runner), validator_command, "--mode", "json"]

    input_data: str | bytes | None
    if candidate_is_path:
        command.extend([str(candidate), "--path"])
        input_data = None
    else:
        command.append("--stdin")
        if suffix:
            command.extend(["--suffix", suffix])
        input_data = candidate if isinstance(candidate, bytes) else str(candidate)

    completed = subprocess.run(
        command,
        input=input_data,
        capture_output=True,
        text=not isinstance(input_data, bytes),
        check=False,
    )
    if completed.returncode != 0:
        raise RuntimeError(
            f"C++ oracle runner failed with exit code {completed.returncode}: {completed.stderr.strip()}"
        )

    payload = json.loads(completed.stdout)
    result = OracleResult(
        result=payload["result"],
        valid=payload["valid"],
        invalid=payload["invalid"],
        incomplete=payload["incomplete"],
        exit_code=payload["exit_code"],
        signal=payload["signal"],
        command=payload["command"],
    )

    if mode == "valid":
        return result.valid
    if mode == "invalid":
        return result.invalid
    if mode == "status":
        return result.result
    if mode == "details":
        return result
    raise ValueError(f"Unsupported mode: {mode}")


# Backward-friendly alias for callers that prefer explicit naming.
run_oracle = validate
