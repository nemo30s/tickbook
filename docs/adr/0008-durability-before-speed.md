# ADR 0008: Durability before speed

- Status: accepted
- Date: 2026-12-13
- Supersedes: the release order in [ADR 0006](0006-from-order-book-to-exchange.md) (v1.0, then v1.5 fast,
  then v2.0 durable). Everything else in ADR 0006 stands.

## Context

ADR 0006 ordered the first releases as v1.0 (core), v1.5 (fast, phase 4) and v2.0 (durable, phase 5), each
starting only when the one before it is done.

On 13 Dec 2026 the author set a new target: v2.0 by the end of January 2027. In the author's words:
*we aim for v2.0 before end of January.*

The facts that decide the order:

- Phase 5 does not depend on phase 4. The journal, snapshots and recovery work on any level container,
  because the book uses its levels only through the five operations in the blueprint's *Core data
  structures*. Phase 4 does not depend on phase 5 either.
- From 14 Dec 2026 to 24 Jan 2027 there are six one-week sprints. v1.0 has 18 open issues. Phase 4 and
  phase 5 do not both fit after it, so one of them comes later.
- The sorted `std::vector` levels were a v1.0 extra, but they are phase 4 work.

## Options considered

- **Keep the order: v1.0, v1.5 fast, v2.0 durable.** The speed work comes first, and v2.0 lands in
  February at the earliest. The cost of durability would be measured on the fast engine.
- **Durability first as v2.0, speed after it as v2.1.** The engine survives a crash weeks sooner.
  Every phase 4 alternative then has to pass the crash test as well as the differential test, so each
  swap of a data structure is checked against recovery too. Cost: the durability numbers are first
  measured on the v1.0 levels and have to be measured again after the speed work. The speed release
  is renumbered.
- **Durability first, but keep the name v1.5 for speed.** The same plan, but a `v1.5.0` tag after
  `v2.0.0` breaks the version order that the changelog promises (Semantic Versioning, ADR 0007).

## Decision

Durability first. The release order is:

| Release | Phase | Aim |
|---|---|---|
| v1.0 core | 1–3, plus the terminal ladder | Sun 10 Jan 2027 |
| v2.0 durable | 5 | Sun 24 Jan 2027 |
| v2.1 fast | 4, including the sorted `std::vector` levels | after v2.0 |
| v3.0 exchange | 6 | after v2.1 |
| v4.0 real data and simulation | 7 | after v3.0 |

The speed release is v2.1, not v1.5: it changes how the book works inside but not what it does, which is
a minor version under Semantic Versioning. A crash-safe engine is a bigger step than a faster one, and
it is the one the author wants finished first.

## Consequences

- v1.0 has one extra, the terminal ladder. If a sprint ends with an issue still open, the ladder is
  dropped first. Phases 1 to 3 are never dropped.
- The aims in ADR 0001 (v1.0 by 25 Jan 2027) are replaced by the dates above. ADR 0001's rule does
  not change.
- `docs/benchmarks.md` gets the cost of durability (no journal, buffered, `fsync` per command and per
  batch) twice: on the v1.0 levels in v2.0, and again after v2.1.
- From v2.1 on, every change to the book must pass the unit tests, the differential test and the
  crash test.
- The GitHub milestone "v1.5 · fast" is renamed "v2.1 · fast", and the sorted-vector issue moves into it.

## References

- [Semantic Versioning 2.0.0](https://semver.org/): what a major and a minor version promise.
- [ADR 0006](0006-from-order-book-to-exchange.md): the releases and what each one proves.
