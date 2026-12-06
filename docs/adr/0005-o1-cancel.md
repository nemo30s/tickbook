# ADR 0005: O(1) cancel

- Status: accepted
- Date: 2026-12-06

## Context

A cancel names only an order id. To remove the order, the book must find it (and its level), take it out
of the middle of its level's queue without disturbing the arrival order of the others, and delete the
level if it is now empty.

## Decision

- Each level's queue is a `std::list<Order>` (doubly linked): new orders at the back, fills from the front.
- `std::unordered_map<OrderId, Location>` maps each resting order's id to where it lives: an iterator to
  its node in the list and an iterator to its level.

Cancel = one hash lookup, `std::list::erase` on the stored iterator, and `std::map::erase` on the level if
it emptied. In the author's words: *removing it re-points two arrows, so no other order moves.*

## Consequences

- Cancel is O(1) on average: `unordered_map::find` is average constant (linear in the worst case), and
  `list::erase` with an iterator is constant.
- This relies on iterator stability: list and map iterators stay valid when other elements are added
  or removed. A `std::vector` queue would shift on every removal (O(n)) and invalidate stored positions.
- A singly linked list would need a walk from the front to fix the previous order's link, O(n).
- Storing a copy of the order in the hash map instead of an iterator would not help: a copy does not say
  where the real node is.
- Every order is a separate allocation. An intrusive list and a pool allocator are phase 4 alternatives.
