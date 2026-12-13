# tickbook – project blueprint

Dec 6, 2026 · @nemo30s

tickbook is an open-source limit order book and matching engine in C++20. It takes orders, keeps them in
price-time priority and matches them. Release by release it grows into a small exchange: durable, networked
and tested under simulated faults ([ADR 0006](adr/0006-from-order-book-to-exchange.md)). Every design choice is written down with what it costs, and every
performance claim is measured. This blueprint fixes the scope and the rules before the code. Every later
issue, PR and ADR should be checkable against it.

## Goals

- **Correct first.** A matching engine that trades at the wrong price or in the wrong order is worse than
  a slow one. Correctness is proven by tests, including a differential test against a naive reference book.
- **Every decision explained.** Each data structure choice is in the decisions table below: what was
  chosen, why, and what the alternative costs. Every line of the core can be explained by its author.
- **Measured, never claimed.** Latency is reported as p50, p99 and p99.9 with the machine, compiler,
  flags and date. No number appears anywhere until it has been measured.
- **Deterministic core.** The same commands in the same order always produce the same trades. Recovery
  (v2.0) and simulation testing (v4.0) depend on it.
- **Small and readable.** One instrument per book, one matching thread, no frameworks. Threads, disk and
  network live around the engine, never inside it. Someone should be able to read the core in an evening.

## Non-goals

These are out of scope. Say no to them in issues and PRs unless this blueprint changes first.

- FIX, and connecting to a real exchange. From v3.0 tickbook speaks its own small binary protocol.
- Replicated or distributed storage. The journal (v2.0) lives on one machine.
- Multiple threads inside matching. Real matching engines are usually single-threaded per instrument;
  tickbook is too. From v3.0, other threads hand work to the matching thread through queues.
- Floating-point prices anywhere inside the book (see decision 1).
- Tick sizes that depend on the price (exchange tick-size regimes). One fixed tick size per instrument.
- Auctions (opening, closing), iceberg and hidden orders, stop orders, self-trade prevention.
- A graphical UI. Output is text: trades, book snapshots, benchmark tables and the terminal ladder.
- Windows. Supported platforms are Linux (CI) and macOS (development).

## Vocabulary

| Term | Meaning |
|---|---|
| Order | One trader's instruction: id, side, price, quantity |
| Bid / ask | An order to buy / to sell. "Ask" is also called offer |
| Level | All resting orders at one exact price, queued in arrival order |
| Book | Two sides, bids and asks, each a sorted set of levels |
| Best bid / best ask | The highest buy price / the lowest sell price |
| Spread | Best ask minus best bid |
| Resting order | An order sitting in the book because nothing matched it yet |
| Tick | The smallest price step of an instrument, for example 0.01 |
| Cross | An incoming order crosses when bid ≥ ask; that is when a trade happens |
| Price-time priority | Better price fills first; at the same price, earlier order fills first |

## Phases

Each phase ends with a working, tested state on `main`. Dates are aims, not promises; the gate is the
"done when" line, not the date.

**Releases.** v1.0 = phases 1–3 plus the terminal ladder · v2.0 = phase 5 · v2.1 = phase 4 · v3.0 = phase 6 ·
v4.0 = phase 7 ([ADR 0006](adr/0006-from-order-book-to-exchange.md); the order is from
[ADR 0008](adr/0008-durability-before-speed.md)). Each release starts only when the one before it is done.

**Target: v1.0 on Sun 10 Jan 2027, v2.0 on Sun 24 Jan 2027.** v1.0 is phases 1 to 3
(the MVP: proven correct and measured) plus one extra: the terminal ladder (phase 2). v2.0 is phase 5,
the durable engine. The work runs in one-week sprints, each a GitHub milestone that ends on
Sunday.

**Fallback.** If a sprint ends with an issue still open, the extra is dropped first: the ladder.
Phases 1 to 3 are never dropped. A demo with a proven-correct book and one honest
benchmark table beats a longer feature list with no numbers.

### Phase 0: skeleton (aim: 7 Dec 2026)

CMake with presets, one passing test, ASan and UBSan in the debug preset, zero warnings with the full flag
set, CI on Ubuntu with GCC and Clang, licence, contributor docs, issue and PR templates.

**Done when:** a fresh clone builds and tests with two commands, and CI is green.

### Phase 1: the core book (aim: 27 Dec 2026)

Limit orders only, one instrument.

- Types: `Price` (integer ticks), `Quantity`, `OrderId`, `Side`, `Order`, `Trade`.
- Add a limit order. If it does not cross, it rests at the back of its level, creating the level if needed.
- Best bid and best ask.
- Cancel by order id in O(1).
- Matching: an incoming order that crosses fills against the best levels in price-time priority, emits one
  trade per fill at the resting order's price, deletes levels that empty, and rests any remainder.
- Converting a decimal price string to ticks and back, without passing through a `double`.

**Done when:** every behaviour above has unit tests, an invariant check runs after every operation in the
tests, and the decisions table has rows 1 to 3 in the author's words.

### Phase 2: correct at scale (aim: 3 Jan 2027)

- Market orders and immediate-or-cancel (IOC) orders.
- Reduce an order's quantity (keeps its place in the queue).
- A naive reference book: a plain list of orders, O(n) everything, obviously correct. A seeded random
  command stream runs through both books; their trades and snapshots must be identical.
- A replay tool: read a text file of commands, print trades and the final book.
- Extra: a terminal ladder view in the replay tool, so the book can be watched as it trades.

**Done when:** the differential test passes on 1,000,000 seeded random commands under ASan and UBSan.

### Phase 3: measured (aim: 10 Jan 2027)

- A seeded workload generator whose prices cluster near the spread, like real markets.
- A latency harness: per-operation latency for add, cancel and match, reported as p50, p99 and p99.9.
- Microbenchmarks with Google Benchmark.
- A profile (perf on Linux, Instruments on macOS) with one change made because of what it showed, before
  and after numbers in `docs/benchmarks.md`.

**Done when:** `docs/benchmarks.md` has real, reproducible numbers and the command that produced them.
Together with the ladder, this is v1.0 (10 Jan 2027).

### Phase 4: fast (v2.1, after v2.0)

Each alternative implements the same level operations, passes the same tests (Catch2
`TEMPLATE_TEST_CASE`) and runs in the same benchmark.

- Price levels in a sorted `std::vector` stored best-last.
- Price levels in an array indexed by price within a fixed band.
- An intrusive linked list and a memory pool instead of `std::list` and `new` per order.
- No heap allocation on the matching path after warm-up, enforced by a test that counts allocations.

**Done when:** every alternative passes the unit tests and the differential test, and
`docs/benchmarks.md` shows each step against the one before it, on the same machine and workload.

### Phase 5: durable (v2.0, aim: 24 Jan 2027)

- **Deterministic engine.** No clock, random number or uninitialised memory inside matching. Time arrives
  with each command, stamped when the command is accepted. The same journal always gives the same trades.
- **Journal.** Every accepted command is appended before it is applied. The format is versioned and every
  record carries a checksum.
- **Snapshots.** The whole book written out at a sequence number, so recovery does not replay from the
  beginning of time.
- **Recovery.** Load the latest snapshot, replay the journal after it, and detect a torn last record.
- **The cost of durability, measured:** latency with no journal, a buffered journal, and a journal flushed
  (`fsync`) per command and per batch. The policy is chosen in an ADR, with those numbers.

**Done when:** a crash test kills the engine with `SIGKILL` at random points over many seeded runs,
restarts it, and the recovered book and trades equal those of an uninterrupted run.

### Phase 6: exchange (v3.0)

- **Threads.** A gateway thread, the matching thread and a market data thread, joined by lock-free
  single-producer single-consumer ring buffers. Matching stays on one thread.
- **Order entry over TCP** with a small, versioned binary protocol and sequence numbers. The parser is
  fuzzed.
- **Market data over UDP multicast:** incremental updates with sequence numbers plus periodic snapshots.
  A client detects a gap and recovers from the next snapshot.
- **Two clients:** a market maker that quotes around a fair value within inventory limits and reports its
  profit and loss, and a load generator.
- **Checks:** ThreadSanitizer in CI, the ring buffer benchmarked against a mutex-protected queue, and
  end-to-end latency (client send to acknowledgement) as p50, p99 and p99.9.
- Linux is the target for this phase. How development on macOS works is decided in the phase's first ADR.

**Done when:** the clients trade with the engine over the network under load, every test passes under
ThreadSanitizer, and an end-to-end latency table is in `docs/benchmarks.md`.

### Phase 7: real data and simulation (v4.0)

- **Real data.** Replay a full day of a public Nasdaq TotalView-ITCH 5.0 file and report messages per
  second.
- **Deterministic simulation testing.** The whole system runs inside a seeded simulator that controls time,
  the network and the disk, and injects packet loss, reordering, delays and crashes. Any failure replays
  exactly from its seed. Prior art: [FoundationDB](https://apple.github.io/foundationdb/testing.html) and
  [TigerBeetle](https://github.com/tigerbeetle/tigerbeetle).

**Done when:** the ITCH replay keeps every invariant through a full day (any violation explained), and CI
runs a fixed number of simulator seeds on every change without a failure.

## Core data structures (phase 1)

```
Book
├── bids: std::map<Price, Level, std::greater<Price>>   best bid = begin()
├── asks: std::map<Price, Level>                        best ask = begin()
└── index: std::unordered_map<OrderId, Location>        id → where the order lives

Level
└── orders: std::list<Order>                            front fills first, new orders at the back

Location
├── iterator to the order's node in its level's list
└── iterator to its level in bids or asks
```

The book uses levels only through five operations, so the container behind them can be swapped in
phase 4:

| | Operation | Used when |
|---|---|---|
| A | Best price on a side | every incoming order, first |
| B | Find the level for a price | resting an order |
| C | Create a level in sorted position | the price has no level yet |
| D | Walk levels from best to worse | matching eats through levels |
| E | Delete an empty level | after matching or cancel |

Cost of the phase 1 choice, from cppreference's Complexity sections (n = levels on a side, k = orders):

| Operation | Container call | Cost |
|---|---|---|
| A best | `std::map::begin` | O(1) |
| B find, C create | `std::map::find`, `std::map::try_emplace` | O(log n) |
| D walk | map iterator increment | O(1) amortized |
| E delete level | `std::map::erase(iterator)` | O(1) amortized |
| Rest an order | `std::list::push_back` | O(1) |
| Find an order by id | `std::unordered_map::find` | O(1) average, O(k) worst |
| Cancel | `std::list::erase(iterator)` | O(1) |

**Invariants**, checked after every operation in tests:

1. The book is never crossed after an operation: best bid < best ask (when both exist).
2. No level is empty.
3. Every resting order is in exactly one level, at its own price and side, and in the index; the index
   holds nothing else.
4. Within a level, orders are in arrival order.

## Design decisions

The three core rows were answered by the author. Each significant decision also gets an ADR in `docs/adr/`.

| Decision | Why | Alternative and its cost |
|---|---|---|
| Prices as integer ticks (`std::int64_t`) | Integers avoid rounding, so equal prices are always the same number and land on the same level. | **Doubles:** split one price into two levels, so orders won't trade even though they should (a typed 101.15 and a computed 101.10 + 0.05 differ). **Integers:** the tick size has to be stored per instrument and applied at the edges; a wrong tick size shows 10.115 instead of 101.15, off by 10×. |
| Price levels in `std::map`, bids sorted big-first with `std::greater` | The safe choice: nothing costs more than O(log n). Best price is `begin()`, O(1), because the map remembers its leftmost node. Find and create are O(log n) like the guessing game, and creating a level moves no other node. Big-first bids make both sides read the same way. | **Sorted `std::vector`:** create and delete shift every cell after it, O(n); stored best-last, the common case near the spread is cheap. Benchmarked side by side in phase 4. **`std::unordered_map`:** no order, so finding the best is O(n) on every order. **Heap:** best is O(1), but it cannot find or delete a level in the middle. |
| O(1) cancel: each level is a `std::list`, plus `std::unordered_map<OrderId, Location>` | The hash map finds the order by id in O(1) on average and hands back iterators to its node and its level. Removing it re-points two arrows; no other order moves. List and map iterators stay valid when other elements are added or removed. | **Queue as `std::vector`:** removing from the middle shifts every order after it, O(n), and invalidates stored positions. **Singly linked:** only forward, so fixing the previous order's arrow means walking from the front, O(n). **No id index:** searching every level for the id. |
| C++20 | Matches *A Tour of C++* (3rd edition) and is fully supported by every compiler used. Nothing in a limit order book needs C++23. | C++23 adds `std::expected`, `std::print` and `std::flat_map`, but library support on Apple clang and older Ubuntu toolchains is uneven. |
| Workflow: agents scaffold, the author writes the core | See [Workflow](#workflow). | See [Workflow](#workflow). |

## Workflow

**Who writes what.** Decided on 6 Dec 2026, after weighing three options. tickbook is the project trading
firms will ask about, and their coding rounds are without an LLM, so the core is written by hand.

- **Agents may write:** CMake, presets, CI, tool configs, licence, README, CONTRIBUTING, CODE_OF_CONDUCT,
  SECURITY.md, issue and PR templates, ADR and blueprint drafts, and the test and measurement tooling
  around the core: the workload generator, the latency harness, the replay tool and the benchmark
  report. The author reviews these and must be able to explain them.
- **The author writes by hand:** everything under `include/` and `src/`, the tests of the core, the
  naive reference book and the terminal ladder.
- **Issues are detailed:** each one lists acceptance criteria, the test cases to write and the
  cppreference pages to read, so a work session never stalls on "what next". A *Learn* section adds
  what to read, watch and solve first, and one question the author answers out loud at the weekly
  review.
- **Every PR of the author's is reviewed** with questions before merge. Stuck on C++ syntax (how to write it): the
  smallest hint after ~10 minutes. Stuck on design or logic (what to write): after ~25 minutes. A hint
  is a question or a direction, never code.
- **Rule:** never merge code the author cannot explain line by line.
- **Time budget:** about 25 hours a week in December, about 10 in January (exams).

The alternatives and their costs: *all by hand* is the slowest and puts hours into CMake and YAML that
interviews do not test. *Fully agentic* is the fastest and most polished, but reviewing C++ is not writing
it, and an engine the author cannot explain costs more than a smaller one.

**Daily loop.** One issue → one branch (`feat/<topic>`, `fix/<topic>`, ...) → one PR, usually under 400
changed lines, Conventional Commits. Each PR closes an issue, adds or updates tests, and is green in CI
before merge.

## Testing

- **Unit tests** with Catch2 v3, one file per behaviour. Tests describe behaviour ("a cancelled order no
  longer fills"), not implementation.
- **Invariant check** after every operation in tests (see the invariants above).
- **Differential test** (phase 2): the real book and the naive reference book receive the same seeded
  random command stream; trades and snapshots must be identical. A failure prints the seed and the
  shortest failing command prefix.
- **Sanitizers:** the debug preset builds with AddressSanitizer and UndefinedBehaviorSanitizer; CI runs all
  tests under them.
- **Two compilers:** CI builds and tests with GCC and Clang on Ubuntu.
- **Warnings are errors:** `-Wall -Wextra -Wpedantic -pedantic-errors -Wconversion -Wshadow -Werror`.
- **Static checks:** clang-format and clang-tidy, both clean in CI.
- **Pinned tools:** exact versions are in [ADR 0002](adr/0002-tech-stack.md).

## Benchmarking

- **What is measured:** latency of add (resting), add (crossing), cancel, and throughput on a mixed
  workload. Reported as p50, p99 and p99.9 per operation, plus operations per second.
- **How:** a release build (`-O2 -DNDEBUG`) and a seeded workload, so every run sees the same commands.
  Warm-up runs are discarded. Each run records the machine, OS, compiler and version, flags, commit and
  date. The timer's own overhead is measured and reported next to the results.
- **Where:** `docs/benchmarks.md`, one table per phase, plus the command to reproduce each row.
- **Rule:** a number is never written down before it is measured, and never compared across different
  machines without saying so.

## Repository layout

```
include/tickbook/   public headers (types, book)
src/                implementation
tests/              Catch2 tests
bench/              benchmarks and latency harness (phase 3)
tools/              replay tool, workload generator (phase 2–3)
docs/               blueprint, ADRs, benchmarks
.github/            CI, issue and PR templates
```

## Questions an interviewer will ask

- Why integer ticks and not doubles?
- Why this data structure for the price levels, and what did you measure against it?
- How is cancel O(1)?
- What happens when an incoming order is bigger than the whole best level?
- At what price does a crossing order trade, and why?
- What did the profile show, and what did you change?
- How do you know the engine is correct?
- The process dies halfway through an order. What is lost, and how do you know? (v2.0)
- Why is matching single-threaded on a machine with many cores? (v3.0)
- Why does the ring buffer need acquire and release, and what breaks with relaxed? (v3.0)
- How does a market data client notice a lost packet, and what does it do? (v3.0)
- A bug appears once in a million runs. How do you reproduce it? (v4.0)
