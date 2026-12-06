# ADR 0004: Price levels in std::map

- Status: accepted
- Date: 2026-12-06

## Context

The book uses its levels through five operations: A best price (every order), B find a level, C create a
level in sorted position, D walk from best to worse while matching, E delete an empty level. Costs from
cppreference's Complexity sections, n = levels on one side:

| | A best | B find | C create | D walk | E delete |
|---|---|---|---|---|---|
| sorted `std::vector` | O(1) | O(log n) | O(n) | O(1) per step | O(n) |
| `std::map` | O(1) | O(log n) | O(log n) | O(1) amortized | O(1) amortized |
| `std::unordered_map` | O(n) | O(1) average | O(1) average | needs a sort | O(1) average |
| `std::priority_queue` | O(1) | no | O(log n) | no | top only |

## Decision

`std::map<Price, Level>` for asks and `std::map<Price, Level, std::greater<Price>>` for bids, so on both
sides the best price is `begin()` and the next-worse level is `++`.

In the author's words: *the safe choice; nothing costs more than O(log n). Best price is O(1) because
the map remembers its leftmost node, and creating a level moves no other node.*

The rest of the book uses levels only through operations A to E.

## Consequences

- Every level is a separate allocation, and walking the tree jumps around memory. A sorted vector stored
  best-last keeps levels contiguous and makes the common case (activity near the spread) cheap, at O(n)
  worst case. An array indexed by price gives O(1) everywhere inside a fixed price band. Both are
  benchmarked against this choice in phase 4, behind the same five operations and the same tests.
- `unordered_map` is ruled out because finding the best price is O(n) and it runs on every order; a
  heap is ruled out because it cannot find or delete a level in the middle.
