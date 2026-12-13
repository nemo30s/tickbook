# Changelog

All notable changes are recorded here. The format follows
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and versions follow
[Semantic Versioning](https://semver.org/).

## [Unreleased]

### Added

- Build with CMake presets, Catch2 tests, AddressSanitizer and UndefinedBehaviorSanitizer in debug, CI
  with GCC and Clang on Ubuntu ([#9](https://github.com/nemo30s/tickbook/pull/9)).
- Blueprint, decision records 0001–0007, architecture overview, devlog and this changelog.

### Changed

- Release order: durable (v2.0) comes before fast, which becomes v2.1
  ([ADR 0008](docs/adr/0008-durability-before-speed.md)).
