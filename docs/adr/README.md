# Architecture decision records

One record per significant decision: the context, the options that were considered, what was chosen and
why, and what it costs. Records are never rewritten. A later decision supersedes an earlier one with a new
record. New records start from the [template](template.md). Why ADRs at all: Michael Nygard,
[Documenting Architecture Decisions](https://cognitect.com/blog/2011/11/15/documenting-architecture-decisions).

| ADR | Decision | Status | Date |
|---|---|---|---|
| [0001](0001-workflow.md) | Who writes what | accepted | 2026-12-06 |
| [0002](0002-tech-stack.md) | Tech stack | accepted | 2026-12-06 |
| [0003](0003-integer-ticks.md) | Prices as integer ticks | accepted | 2026-12-06 |
| [0004](0004-price-levels-in-std-map.md) | Price levels in `std::map` | accepted | 2026-12-06 |
| [0005](0005-o1-cancel.md) | O(1) cancel | accepted | 2026-12-06 |
| [0006](0006-from-order-book-to-exchange.md) | From an order book to a small exchange | accepted; order superseded by 0008 | 2026-12-12 |
| [0007](0007-documentation.md) | Documentation is part of the work | accepted | 2026-12-12 |
| [0008](0008-durability-before-speed.md) | Durability before speed | accepted | 2026-12-13 |
