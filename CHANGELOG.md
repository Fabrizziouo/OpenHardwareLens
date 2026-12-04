# Changelog

All notable changes to this project are documented here. The format follows
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and the project adheres to
[Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added

- Project foundation: CMake presets, vcpkg manifest, MPL-2.0 license.
- Core data model: `SensorId`, `Unit` with display formatting, `ReadingStatus`, `Reading`.
- `ohl` CLI with `--help` and `--version`.
- Unit and CLI tests (Catch2), clang-format and clang-tidy configuration.
- GitHub Actions CI for MSVC x64, GCC and Clang.
- Documentation: architecture, building, roadmap, ADRs, contributing guide.
