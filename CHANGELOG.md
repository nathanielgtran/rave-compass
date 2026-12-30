# Changelog

- chore-16: bump claude-review pin to do-no-work e33878b (the CI review reports every finding, not only the first).
- chore-15: bump comment-check and pr-template checker pin to .github ea17fa0 (pr-template skips only dependabot, earlier checker fixes)
- chore-14: `actions/checkout`, `setup-python` and `cache` in `ci.yml` pinned to commit SHAs (3 refs). CI config only, no firmware change.
- docs-9: diagram index docs/diagrams.md, system overview embedded in README, `doc-diagrams` OpenSpec capability (change docs-diagrams-openspec-refresh archived), CLAUDE.md commands + diagram pointer. No firmware change.
- chore-13: `claude-review` caller pinned to do-no-work a1d08c8.
- chore-12: `uses:` in the shared-workflow callers name `nathan-iel-tran/{.github,do-no-work}` instead of `nathanielgtran/` (same SHA pins); GitHub does not redirect reusable-workflow refs after the org transfer. No runtime change.
- chore-11: remove narration comments from workflows and firmware (no behaviour change); add fleet comment-check; bump pr-template pin to 31d67ed
- chore-10: OpenSpec baseline: `openspec/config.yaml` plus 5 specs of current `firmware/lib/ravecore` behaviour (air-frame, frame-encryption, bearing-and-distance, compass-heading, token-display; 26 requirements), derived from the code and checked against it; OpenSpec section in CLAUDE.md. No firmware or behaviour change.
- chore-9: PR body template check: `.github/workflows/pr-template.yml` calls the fleet reusable workflow in `nathanielgtran/.github` (pinned SHA) and fails PRs whose body leaves What, Why, Proof or Risk + rollback missing or empty. Bot PRs are skipped.
- docs-8: editorial diagrams via diagram-design — PLAN.md Mermaid blocks (system overview, position→arrow sequence, token assembly, build phases) and the docs/protocol.md ASCII timing sketch redrawn as light/dark SVG (`<picture>`) in docs/diagrams/ with HTML sources + `.diagram-design` profile; content unchanged (all already single-beacon)
- ci-2: fix native-tests workflow — drop setup-python pip cache (hard-fails when repo has no requirements.txt; workflow was red since ci-1)
- feat-2: ravecore v1 — AES-128-CTR payload encryption (frame v1 via version bits in top 2 bits of id byte), streaming magnetometer hard-iron calibration (min/max figure-8 fit), circular bearing EMA + pixel hysteresis anti-flap; embedded l1lite_token + l1lite_beacon compile clean (board sub: adafruit_feather_nrf52840, same nRF52840 MCU — swap to Seeed BSP on hardware arrival); 49 tests green (was 40)
- ci-1: GitHub Actions CI — native unit tests on ubuntu-latest for every PR + master push (GitHub-hosted deliberately: public repo, fork PRs must not touch private infra)
- feat-1: firmware scaffold — PlatformIO native+nRF52 envs, ravecore pure-logic lib (geo/heading/arrow/protocol/state) + 38 unit tests all green (pio test -e native), protocol spec v0, hardware requirements doc

- docs-7: Phase 6 stretch — "become the anchor" token-promotion mode (long-press promote, listen-before-promote guard, new epoch/id)
- docs-6: single-beacon pivot — research-single-beacon.md (power budget, SF8/250 @ 1 Hz, raw RadioLib call, Wio Tracker L1 Lite pick); full PLAN.md + README rewrite w/ new mermaid diagrams; CONTRIBUTING.md; bearing formula fixed (cos-lat) + tilt-comp requirement added; review-agent fixes (water-resonance myth, QR removed, GPS overclaim)
- docs-5: CLAUDE.md — objective, locked architecture, doc rules, workflow (entry added retroactively)
- docs-4: mermaid diagrams in PLAN.md — system overview, position→arrow sequence, pointer-unit assembly, build phases + gates
- docs-3: Totem teardown + competitor round 2 research; PLAN.md — architecture, BOM, 5 build phases
- docs-2: hardware research report (Sept 2026) — prior art, board matrix, radio physics, 3 build configs; README findings summary
- docs-1: initial project brief — problem, physics, requirements, candidate architectures, roadmap
