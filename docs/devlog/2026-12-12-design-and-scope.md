# Design and scope

6–12 Dec 2026 · phase 0

## What was done

- Worked out the three core decisions on paper before writing any code: integer ticks, levels in
  `std::map`, O(1) cancel. Recorded as ADRs 0003–0005.
- The repository skeleton: CMake presets, Catch2, sanitizers, CI with GCC and Clang
  ([#9](https://github.com/nemo30s/tickbook/pull/9)).
- Planned v1.0 as seven one-week sprints, one GitHub milestone each, with a "Learn" section in every
  issue.
- Decided that v1.0 is a first release and that tickbook grows into a small exchange
  ([ADR 0006](../adr/0006-from-order-book-to-exchange.md)).

## How the decisions were reached

**Integer ticks.** It started with a two-line program: `0.1 + 0.2` prints `0.30000000000000004`.
Only fractions whose denominator is a power of 2 are exact in binary, so 101.25 is exact but 101.10 is
not. The question that settled it: if one trader types 101.15 and another's price is computed as
101.10 + 0.05, do their orders meet? They don't, because the two doubles differ in the last bits. My
conclusion at the time: *doubles split one price into two levels, so orders won't trade even though
technically they should.* The cost of integers is that the tick size must be known per instrument. Get
it wrong and a price shows as 10.115 instead of 101.15, off by 10×.

**Levels in `std::map`.** I listed what the book does with its price levels (find the best, find one,
create one, walk them, delete one) and costed each container per operation. A sorted vector shifts every
element on create and delete. An `unordered_map` has no order, so finding the best price means checking
every bucket, on every incoming order. The map was *the safe choice: nothing costs more than O(log n).*
Its best price is O(1) because the tree keeps its leftmost node. A sorted vector stored best-last may
still win in practice, because most activity is near the spread. That is measured in phase 4 instead of
guessed.

**O(1) cancel.** Cancel means *first find the order and its level, then remove it.* A hash map from
order id finds it. Removing it from a vector shifts everything after it. In a singly linked list *you
only have one way of going*, so fixing the previous node's pointer means walking from the front. A doubly
linked list plus an index of iterators removes it by re-pointing two arrows.

## What was hard

Big-O was new to me. I learned it on this project's own operations rather than in the abstract: counting
how many cells move when a level is inserted into a vector.

## Next

Sprint 1: the core types, `Order`, and converting price text to ticks without a `double`.
