# 4. Read-only scope and Windows low-level access

- Status: accepted
- Date: 2026-12-04

## Context

On Linux the kernel exposes most sensors to user space (hwmon, cpufreq, powercap). On Windows,
CPU temperature, CPU power and real per-core clocks require reading model-specific registers
or chipset registers, which needs a kernel-mode driver. Writing and signing our own driver
requires an EV certificate and Microsoft attestation, which is impractical for a volunteer
project. The classic WinRing0 driver is considered vulnerable. LibreHardwareMonitor has moved
to PawnIO, a signed driver that runs sandboxed modules.

Writing to hardware (fan control, overclocking) multiplies the risk of damage and support load.

## Decision

1. OpenHardwareLens is **read-only**: it never writes to hardware.
2. The project does **not** ship its own kernel driver.
3. Windows data that needs a driver is read through **PawnIO** as an optional,
   separately installed component (planned for v0.3). Without it, those sensors report
   `unavailable` or `permission_denied`.
4. All other Windows data comes from user-mode APIs: PDH, `GlobalMemoryStatusEx`, SMBIOS,
   CPUID, NVML, and later ADLX.

## Consequences

- The Windows build shows no CPU temperature until the PawnIO provider exists and PawnIO is
  installed. The UI and docs must say so plainly.
- Still to verify before implementing the PawnIO provider: whether opening it requires
  administrator rights, and the license of `PawnIOLib`.
