## Why

Narration comments let agents justify wrong code. Remove them and enable the fleet `comment-check` so new ones cannot land.

## What Changes

- Delete narration, banner and commented-out-code comments from workflows and firmware sources; keep license headers, public API docs and linked external constraints.
- Add `.github/workflows/comment-check.yml`; bump the `pr-template` pin to the fleet SHA that carries the new checks.
- No behaviour change. On-air frame layout and radio parameters are untouched, so docs/protocol.md is unchanged.

Design principles: none traded off.
