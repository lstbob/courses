# Python for C# Engineers — Learn-by-Doing

A progressive, project-based Python curriculum for experienced C# developers. 8 modules covering Python's unique features from a C# perspective.

## Modules

| # | Module | Project | Key C# Contrast |
|---|--------|---------|-----------------|
| 1 | **The Great Migration** | Port C# CSV analyzer to Python | Dynamic typing, indentation, comprehensions vs LINQ |
| 2 | **Type Hints & Testing** | Add types + pytest to analyzer | Gradual typing, `Protocol` vs interfaces, pytest vs xUnit |
| 3 | **Python OOP** | E-commerce domain model | `@dataclass` vs records, `@property`, `ABC` |
| 4 | **Pythonic Patterns** | ETL pipeline with generators | `yield` vs `IEnumerable<T>`, decorators, context managers |
| 5 | **Dunders & Pattern Matching** | S-expression calculator | `__eq__` vs `Equals`, `match/case` vs C# switch |
| 6 | **Async & FastAPI** | Stock price lookup API | `asyncio.run` vs automatic loop, FastAPI vs ASP.NET |
| 7 | **Descriptors & Metaclasses** | Mini-ORM | No C# equivalent — Python's unique object model |
| 8 | **Final** | RAG Document Q&A | Async + FastAPI + generators + types all combined |

## Quick Start

```bash
cd 01-migration/project
python analyzer.py sales.csv
```
