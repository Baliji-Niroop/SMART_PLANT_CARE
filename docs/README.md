# Documentation index

Start with the [project README](../README.md). These guides describe current
firmware behavior and identify hardware or simulation details that still need
verification.

- [Architecture](architecture.md): data flow, controller, states, and limits.
- [Setup](setup.md): PlatformIO install, build, tests, and upload.
- [Usage](usage.md): serial interface, calibration, and optional MQTT.
- [Calibration](calibration.md): soil ADC references and validation.
- [Firmware](../firmware/README.md): source modules and build commands.
- [Hardware notes](../hardware/README.md): GPIO defaults and unverified physical design.
- [Validation](validation.md): automated checks and manual tests still needed.
- [Troubleshooting](troubleshooting.md): build, sensor, and controller checks.
- [Progress](progress.md): repository history, upgrade commits, and remaining work.
- [Diagrams](diagrams/): editable Mermaid sources and exported previews.

The physical wiring is not verified. See the [hardware notes](../hardware/README.md)
before attempting any assembly.
