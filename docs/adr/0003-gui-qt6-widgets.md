# 3. GUI framework: Qt 6 Widgets

- Status: accepted
- Date: 2026-12-04

## Context

The desktop app must look polished on Windows and Linux, support high-DPI, tray icons,
tables, settings dialogs and accessibility, and stay approachable for contributors.
Alternatives considered: Qt Quick/QML, Dear ImGui with ImPlot, wxWidgets, Slint, GTK and
web-based stacks.

## Decision

Use **Qt 6 Widgets**, limited to LGPL-licensed modules (`Core`, `Gui`, `Widgets`, `Svg`),
dynamically linked. Charts are implemented in-house with `QPainter`; Qt Charts and Qt Graphs
are not used because they are available only under GPL or commercial terms.

## Consequences

- The GUI lives in `apps/gui` and depends on `libohl`; `libohl` never depends on Qt.
- Larger runtime than ImGui (tens of MB) and heavier CI setup (Qt installed with
  `aqtinstall`).
- The exact Qt minor version is chosen when M4 starts.
