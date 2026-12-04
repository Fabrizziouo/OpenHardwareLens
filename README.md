# OpenHardwareLens

[![CI](https://github.com/Fabrizziouo/OpenHardwareLens/actions/workflows/ci.yml/badge.svg)](https://github.com/Fabrizziouo/OpenHardwareLens/actions/workflows/ci.yml)
[![License: MPL 2.0](https://img.shields.io/badge/License-MPL_2.0-brightgreen.svg)](LICENSE)

**Cross-platform, read-only hardware monitoring and diagnostics for Windows and Linux.**

OpenHardwareLens reads CPU, GPU, memory and power sensors, records sessions over time,
and turns them into diagnostic reports you can share. It is built around a reusable C++20
core library (`libohl`), with a command-line tool and a Qt 6 desktop app as front ends.

> **Status: pre-alpha (milestone M0, project foundation).** There are no sensor providers
> yet. The repository currently contains the build system, CI, the core data model and its
> tests. See [ROADMAP.md](ROADMAP.md) for what comes next.

## Goals

- **One native core on Windows and Linux**, usable as a library by other projects.
- **Read-only by design.** No fan control, no overclocking, no writes to hardware.
- **Honest data.** A sensor that cannot be read is reported as unavailable, never as `0`.
- **Recording and analysis.** Record a session, compare runs, see min/avg/max and percentiles.
- **Shareable diagnostic reports** in Markdown, HTML and JSON.
- **Headless use.** CLI with JSON/CSV output and, later, a Prometheus/OpenMetrics endpoint.

## Planned platform coverage (MVP)

| Data | Linux | Windows |
|---|---|---|
| CPU load and clocks | `/proc/stat`, cpufreq | PDH counters |
| CPU temperature | hwmon (`coretemp`, `k10temp`) | via the optional [PawnIO](https://github.com/namazso/PawnIO) driver, planned for v0.3 |
| Memory | `/proc/meminfo` | `GlobalMemoryStatusEx` |
| GPU (NVIDIA) | NVML | NVML |
| GPU (AMD) | `amdgpu` sysfs | GPU engine counters; ADLX later |
| Storage temperature | hwmon (`nvme`) | later |

Windows has no reliable user-mode API for CPU temperature; see
[docs/adr/0004-read-only-scope-and-windows-low-level-access.md](docs/adr/0004-read-only-scope-and-windows-low-level-access.md).

## Building

Quick start on Windows (Visual Studio 2022 or Build Tools with the C++ workload):

```powershell
.\scripts\build.ps1
```

On Linux (CMake 3.25+, Ninja, and vcpkg with `VCPKG_ROOT` set; CI uses GCC 13 and Clang 18):

```sh
cmake --preset linux-gcc-debug
cmake --build --preset linux-gcc-debug
ctest --preset linux-gcc-debug
```

Full instructions: [docs/building.md](docs/building.md).

## Documentation

- [Architecture](docs/architecture.md)
- [Architecture decision records](docs/adr/)
- [Roadmap](ROADMAP.md)
- [Contributing](CONTRIBUTING.md)
- [Security policy](SECURITY.md)

## License

OpenHardwareLens is licensed under the [Mozilla Public License 2.0](LICENSE).
