"""S-expression Calculator — complete solution with dunders + match/case."""

from __future__ import annotations

from typing import Any


class SExpr:
    """An S-expression node: (op arg1 arg2 ...).

    Dunders implemented:
      - __repr__ / __str__   → C# ToString()
      - __eq__  / __hash__   → C# Equals() / GetHashCode()
      - __add__ / __mul__    → C# operator overloading
    """

    def __init__(self, op: str, *args: Any) -> None:
        self.op = op
        self.args = args

    def __repr__(self) -> str:
        """Unambiguous representation (for debugging / REPL).
        >>> repr(SExpr('+', 1, SExpr('*', 2, 3)))
        "SExpr('+', 1, SExpr('*', 2, 3))"
        """
        args_repr = ", ".join(repr(a) for a in self.args)
        return f"SExpr({self.op!r}, {args_repr})"

    def __str__(self) -> str:
        """Lisp-style string (for display).
        >>> str(SExpr('+', 1, SExpr('*', 2, 3)))
        '(+ 1 (* 2 3))'
        """
        parts = " ".join(str(a) for a in self.args)
        return f"({self.op} {parts})"

    def __eq__(self, other: object) -> bool:
        """Structural equality — C# record Equals()."""
        if not isinstance(other, SExpr):
            return NotImplemented
        return self.op == other.op and self.args == other.args

    def __hash__(self) -> int:
        """Hashable — needed for sets/dict keys.
        C# record GetHashCode().
        """
        return hash((self.op, self.args))

    # Operator overloading: C# public static SExpr operator +(SExpr a, SExpr b)
    def __add__(self, other: SExpr) -> SExpr:
        return SExpr("+", self, other)

    def __mul__(self, other: SExpr) -> SExpr:
        return SExpr("*", self, other)


def evaluate(expr: Any) -> int | float:
    """Evaluate an S-expression using structural pattern matching.

    >>> evaluate(SExpr("+", 1, SExpr("*", 2, 3)))
    7
    >>> evaluate(42)
    42
    >>> evaluate(SExpr("/", 10, 3))  # doctest: +SKIP
    3.333...
    """
    match expr:
        case int(n):
            return n
        case float(n):
            return n
        case SExpr(op="+", args=(left, right)):
            return evaluate(left) + evaluate(right)
        case SExpr(op="-", args=(left, right)):
            return evaluate(left) - evaluate(right)
        case SExpr(op="*", args=(left, right)):
            return evaluate(left) * evaluate(right)
        case SExpr(op="/", args=(left, right)):
            return evaluate(left) / evaluate(right)
        case _:
            raise ValueError(f"Cannot evaluate: {expr!r}")


def evaluate_nary(expr: Any) -> int | float:
    """Evaluate S-expressions with arbitrary arity (variadic).

    >>> evaluate_nary(SExpr("+", 1, 2, 3))
    6
    >>> evaluate_nary(SExpr("*"))
    1
    """
    match expr:
        case int(n):
            return n
        case float(n):
            return n
        case SExpr(op="+", args=args):
            result = 0
            for a in args:
                result += evaluate_nary(a)
            return result
        case SExpr(op="*", args=args):
            result = 1
            for a in args:
                result *= evaluate_nary(a)
            return result
        case _:
            raise ValueError(f"Cannot evaluate: {expr!r}")
