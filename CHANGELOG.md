# Changelog

Notable project changes are recorded here. Entries follow the
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/) format.

## [Unreleased]

### Added
- Added GitHub Actions checks for formatting, ESP32 builds, and native tests.
- Added a local pre-commit formatting hook and repository clang-format config.
- Added six code-derived Mermaid diagrams with SVG and PNG exports.
- Added native irrigation tests; the current development run passed 12 tests.
- Added `.editorconfig` and updated setup and architecture documentation.

### Changed
- Moved the production firmware entry point to `firmware/src/main.cpp`.
- Read optional Wi-Fi and MQTT build settings from a local root `.env` file.
- Clarified serial usage, simulator boundaries, and unverified hardware details.
- Removed stale screenshots, superseded diagrams, and duplicated hardware,
  firmware, and simulation documentation after checking references.
- Refreshed the repository structure diagram to match the cleaned tree.

### Fixed
- MQTT connection attempts no longer run while the pump is on. They could block
  the loop and delay the pump timer and watchdog. The MQTT timeout is now 5
  seconds instead of the library default of 15.
- Stopping the pump early, for example in the error state, now starts the
  cooldown. Two native tests cover this.
- Invalid soil calibration and out-of-range ADC readings now invalidate the
  sensor frame instead of producing an apparent moisture value.

## [2026-05-24]

### Changed
- The repository history records non-blocking MQTT reconnect logic and a soil
  mapping change. This entry describes the historical change; it is not a
  hardware validation result.

## [2026-04-28]

### Added
- Added cleaner documentation structure and a clearer project quickstart.
- Decoupled sensor data handling and improved project guidance.

## [2026-04-18]

### Changed
- Aligned watchdog recovery and environment safety checks.

## [2026-04-14]

### Changed
- Updated documentation and hardware setup notes.

## [2026-04-12]

### Added
- Added system diagrams, licensing, and enhanced README files.
- Reorganized the repository structure for cleaner navigation.

## [2026-04-11]

### Added
- Cleaned the repo layout and added the hardware wiring diagram.

## [2026-04-09]

### Added
- Added the modular firmware sketch and finalized the project structure.
