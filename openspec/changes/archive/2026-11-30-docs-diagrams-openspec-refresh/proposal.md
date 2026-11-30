## Why

The five diagram pairs exist but have no index, README does not show or link them, and the doc-diagram convention is only prose in CLAUDE.md. Capture it as a spec so it is checkable.

## What Changes

- Add `docs/diagrams.md` indexing every diagram; embed the system overview in README and link the index.
- CLAUDE.md: point at docs/diagrams.md, fix the stale "Mermaid" and OpenSpec notes.
- Add a `doc-diagrams` capability spec for the diagram convention.
- No firmware, frame-layout or radio-parameter change; docs/protocol.md unchanged.

Design principles: none traded off.
