# Project progress

This timeline separates the repository's recorded history from validation
performed during the current upgrade. A feature being present in a commit does
not by itself mean it was tested on physical hardware.

## Repository history

The existing Git history records these milestones:

- `7a1e1ba` — added project progress log and changelog.
- `cd14791` — rewrote the project README.
- `6d59d9b` — aligned firmware build configuration with PlatformIO.
- `7142fa2` — added a placeholder environment example.

Earlier documentation included claims about physical prototypes and simulator
runs. Those claims have not been independently verified here and are not
treated as test results.

## Upgrade on `upgrade/v2`

- [x] **Phase 1 — structure:** moved the production entry point into
  `firmware/src/main.cpp`, updated the PlatformIO source layout, renamed
  documentation, and added `.editorconfig`.
  Commit: `9e7fa43`.
- [x] **Phase 2 — firmware and tests:** validated soil calibration and ADC
  ranges, loaded optional Wi-Fi/MQTT build values from the root `.env`, removed
  SSID logging, and repaired the native test setup.
  Commit: `5c011dc`. Verified: ESP32 PlatformIO build and 10 native tests.
- [x] **Phase 3 — interface documentation:** clarified the existing serial
  interface, calibration, MQTT limits, and simulation boundary; no dashboard
  or new user-facing feature was added.
  Commit: `dbc77da`.
- [x] **Phase 4 — diagrams:** added code-derived Mermaid diagrams and SVG/PNG
  exports, and updated architecture and hardware caveats.
  Commit: `a94b3d6`.
- [x] **Phase 5 — documentation:** refreshed the user-facing guides, removed
  unsupported hardware/test claims, and checked Markdown links and commands.
  Verified again: ESP32 PlatformIO build succeeded; 10 native tests passed.
- [x] **Phase 6 — automation and hygiene:** added a pinned clang-format
  configuration, an isolated pre-commit hook, and GitHub Actions checks for
  formatting, ESP32 build, and native tests. Local hook and matching build/test
  commands passed; the hosted workflow awaits a push.
- [ ] **Phase 7 — final verification:** run documented build/tests, audit
  secrets and stale references, and record final scorecard and remaining
  confirmation items.

## Known work remaining

- Physical electrical details, exact components, relay polarity, and pump
  wiring: **TODO: confirm**.
- Wokwi token configuration that does not expose a credential in tracked
  files: **TODO: confirm**.
- A current, genuine simulator or hardware screenshot: not yet captured.
