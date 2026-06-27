"""Compatibility helpers for EpsilonRepair-style oracle use.

EpsilonRepair localizes the next repair boundary by binary-searching prefixes
with an oracle that distinguishes CORRECT, INCORRECT, and INCOMPLETE. These
helpers keep RepairFormer on that same contract instead of using paired-file
diffs to locate the boundary.
"""

from __future__ import annotations

from dataclasses import dataclass

from oracle import OracleResult, validate


ORACLE_FORMATS = {
    "tinyc": "c",
    "c": "c",
    "sexp": "lisp",
    "lisp": "lisp",
}

ORACLE_SUFFIXES = {
    "dot": ".dot",
    "ini": ".ini",
    "json": ".json",
    "obj": ".obj",
    "tinyc": ".c",
    "c": ".c",
    "sexp": ".sexp",
    "lisp": ".lisp",
}


@dataclass
class OracleRunStats:
    total: int = 0
    correct: int = 0
    incorrect: int = 0
    incomplete: int = 0

    def record(self, result: OracleResult) -> None:
        self.total += 1
        if result.valid:
            self.correct += 1
        elif result.incomplete:
            self.incomplete += 1
        else:
            self.incorrect += 1

    def snapshot(self) -> dict[str, int]:
        return {
            "oracle_runs": self.total,
            "correct_runs": self.correct,
            "incorrect_runs": self.incorrect,
            "incomplete_runs": self.incomplete,
        }


@dataclass(frozen=True)
class BoundaryResult:
    boundary: int
    initial_status: str
    latest_status: str
    oracle_runs: int


def oracle_format(fmt: str) -> str:
    return ORACLE_FORMATS.get(fmt.lower(), fmt.lower())


def oracle_suffix(fmt: str) -> str:
    key = fmt.lower().lstrip(".")
    return ORACLE_SUFFIXES.get(key, f".{key}")


def validate_with_oracle(
    candidate: str | bytes,
    fmt: str,
    *,
    stats: OracleRunStats | None = None,
) -> OracleResult:
    result = validate(
        candidate,
        fmt=oracle_format(fmt),
        candidate_is_path=False,
        mode="details",
        suffix=oracle_suffix(fmt),
    )
    assert isinstance(result, OracleResult)
    if stats is not None:
        stats.record(result)
    return result


def epsilonrepair_fault_boundary(
    data: bytes,
    fmt: str,
    *,
    stats: OracleRunStats | None = None,
    initial_result: OracleResult | None = None,
) -> BoundaryResult:
    """Return the next EpsilonRepair boundary for ``data``.

    This mirrors ``BinarySearch.binarySearchFaultLocation`` from the artifact:
    validate the whole input, return EOF for CORRECT/INCOMPLETE, otherwise
    binary-search the first prefix that remains INCORRECT.
    """

    active_stats = stats if stats is not None else OracleRunStats()
    stats_before = active_stats.total
    if initial_result is None:
        initial_result = validate_with_oracle(data, fmt, stats=active_stats)

    latest = initial_result
    if latest.incomplete or latest.valid:
        oracle_runs = active_stats.total - stats_before
        return BoundaryResult(
            boundary=len(data),
            initial_status=initial_result.result,
            latest_status=latest.result,
            oracle_runs=oracle_runs,
        )

    lowerbound = 0
    upperbound = len(data)
    while lowerbound + 1 < upperbound:
        mid = (lowerbound + upperbound) // 2
        latest = validate_with_oracle(data[:mid], fmt, stats=active_stats)
        if latest.invalid:
            upperbound = mid
        else:
            lowerbound = mid

    oracle_runs = active_stats.total - stats_before
    return BoundaryResult(
        boundary=lowerbound,
        initial_status=initial_result.result,
        latest_status=latest.result,
        oracle_runs=oracle_runs,
    )
