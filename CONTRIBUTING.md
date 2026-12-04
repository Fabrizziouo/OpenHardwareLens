# Contributing to OpenHardwareLens

Thanks for your interest! This project is young, so there is plenty to shape. This guide
explains how to get a change merged.

## Ways to help

- **Hardware reports.** Tell us when a sensor is missing or wrong, using the
  *Hardware support* issue template. Real-machine data is the hardest thing for us to get.
- **Fixtures.** Captured sensor dumps from your machine become regression tests.
- **Code.** Issues labeled `good first issue` and `help wanted` are a good start.
- **Docs.** Corrections and clarifications are always welcome.

For anything bigger than a small fix, open an issue first so we can agree on the approach.

## Ground rules

- **Read-only.** OpenHardwareLens never writes to hardware. Fan control and overclocking are
  out of scope ([ADR 0004](docs/adr/0004-read-only-scope-and-windows-low-level-access.md)).
- **Honest data.** A sensor that cannot be read is reported with a status, never as `0` or
  a guessed value. Do not add "typical" values for hardware you cannot read.
- **The core stays Qt-free** ([ADR 0005](docs/adr/0005-qt-free-core-and-cli-first.md)).
- **Respect licenses.** Code ported from MPL-2.0 projects (such as LibreHardwareMonitor) must
  credit its source in the file header. Code from GPL-only projects cannot be copied here.

## Development setup

See [docs/building.md](docs/building.md). In short:

```powershell
.\scripts\build.ps1                 # Windows
```

```sh
cmake --preset linux-gcc-debug && cmake --build --preset linux-gcc-debug && ctest --preset linux-gcc-debug
```

## Code style

- C++20, standard library first. No new dependency without discussion (and an ADR if it is
  significant).
- Formatting: `clang-format` **19.1.5** with the repository's `.clang-format`. CI checks it.
- Static analysis: `.clang-tidy`; CI runs it on `core/` and `apps/`.
- Names follow the existing code: `snake_case` for functions and variables, `PascalCase` for
  types, `trailing_underscore_` for private members.
- Parsing is written as pure functions with unit tests. I/O stays at the edges.
- Every new source file starts with the MPL-2.0 header:

  ```cpp
  // SPDX-License-Identifier: MPL-2.0
  // This Source Code Form is subject to the terms of the Mozilla Public
  // License, v. 2.0. If a copy of the MPL was not distributed with this
  // file, You can obtain one at https://mozilla.org/MPL/2.0/.
  ```

## Tests

- New logic needs tests (Catch2, in `tests/`).
- Platform parsing is tested against fixtures, so it runs on every CI platform.
- If you verified a change on real hardware, say which machine in the pull request.

## Commits and pull requests

- Use [Conventional Commits](https://www.conventionalcommits.org/) prefixes:
  `feat:`, `fix:`, `docs:`, `test:`, `refactor:`, `build:`, `ci:`, `chore:`.
- Keep pull requests focused: one topic per pull request.
- Add a line under *Unreleased* in [CHANGELOG.md](CHANGELOG.md) for user-visible changes.
- CI must be green before merge. Maintainers squash-merge.

## License of contributions

By contributing, you agree that your contributions are licensed under the
[Mozilla Public License 2.0](LICENSE), the same license as the project.

## Code of conduct

Everyone taking part is expected to follow the [Code of Conduct](CODE_OF_CONDUCT.md).
