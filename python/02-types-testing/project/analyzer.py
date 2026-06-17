"""CSV Stats Analyzer — with type hints and Protocol."""

from dataclasses import dataclass
from pathlib import Path
from typing import Any, Protocol

import sys


# TODO: Define a StatsProvider Protocol with a method:
#   def compute(self, values: list[float]) -> dict[str, float]: ...
# C# equivalent: interface IStatsProvider { Dictionary<string, double> Compute(List<double> values); }


# TODO: Define a @dataclass called StatsResult with fields:
#   total: float
#   avg: float
#   min_val: float
#   max_val: float
# C# equivalent: record StatsResult(double Total, double Avg, double Min, double Max);


def read_csv(path: str) -> tuple[list[str], list[list[str]]]:
    """Read CSV and return (headers, rows)."""
    # TODO: implement with type hints
    ...


def parse_float_column(rows: list[list[str]], col_idx: int) -> list[float]:
    """Extract column and parse as float."""
    # TODO: implement
    ...


def parse_int_column(rows: list[list[str]], col_idx: int) -> list[int]:
    """Extract column and parse as int."""
    # TODO: implement
    ...


def compute_stats(values: list[float]) -> dict[str, float]:
    """Return {total, avg, min, max}."""
    # TODO: compute and return stats
    ...


def main() -> None:
    """Entry point."""
    csv_path = Path(__file__).parent / "sales.csv"
    # TODO: read CSV, extract columns, compute and print stats


if __name__ == "__main__":
    main()
