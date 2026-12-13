# Architecture

How tickbook's parts fit together. This page describes the system as it is designed. Each section says
whether its code exists yet. The scope and phases are in the [blueprint](blueprint.md), and the reasons
behind each choice are in the [decision records](adr/README.md).

**Status (13 Dec 2026):** phase 1. The core types and `Order` exist; the book is being written.

## Releases at a glance

```mermaid
flowchart LR
    v10["v1.0 · core<br/>proven correct, measured"]
    v20["v2.0 · durable<br/>journal, snapshots, recovery"]
    v21["v2.1 · fast<br/>no allocation while matching"]
    v30["v3.0 · exchange<br/>threads, TCP, multicast"]
    v40["v4.0 · real data<br/>ITCH replay, simulation testing"]
    v10 --> v20 --> v21 --> v30 --> v40
```

Each release is complete on its own ([ADR 0006](adr/0006-from-order-book-to-exchange.md)). Durability comes
before speed ([ADR 0008](adr/0008-durability-before-speed.md)).

## v1.0: one book, one process

Status: being built (phases 1–3).

```mermaid
flowchart LR
    tests["Unit tests"] --> book
    replay["Replay tool<br/>text file of commands"] --> book
    gen["Workload generator<br/>seeded"] --> book
    book["Book"] --> trades["Trades"]
    book --> snap["Snapshot<br/>levels per side"]
    gen --> ref["Reference book<br/>O(n), obviously correct"]
    ref --> diff{"Differential test<br/>same trades, same snapshot?"}
    trades --> diff
    snap --> diff
```

Prices enter and leave as decimal text and are converted to integer ticks at the edge, never through
a `double` ([ADR 0003](adr/0003-integer-ticks.md)). Inside, everything is ticks.

### Inside the book

```mermaid
flowchart TB
    book["Book"]
    bids["bids: std::map, highest price first<br/>best bid = begin()"]
    asks["asks: std::map, lowest price first<br/>best ask = begin()"]
    index["index: std::unordered_map<br/>order id → location"]
    level["Level: one price<br/>std::list of orders, front fills first"]
    order["Order<br/>id · side · price · quantity"]
    book --> bids
    book --> asks
    book --> index
    bids --> level
    asks --> level
    level --> order
    index -. "iterator to the order's node" .-> order
    index -. "iterator to its level" .-> level
```

- Levels in a sorted map: the best price is O(1), and finding or creating a level is O(log n)
  ([ADR 0004](adr/0004-price-levels-in-std-map.md)).
- Orders in a doubly linked list plus an index of iterators: cancel is O(1), and no other order moves
  ([ADR 0005](adr/0005-o1-cancel.md)).
- The book uses its levels only through five operations (best, find, create, walk, delete), so the
  container behind them can be swapped and measured in phase 4.

### One crossing order

The blueprint's example: asks rest at 101.15 (30), 101.16 (100, then 20) and 101.17 (50, 300, 50).
A buy for 200 at 101.17 arrives.

```mermaid
sequenceDiagram
    participant C as Caller
    participant B as Book
    participant A as Asks
    C->>B: buy 200 @ 101.17
    B->>A: best ask?
    A-->>B: 101.15
    B->>A: fill 30 at 101.15 (level empties, deleted)
    B->>A: fill 100, then 20 at 101.16 (level empties, deleted)
    B->>A: fill 50 at 101.17 (front order, exactly filled)
    B-->>C: 4 trades, nothing left to rest
```

Each trade happens at the resting order's price. After every operation the invariants in the blueprint
hold: the book is not crossed, no level is empty, and the index matches the levels.

## Where it is going: v2.0 and v3.0

Status: planned. Each part gets its own ADR before its code.

```mermaid
flowchart LR
    mm["Market maker"] -- "TCP, binary protocol" --> gw
    lg["Load generator"] -- "TCP, binary protocol" --> gw
    gw["Gateway thread"] -- "SPSC ring buffer" --> me
    me["Matching thread<br/>the v1.0 book, single-threaded"] -- "append, then apply" --> j[("Journal<br/>and snapshots")]
    me -- "SPSC ring buffer" --> md["Market data thread"]
    md -- "UDP multicast, sequenced" --> mm
```

- **Matching stays on one thread.** The other threads only hand it work through lock-free
  single-producer single-consumer queues.
- **Every accepted command is journaled before it is applied.** After a crash, the engine loads the
  latest snapshot and replays the journal, reaching the same state.
- **Market data is sequenced.** A client that misses a packet notices the gap and recovers from the next
  snapshot.
