"""CSV Sales Analyzer — port of C# pseudocode to Python.

TODO: Complete all marked sections.
"""

from pathlib import Path
from typing import TextIO


def read_csv(path: str) -> tuple[list[str], list[list[str]]]:
    """Read a CSV file and return (headers, rows).

    TODO: Open the file using a context manager (with open(...) as f:).
    Split the first line into headers, then read remaining lines as rows.
    Remove any trailing whitespace/newlines with .strip().
    """
    # TODO: implement
    ...


def parse_float_column(rows: list[list[str]], col_idx: int) -> list[float]:
    """Extract a column and parse as float.

    TODO: Use a list comprehension to get rows[col_idx] parsed as float.
    """
    # TODO: implement
    ...


def parse_int_column(rows: list[list[str]], col_idx: int) -> list[int]:
    """Extract a column and parse as int. Same pattern as above."""
    # TODO: implement
    ...


def compute_stats(values: list[int | float]) -> dict[str, float]:
    """Return {total, avg, min, max} for a list of numbers."""
    # TODO: compute and return the four stats
    ...


def main() -> None:
    """Main entry point — C# equivalent of static void Main()."""
    csv_path = Path(__file__).parent / "sales.csv"

    # TODO: call read_csv, extract price (col 3) and quantity (col 4)
    # TODO: compute stats for each
    # TODO: print results with f-strings


# TODO: add if __name__ == "__main__": guard to call main()


# === EXERCISES (optional) ===
# 1. Add --summary flag using sys.argv
# 2. Wrap parse calls in try/except to skip malformed rows
# 3. Find top-3 products by revenue (price * quantity)
