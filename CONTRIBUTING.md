# Contributing

Thanks for helping. Read [the blueprint](docs/blueprint.md) first: it fixes the scope, the data
structures and the engineering standards, and a change is reviewed against it.

## Setup

CMake 4, Ninja, and GCC or Clang with C++20. The exact versions CI uses are pinned in
`tools/requirements.txt` and [ADR 0002](docs/adr/0002-tech-stack.md).

```sh
python3 -m venv .venv && .venv/bin/pip install -r tools/requirements.txt   # pinned cmake, ninja, clang-format, clang-tidy
cmake --workflow --preset debug      # configure, build, test with ASan and UBSan
cmake --workflow --preset release    # the same, optimised and without sanitizers
git ls-files '*.cpp' '*.hpp' | xargs clang-format -i
git ls-files '*.cpp' | xargs clang-tidy -p build/debug
```

On macOS, clang-tidy from pip cannot find the system headers on its own. Add
`--extra-arg=-isysroot$(xcrun --show-sdk-path)` to the last command.

For clangd, run `cmake --preset debug` once; `.clangd` points it at `build/debug`.

## Workflow

- Every change starts from an issue. One concern per branch and pull request, usually under 400
  changed lines.
- Branches: `feat/<topic>`, `fix/<topic>`, `docs/<topic>`, `chore/<topic>`, `test/<topic>`.
- Commits follow [Conventional Commits](https://www.conventionalcommits.org/) as one short line:
  `feat(book): cancel by order id`, `test(book): partial fill leaves remainder`.
- A pull request says what, why and how it was tested, closes its issue, and adds or updates tests.
- Run the debug and release workflows, clang-format and clang-tidy locally before opening it. `main`
  is always green; merges are squashed.
- Significant decisions get an Architecture Decision Record in `docs/adr/`, numbered in order:
  context, decision, consequences, one page at most.

## Code standards

- C++20, warnings as errors: `-Wall -Wextra -Wpedantic -pedantic-errors -Wconversion -Wshadow -Werror`.
- Prices are integer ticks inside the book. No `double` touches a price.
- RAII, no owning raw pointers, `const` by default, `[[nodiscard]]` on functions whose result matters.
- Doc comments on public APIs. Comments say why, not what.

## Facts and numbers

Never invent a number. Every complexity claim links to cppreference or the standard, and every
benchmark number comes with the machine, OS, compiler and version, flags, commit and date that
produced it, plus the command to reproduce it.

## What gets rejected in review

Dead or commented-out code, abstractions with one user, "manager" and "helper" classes, comments that
repeat the code, `double` prices, unmeasured performance claims, and dependencies for something the
standard library already does.
