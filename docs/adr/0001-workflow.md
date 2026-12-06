# ADR 0001: Who writes what

- Status: accepted
- Date: 2026-12-06

## Context

tickbook is the project trading firms will ask about in interviews, and their coding rounds are without
an LLM. The author is starting C++ from close to zero and has until 29 Jan 2027 for a demo. Three options
were weighed:

- **All by hand.** Deepest understanding, slowest; hours go into CMake and YAML that interviews do not test.
- **Fully agentic.** Fastest and most polished, but reviewing C++ is not writing it, and an engine its
  author cannot explain costs more than a smaller one.
- **Middle path.** Agents do the scaffolding; the author writes the core by hand.

## Decision

The middle path, extended the same day to speed things up without cutting scope:

- Agents write the build, CI, tool configs, community files, ADR and blueprint drafts, and the test and
  measurement tooling around the core (workload generator, latency harness, replay tool, benchmark
  report). The author reviews it and must be able to explain it.
- The author writes `include/`, `src/`, the tests of the core and the naive reference book.
- Issues list acceptance criteria, test cases and the pages to read.
- Hints: after ~10 minutes stuck on syntax, after ~25 minutes stuck on design or logic. A hint is a
  question or a direction, never code.
- No code is merged that the author cannot explain line by line.

## Consequences

- The core moves slower than agent-written code would, and every line of it is defensible.
- Tooling written by agents still needs review time; it is counted in the time budget.
- If the 29 Jan aim is at risk, scope moves (see the blueprint's fallback), not this rule.
