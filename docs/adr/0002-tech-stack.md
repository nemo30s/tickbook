# ADR 0002: Tech stack

- Status: accepted
- Date: 2026-12-06

## Context

The blueprint needs a build, a test framework, two compilers in CI, sanitizers and static checks. The
versions below were checked against the official releases on 5 Dec 2026 for heapview's ADR 0001 and are
reused here so both projects share one toolchain.

## Decision

| Layer | Tool | Version | Note |
|---|---|---|---|
| Language | C++20 | `-std=c++20` | Matches *A Tour of C++* (3rd ed.); nothing in the book needs C++23 |
| Reference compiler | GCC | 16.2.0 | CI, `gcc:16.2.0` container |
| Second compiler | Clang | 22 | CI, `clang++-22` on the `ubuntu-26.04` runner; Apple clang 21 locally |
| Build | CMake, Ninja | 4.5.1, 1.13.2 | Presets: `debug` (ASan + UBSan), `release` |
| Tests | Catch2 | 3.16.1 | `FetchContent` with a SHA-256 hash |
| Format, lint | clang-format, clang-tidy | 23.1.5, 23.1.6 | Newest PyPI wheels, `tools/requirements.txt` |
| CI | GitHub Actions, `actions/checkout` | 7.0.1 | Pinned by commit SHA |
| Updates | Renovate | | Pins exact versions, one day minimum release age |

Google Benchmark is added in phase 3, at the latest stable version on that day, recorded in a new ADR.

## Consequences

- GCC and Clang disagree on some warnings; both must be clean, so code stays portable.
- Sanitizers make the debug build slower, which is why benchmarks use the `release` preset only.
- On macOS, pip's clang-tidy needs the SDK path (see CONTRIBUTING); CI runs it on Linux.
