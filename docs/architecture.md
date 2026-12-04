# Architecture

This document describes the intended architecture. Parts marked *(planned)* do not exist
yet; the [roadmap](../ROADMAP.md) says when they arrive.

## Layers

```
apps/cli  ─┐
apps/gui  ─┼──▶ core (libohl) ◀── providers/{linux,windows,common}
(planned)  ┘        │
                    └── model · provider registry · scheduler · store · report
```

- **core (`libohl`)** is plain C++20 with no GUI dependency. Everything that can be tested
  without hardware lives here.
- **providers** turn one platform data source (a sysfs tree, a PDH counter, NVML, a driver)
  into readings. *(planned, M1–M2)*
- **apps** are thin front ends: the `ohl` CLI and the Qt 6 Widgets desktop app *(planned, M4)*.

## Data model (implemented)

| Type | Header | Purpose |
|---|---|---|
| `SensorId` | `ohl/model/sensor_id.hpp` | Stable hierarchical id, e.g. `cpu/0/package/temperature`. Validated on parse; usable as a map key. |
| `Unit` | `ohl/model/unit.hpp` | Unit of a reading plus display formatting (`45.0 °C`, `1.5 GiB`). |
| `ReadingStatus` | `ohl/model/status.hpp` | `ok`, `unavailable`, `permission_denied`, `timeout`, `error`. |
| `Reading` | `ohl/model/reading.hpp` | One sample. Holds a value **only** when the status is `ok`. |

The central rule: **a missing or failed read is never reported as `0`.** `Reading` makes
that impossible to construct by accident.

### Sensor id grammar

`segment ("/" segment)*`, where each segment matches `[a-z0-9_.-]+` and is not `.` or `..`.
At most 255 characters and 8 segments. Examples:

```
cpu/0/package/temperature
cpu/0/core/3/clock
gpu/0/power
memory/used
storage/nvme0/temperature
```

## Providers *(planned)*

```cpp
class IProvider {
public:
    virtual ~IProvider() = default;
    virtual std::string_view name() const = 0;
    virtual std::vector<SensorInfo> enumerate() = 0;          // what this source offers
    virtual void poll(std::span<Reading> out) = 0;            // fill one snapshot
};
```

- Each provider runs on the sampling thread with its **own interval and timeout**, so a stalled
  source (NVML, a slow PDH query) cannot freeze the others or the UI.
- **Parsing is separate from I/O.** Every provider's parsing is a pure function over text or
  bytes, tested on recorded **fixtures** (captured sysfs trees and API dumps), so Linux
  parsers are tested on Windows CI and the other way around.
- **Vendor libraries are loaded at runtime** (`nvml.dll` / `libnvidia-ml.so.1`). The project
  never redistributes vendor binaries.

## Threading *(planned)*

The sampler thread publishes immutable snapshots; front ends read the latest snapshot on their
own refresh timer. Neither side ever waits on the other.

## Storage and reports *(planned)*

- Live data: one ring buffer per sensor.
- Recording: SQLite session files, with CSV/JSON export.
- Reports: inventory plus per-sensor statistics, rendered as Markdown, JSON and later HTML.

## Privileges

Front ends always run unprivileged. Data that needs privileges is reached through an
explicitly installed component (PawnIO on Windows; documented udev rules or a small helper on
Linux) and is reported as `permission_denied` when that component is missing.

See the [architecture decision records](adr/) for the reasoning behind these choices.
