# 5. Qt-free core and CLI first

- Status: accepted
- Date: 2026-12-04

## Context

Continuous integration runs on virtual machines without real sensors, and the core logic must
be testable there. The core should also be reusable by other projects without pulling in a
GUI toolkit.

## Decision

- `libohl` is plain C++20 and the standard library, with no GUI dependency.
- Parsing is implemented as pure functions over text or bytes and tested with recorded
  fixtures.
- The `ohl` CLI is built before the desktop app and is the primary way to exercise the core
  in CI.

## Consequences

- The desktop app arrives in milestone M4, after the core, providers and recording exist.
- Every provider needs fixtures from real machines; contributors can help by submitting dumps.
