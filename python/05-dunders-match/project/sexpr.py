"""S-expression Calculator — dunders + pattern matching.

An S-expression is a nested list: (+ 1 (* 2 3))
"""

from __future__ import annotations

from typing import Any


# TODO: Implement the SExpr class with:
#   - __init__(self, op: str, *args: Any) — operator and operands
#   - __repr__(self) — unambiguous representation: SExpr('+', 1, SExpr('*', 2, 3))
#   - __str__(self) — Lisp-style: (+ 1 (* 2 3))
#   - __eq__(self, other: object) — structural equality
#   - __hash__(self) — hashable (needed for sets/maps)
# C# equivalent of __repr__/__str__: override ToString()
# C# equivalent of __eq__/__hash__: record auto-generates these
class SExpr:
    ...


# TODO: Implement evaluate(expr) using match/case
# C# equivalent: switch expression with positional patterns
def evaluate(expr: Any) -> int | float:
    """Evaluate an S-expression and return a number.

    match/case handles each case:
    - case int(n) — literal number
    - case float(n) — literal float
    - case ("+", left, right) — addition (recurse)
    - case ("-", left, right) — subtraction
    - case ("*", left, right) — multiplication
    - case ("/", left, right) — division
    - case _ — wildcard for errors

    Example:
        >>> evaluate(SExpr("+", 1, SExpr("*", 2, 3)))
        7
    """
    # TODO: implement
    ...


# TODO: Make SExpr support __add__, __mul__ so you can write:
#   SExpr("+", 1, 2) + SExpr("*", 3, 4)  →  SExpr("+", SExpr("+", 1, 2), SExpr("*", 3, 4))
# C# equivalent: public static SExpr operator +(SExpr a, SExpr b)
