# Roadmap

Milestones are scoped by content, not dates. Each milestone ends with green CI on Windows and
Linux and updated documentation.

## M0 — Foundation *(in progress)*

- [x] Repository layout, MPL-2.0 license, CMake presets, vcpkg manifest
- [x] Core data model: `SensorId`, `Unit`, `ReadingStatus`, `Reading`, with unit tests
- [x] `ohl --help` / `ohl --version`
- [x] clang-format, clang-tidy, ASan/UBSan presets
- [x] CI matrix: MSVC x64, GCC, Clang; format and lint jobs
- [x] Contributing guide, code of conduct, security policy, issue and PR templates, ADRs
- [ ] Public GitHub repository with branch protection and private vulnerability reporting

## M1 — Core runtime and Linux providers

- Provider interface, registry, sampling scheduler with per-provider interval and timeout
- Per-sensor ring buffers and snapshot publishing
- Linux providers: `/proc/stat`, `/proc/meminfo`, cpufreq, hwmon, powercap, `amdgpu`
- Fixture format and fixture-replay tests
- `ohl list`, `ohl watch` (table and `--json`)

## M2 — Windows providers and NVML

- PDH CPU load and effective clock, `GlobalMemoryStatusEx`, GPU engine counters
- Inventory: CPUID, SMBIOS
- NVML provider (Windows and Linux), loaded at runtime
- Windows fixtures

## M3 — Recording and reports

- SQLite session recorder, CSV/JSON export
- Statistics: min/avg/max, percentiles, throttling detection
- `ohl record`, `ohl report` (Markdown, JSON), golden-file tests

## M4 — Desktop app → v0.1.0

- Qt 6 Widgets app: dashboard, live graphs (custom `QPainter` chart), sessions, report viewer
- System tray
- Release workflow: tagged builds, Windows zip, Linux AppImage, changelog

## v0.2 – v0.3

- Windows CPU temperature and power through the optional PawnIO driver
- AMD ADLX provider, HTML reports, Prometheus/OpenMetrics endpoint
- Packaging (installer, `.deb`), "submit your hardware dump" flow

## Later

- Super I/O fan and voltage readings (read-only)
- Anomaly detection in reports
- Plugin API for third-party providers
- macOS evaluation

## Non-goals

Fan control, overclocking, any write to hardware, and shipping our own kernel driver.
