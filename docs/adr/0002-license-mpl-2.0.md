# 2. License: Mozilla Public License 2.0

- Status: accepted
- Date: 2026-12-04

## Context

The project wants improvements to stay open while letting other programs embed the core
library. Much of the hardware knowledge in the open-source ecosystem lives in
LibreHardwareMonitor, which is MPL-2.0. The planned Windows low-level access component, PawnIO,
is GPL-2.0 (driver) and LGPL-2.1 (modules) and is used as a separately installed component.

## Decision

The project is licensed under MPL-2.0. Every source file carries the MPL-2.0 notice and an
`SPDX-License-Identifier: MPL-2.0` line.

## Consequences

- Modified files stay open (file-level copyleft), but `libohl` can be embedded in programs
  under other licenses.
- Code ported from LibreHardwareMonitor keeps its MPL-2.0 status. Ported files must credit
  their origin in a header comment.
- Code from GPL-only projects cannot be copied into this repository.
- Contributions are accepted under MPL-2.0 (inbound = outbound). There is no CLA.
