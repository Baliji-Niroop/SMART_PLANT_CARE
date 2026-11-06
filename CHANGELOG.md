# Changelog

## 2026-11-06

### Changed
- Moved the production firmware entry point to `firmware/src/main.cpp`.
- Validated soil calibration and ADC input before using a frame for watering.
- Read optional Wi-Fi and MQTT build settings from a local root `.env` file.
- Clarified serial usage, simulator boundaries, and unverified hardware details.

### Added
- Six code-derived Mermaid diagrams with SVG and PNG exports.
- Native irrigation tests; the current development run passed 10 tests.
- `.editorconfig` and updated setup and architecture documentation.

## 2026-05-24
- The repository history records non-blocking MQTT reconnect logic and a soil
  mapping change. This entry describes the historical change; it is not a
  hardware validation result.

## 2026-04-28
- Added cleaner documentation structure and a clearer project quickstart.
- Decoupled sensor data handling and improved project guidance.

## 2026-04-18
- Aligned watchdog recovery and environment safety checks.

## 2026-04-14
- Updated documentation and hardware setup notes.

## 2026-04-12
- Added system diagrams, licensing, and enhanced README files.
- Reorganized the repository structure for cleaner navigation.

## 2026-04-11
- Cleaned the repo layout and added the hardware wiring diagram.

## 2026-04-09
- Added the modular firmware sketch and finalized the project structure.
