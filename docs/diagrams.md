# Diagrams

Every diagram is a light/dark SVG pair in `docs/diagrams/` (HTML source, exported with diagram-design `export_svg.py --system-fonts`). Architecture and BOM: [PLAN.md](../PLAN.md). Air protocol: [protocol.md](protocol.md).

## System overview

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="diagrams/system-overview-dark.svg">
  <img alt="One anchor beacon broadcasts its position over one-way 915 MHz LoRa to N receive-only pointer tokens; all devices take their own fix from GPS satellites." src="diagrams/system-overview.svg">
</picture>

## Position to arrow pipeline

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="diagrams/position-pipeline-dark.svg">
  <img alt="Sequence: anchor TX frame to token radio to MCU, which computes heading, bearing and distance, then drives the LED ring (arrow pixel beyond 30 m, all-pixel pulse inside)." src="diagrams/position-pipeline.svg">
</picture>

## Frame timing

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="diagrams/frame-timing-dark.svg">
  <img alt="Timing within one second: anchor packs and transmits at the PPS edge while the token opens a ~100 ms receive window, decodes, then sleeps. Schematic, not to scale." src="diagrams/frame-timing.svg">
</picture>

## Token assembly

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="diagrams/token-assembly-dark.svg">
  <img alt="Token hardware: Wio Tracker L1 Lite (nRF52840, SX1262, L76K GNSS) wired to IMU, button, LiPo and 8-pixel LED ring inside a printed case, USB-C outside." src="diagrams/token-assembly.svg">
</picture>

## Build phases

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="diagrams/build-phases-dark.svg">
  <img alt="Five build phases with three pass gates and an SF9/250 fallback after gate 1." src="diagrams/build-phases.svg">
</picture>
