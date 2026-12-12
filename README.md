# tickbook

A limit order book and matching engine in C++20. It takes orders, keeps them in price-time priority and
matches them. Every design choice is written down with what it costs, and every performance number is
measured.

**Status:** phase 1, the core book, in progress. v1.0 is a proven-correct, measured order book. After
that, tickbook grows release by release into a small exchange: durable, networked and tested under
simulated faults. See the [blueprint](docs/blueprint.md) for the scope, the phases and the non-goals.

## Design in three decisions

| Decision | Short version | Details |
|---|---|---|
| Prices as integer ticks | Equal prices are always the same number, so they land on the same level | [ADR 0003](docs/adr/0003-integer-ticks.md) |
| Price levels in `std::map` | Best price in O(1), everything else at most O(log n) | [ADR 0004](docs/adr/0004-price-levels-in-std-map.md) |
| O(1) cancel | A hash map from order id to the order's node in its level's linked list | [ADR 0005](docs/adr/0005-o1-cancel.md) |

## Build and test

Needs CMake 4, Ninja and a C++20 compiler (GCC or Clang).

```sh
cmake --workflow --preset debug     # build and test under AddressSanitizer and UndefinedBehaviorSanitizer
cmake --workflow --preset release   # optimised build, used for benchmarks
```

## Benchmarks

None yet. Numbers are added in phase 3, each with the machine, compiler, flags and date that produced it.

## Documentation

Start at [docs/](docs/README.md): the architecture, every design decision with the alternatives that
lost, a devlog per sprint, and the changelog.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md). Licensed under the [MIT licence](LICENSE).
