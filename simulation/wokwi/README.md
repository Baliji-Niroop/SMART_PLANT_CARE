# Wokwi simulation

This folder contains a separate simulation sketch, circuit definition, build
script, and Wokwi configuration. It is not the production firmware. Never
flash `sketch.ino` to a physical board.

## What the simulation models

The sketch reads soil ADC, DHT22, and tank-switch values and drives a relay
indicator. The sketch source defines these simulation settings:

- Pins: DHT22 GPIO 4, soil ADC GPIO 34, tank input GPIO 5, relay GPIO 18.
- Linear ADC mapping from `0..4095` to `0..100%`.
- Dry threshold: 35%.
- Environment bounds: 15–40 °C and 30–80% humidity.
- Active-low relay output.
- Normal run: 6 seconds; watchdog: 10 seconds; cooldown: 15 seconds.
- Loop interval: 1 second.

These settings intentionally differ from production. They are code defaults,
not evidence that the circuit has been tested.

## Build

The PowerShell helper requires Arduino CLI and compiles the sketch:

```powershell
.\scripts\build-firmware.ps1
```

To let the helper install the configured ESP32 core and Arduino libraries:

```powershell
.\scripts\build-firmware.ps1 -Bootstrap
```

Build outputs go under `build/` and are generated files. The helper uses
Arduino CLI and the ESP32 core; see the script for its specific version and
library installation behavior.

## Start the simulator

The start helper attempts to invoke the Wokwi VS Code command. If that is not
available, open the folder in VS Code and invoke the Wokwi simulator command
manually. Before the first run, activate a Wokwi license through VS Code:
press F1, choose **Wokwi: Request a new License**, and complete the browser
authorization flow. The license is managed by the extension and must not be
added to tracked project files.

## Validation status

The simulator has not been run and captured as part of this upgrade. Use
[validation.md](../../docs/validation.md) to record actual outcomes. Passing
simulation scenarios would not prove the production firmware or physical
hardware is safe.
