# ADR 0006: From an order book to a small exchange

- Status: accepted; release order superseded by [ADR 0008](0008-durability-before-speed.md)
- Date: 2026-12-12
- Changes: the blueprint's goals, non-goals and phases

## Context

The blueprint of 6 Dec 2026 scoped tickbook as one order book in one process: no networking, no
persistence, no threads. That scope was chosen to fit a first release in about eight weeks, and it
still defines v1.0: a book that is proven correct by a differential test and measured honestly.

On 12 Dec 2026 the author decided that v1.0 is a first release, not the finish line. In the author's
words: *I want something impressive in terms of skills and knowledge and principles.*

A book on its own shows data structures and measurement. It does not show what a production matching
system also has to do: survive a crash without losing an order, take orders from many clients at once,
publish market data that clients can trust, and stay fast while doing all of it.

## Decision

tickbook grows, release by release, into a small exchange built the way real ones are. Each release is
complete and useful on its own, and each one starts only when the one before it is done.

| Release | Phase | Adds | Proof |
|---|---|---|---|
| v1.0 | 1–3 (+ part of 4) | The book, matching, market and IOC orders, a replay tool, the terminal ladder, sorted-vector levels | Differential test on 1M commands; p50/p99/p99.9 |
| v1.5 | 4 | A memory pool, an intrusive list, price-indexed levels, no allocation while matching | Every step benchmarked against the one before |
| v2.0 | 5 | A deterministic engine, an append-only journal, snapshots, recovery | Crash test: `SIGKILL` at random points, recovered state equals an uninterrupted run |
| v3.0 | 6 | Gateway, matching and market data threads joined by lock-free queues, TCP order entry, UDP multicast market data with gap recovery, a market maker and a load generator | ThreadSanitizer clean; end-to-end latency table |
| v4.0 | 7 | A real Nasdaq ITCH 5.0 day, deterministic simulation testing of the whole system | Invariants hold over a real day; seeded fault-injection runs in CI |

What stays fixed, because the later releases depend on it:

- **Matching stays on one thread and stays deterministic.** The same commands in the same order always
  produce the same trades. Recovery (v2.0) replays the journal and expects the same result, and the
  simulator (v4.0) replays any failure from its seed. Threads, disks and sockets live around the engine,
  not inside it. This is the design of the LMAX exchange ([Fowler](https://martinfowler.com/articles/lmax.html)).
- **Integer ticks, price-time priority, one instrument per book**, as in ADRs 0003–0005.
- **The core is written by hand** (ADR 0001). The scope grows; the rule does not.

What stays out of scope: FIX and connecting to a real exchange (tickbook speaks its own small binary
protocol), replicated or distributed storage (the journal lives on one machine), a graphical UI (the
terminal ladder is the only visual), auctions, hidden and stop orders, and Windows.

## Consequences

- The blueprint's non-goals "networking", "persistence" and "threads" are narrowed as above. Matching
  is still single-threaded.
- Each release brings its own decisions, and each one gets an ADR before its code: the journal format
  and flush policy (v2.0), the threading model and the queue, the wire protocol, how macOS development
  works with Linux-only APIs such as `epoll` (v3.0), and the simulator's design (v4.0).
- This is months of work. The rule against creep is the table above: nothing outside it is built
  without changing the blueprint first.
- If the work stops after any release, what exists is still a finished, documented project.

## References

- Martin Fowler, [The LMAX Architecture](https://martinfowler.com/articles/lmax.html): a single-threaded
  business logic processor with input journaling and replay.
- [LMAX Disruptor](https://lmax-exchange.github.io/disruptor/): the ring buffer between threads.
- [FoundationDB: Simulation and Testing](https://apple.github.io/foundationdb/testing.html) and
  [TigerBeetle](https://github.com/tigerbeetle/tigerbeetle): deterministic simulation testing.
