# ADR 0007: Documentation is part of the work

- Status: accepted
- Date: 2026-12-12

## Context

tickbook is meant to be read as well as run. A reader should be able to see what it does, how it is built,
and why each decision was made *at the time it was made*, including the options that lost. Code and
commit messages cannot carry that: commits are short by rule (ADR 0001), and the reasoning behind a
decision is lost once only the result is left.

The author asked for documentation that is concrete and professional, like a real project's.

## Options considered

- **README and ADRs only.** Light, but there is no place for how the system fits together, and no record
  of how the thinking changed over time.
- **A documentation site generator** (MkDocs, Docusaurus). Polished, but a new toolchain before there is
  code to document.
- **Plain Markdown in the repository, with a fixed structure and diagrams as text.** It renders on
  GitHub, is reviewed in the same PR as the code, and needs no new tool.

## Decision

Plain Markdown in the repository, with one place for each kind of document:

| Document | Answers | Updated |
|---|---|---|
| `README.md` | What is this, does it work, how fast is it? | Every release |
| `docs/blueprint.md` | What is in and out of scope, and in which phase? | When scope changes |
| `docs/architecture.md` | How do the parts fit together today? | When the structure changes |
| `docs/adr/` | Why was this chosen over the alternatives, at that moment? | Before the code it decides |
| `docs/devlog/` | What was built, what was hard, what was learned, sprint by sprint? | Every sprint |
| `docs/benchmarks.md` | What was measured, on what, and how to reproduce it? | Every measurement |
| `CHANGELOG.md` | What changed in each release? | Every release |

Rules:

- **Diagrams are text.** [Mermaid](https://docs.github.com/en/get-started/writing-on-github/working-with-advanced-formatting/creating-diagrams)
  in the Markdown, so GitHub renders them and a review shows the diff. Only a diagram Mermaid cannot draw
  becomes an SVG, committed next to its source file.
- **ADRs follow [the template](template.md):** context, the options considered with their costs, the
  decision in the author's own words, the consequences. An accepted ADR is never rewritten. A later
  decision supersedes it with a new ADR, and both link to each other.
- **Numbers follow the blueprint:** measured, with the machine, compiler, flags, commit and date.
- **Every PR updates the documents it makes wrong.** The PR template has a checklist for this.
- **Public APIs have doc comments** (`///`). Whether to generate an API reference from them is decided
  at v1.0.
- **Releases** follow [Semantic Versioning](https://semver.org/), and the changelog follows
  [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## Consequences

- Documents are drafted from the PR discussion and reviewed by the author, as ADR 0001 allows. The
  reasoning in ADRs and the devlog is quoted in the author's words, so it stays the author's.
- Each sprint ends with a devlog entry. That is about 20 minutes, taken from the Sunday review.
- If plain Markdown stops being enough, a site generator can be added later without moving a file.
