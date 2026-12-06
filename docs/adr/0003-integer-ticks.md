# ADR 0003: Prices as integer ticks

- Status: accepted
- Date: 2026-12-06

## Context

A price such as 101.15 cannot be stored exactly in a `double`: 0.15 = 3/20 has a 5 in its denominator,
and base 2 can only write fractions whose denominator is a power of 2. Prices reach the book by two paths,
typed (parsed from "101.15") and computed (for example best bid + one tick, `101.10 + 0.05`). The two
paths can round to different doubles: `101.10 + 0.05` is stored as 101.149999999999991…, while the
literal 101.15 is stored as 101.150000000000005….

## Decision

Inside the book, a price is a `std::int64_t` count of ticks. With a tick size of 0.01, 101.15 is `10115`.
The tick size belongs to each instrument and is applied only at the edges: when text comes in and when a
price is printed. Parsing goes from text to ticks without passing through a `double`.

In the author's words: *integers avoid rounding, so equal prices are always the same number and land on
the same level.*

## Consequences

- With doubles, one price can split into two levels whose orders never trade even though they should,
  and the book can show best bid = best ask while both rest. With integers this cannot happen, and every
  comparison (`==`, `<`, `>=`) is exact.
- The tick size has to be stored per instrument and converted in exactly one place. A wrong tick size is
  a 10× error (10.115 instead of 101.15), so the conversion has its own tests.
