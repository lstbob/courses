"""Tests for the CSV analyzer — TODO: write all tests."""

from typing import Any

import pytest

# TODO: import compute_stats, parse_float_column, StatsResult, etc.


# TODO: Write a parametrized test for compute_stats
# C# equivalent: [Theory] [InlineData([1.0, 2.0, 3.0], 6.0, 2.0, 1.0, 3.0)]
#
# @pytest.mark.parametrize("values, expected_total, expected_avg, expected_min, expected_max", [
#     ([1.0, 2.0, 3.0], 6.0, 2.0, 1.0, 3.0),
#     ([5.0], 5.0, 5.0, 5.0, 5.0),
#     ([], 0.0, 0.0, 0.0, 0.0),  # what should happen here?
# ])
# def test_compute_stats(...):
#     ...


# TODO: Write a fixture that returns sample rows
# C# equivalent: [SetUp] / IClassFixture
#
# @pytest.fixture
# def sample_rows() -> list[list[str]]:
#     ...


# TODO: Write a test for parse_float_column using the fixture


# TODO: Write an integration test that reads the real sales.csv file
# and asserts known totals (e.g., sum of prices, count of rows)
