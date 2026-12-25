# ESP32 Smart Plant Care

**A small ESP32 controller that checks plant and tank conditions before it runs a pump.**

[![PlatformIO](https://img.shields.io/badge/build-PlatformIO-orange?logo=platformio)](https://platformio.org/)
[![CI](https://github.com/Baliji-Niroop/SMART_PLANT_CARE/actions/workflows/ci.yml/badge.svg)](https://github.com/Baliji-Niroop/SMART_PLANT_CARE/actions/workflows/ci.yml)
[![Language](https://img.shields.io/badge/language-C%2B%2B11-blue)](https://isocpp.org/)
[![License: MIT](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)

## Project overview

![Code-derived system architecture](docs/diagrams/system-architecture.svg)

> This is a generated architecture diagram, not a photograph or a claim of
> working physical hardware. No current hardware demo screenshot is verified.

## What it is and why I built it

This project contains production firmware for an ESP32 plant-watering
controller and a separate Wokwi simulation. I built it to explore a simple,
fail-safe watering decision: read the sensors, check the conditions, and keep
the pump off when a required check fails.

The repository does not contain a web dashboard, light sensor, database, or
machine-learning model.

## Features

- Reads soil moisture, temperature, humidity, and tank-switch state.
- Stores dry and wet soil calibration references in ESP32 non-volatile storage.
- Requires a valid sensor frame, dry readings, safe environment, water in the
  tank, and an expired cooldown before starting the pump.
- Stops a normal pump cycle after its configured run duration and has a
  separate watchdog limit.
- Reports state to the serial monitor at 115200 baud.
- Can publish optional Wi-Fi/MQTT telemetry. MQTT `PUMP_ON` messages are only
  logged; they do not control the pump.
- Includes a separate, simplified Wokwi sketch for software-only exploration.

## Tech stack

| Area | Technology |
|---|---|
| Controller | ESP32 DevKit V1 (PlatformIO board target) |
| Firmware | C++11, Arduino framework, PlatformIO |
| Sensor library | DHT sensor library for ESPx |
| Optional telemetry | Wi-Fi and PubSubClient for MQTT |
| Calibration storage | ESP32 Preferences (NVS) |
| Tests | PlatformIO native environment and Unity |
| Formatting | clang-format with repository configuration |
| Simulation | Wokwi project and Arduino CLI helper scripts |

## Architecture overview

1. The firmware samples the soil ADC, DHT22, and debounced tank switch.
2. Soil ADC values are mapped using stored dry/wet references; invalid
   calibration makes the frame invalid.
3. The irrigation controller checks soil dryness, three consecutive dry
   readings, temperature and humidity limits, tank state, and cooldown.
4. The relay is controlled by a timed pump cycle, watchdog, and state machine.
5. Status is printed to serial; optional MQTT publishes telemetry. Wokwi is a
   separate implementation, not a hardware test.

```mermaid
flowchart LR
    soil["Soil sensor"] --> sensors["Sensors"]
    dht["DHT22"] --> sensors
    tank["Tank switch"] --> sensors
    calibration["Calibration in ESP32 NVS"] --> sensors
    sensors --> data["SensorData"]
    data --> logic["IrrigationController"]
    logic --> relay["Relay output"]
    relay --> pump["Pump"]
    data --> serial["Serial telemetry"]
    logic --> serial
    logic -. optional .-> mqtt["MQTT telemetry"]
```

Editable Mermaid source and exported [SVG](docs/diagrams/system-architecture.svg)
and [PNG](docs/diagrams/system-architecture.png) are available. The other
code-derived views are the [data flow](docs/diagrams/data-flow.svg),
[main sequence](docs/diagrams/main-sequence.svg),
[irrigation state machine](docs/diagrams/irrigation-state-machine.svg),
[project structure](docs/diagrams/project-structure.svg), and
[GPIO map](docs/diagrams/gpio-map.svg). See [architecture.md](docs/architecture.md)
for details.

## Project structure

```text
SMART_PLANT_CARE/
├── firmware/
│   ├── src/main.cpp             # Production firmware entry point
│   ├── include/                 # Sensor, calibration, control, and telemetry modules
│   ├── test/                    # Native irrigation and mapping tests
│   ├── platformio.ini           # Build and test environments
│   └── load_env.py              # Reads local build settings from .env
├── simulation/wokwi/            # Separate Wokwi sketch and circuit
├── hardware/                    # Hardware pin map; physical wiring needs confirmation
├── docs/                         # Setup, usage, validation, and architecture
│   └── diagrams/                # Mermaid sources and generated SVG/PNG copies
├── .env.example                  # Fake values for optional compile-time settings
├── CHANGELOG.md
├── CONTRIBUTING.md
├── LICENSE
└── README.md
```

## Quick start

### Prerequisites

- Python 3 and a working internet connection for PlatformIO's first build.
- A C++ compiler for native tests. PlatformIO's native environment expects
  `gcc` and `g++`; on Windows, install a MinGW-w64 distribution and add its
  `bin` folder to `PATH`.
- For uploading: an ESP32 board and its USB serial driver.

### Install, build, and test

Download the project, then install PlatformIO from its folder:

```powershell
git clone https://github.com/Baliji-Niroop/SMART_PLANT_CARE.git
Set-Location SMART_PLANT_CARE
python -m pip install platformio
```

Build the production firmware:

```powershell
Set-Location firmware
python -m platformio run -e esp32doit-devkit-v1
```

If an ESP32 is connected and its electrical setup has been verified, upload
with:

```powershell
python -m platformio run -e esp32doit-devkit-v1 -t upload
```

Run the native tests:

```powershell
python -m platformio test -e native
```

PlatformIO downloads the board platform and libraries on the first build.
For Windows toolchain setup, optional MQTT configuration, and troubleshooting,
see [setup.md](docs/setup.md).

## Usage

To open the serial monitor after connecting the ESP32:

```powershell
Set-Location firmware
python -m platformio device monitor -b 115200
```

At startup, the serial monitor displays a 10-second calibration prompt. Send
`D` to store the current soil reading as the dry reference, or `W` for the wet
reference. If neither is sent, saved or default values are used. See the
[calibration guide](docs/calibration.md) before relying on those defaults.

A periodic status report has this shape; the measurement values and decision
reason depend on the connected sensors:

```text
========== SYSTEM STATUS ==========
Uptime: <seconds>s
--- Sensor Snapshot ---
Reading: valid
Soil: <value>% [dry or ok]
Temp: <value> C
Humidity: <value> %
Tank: <available or empty>
--- Decision ---
Action: <WATER NOW or HOLD>
Reason: <decision reason>
Mode: <monitoring, watering, cooldown, or error>
Pump: <off, running, or watchdog lock>
```

For step-by-step serial and simulation instructions, see
[usage.md](docs/usage.md). The simulator uses different timing and relay
polarity from production. Do not flash the simulation sketch to a physical
board.

## Configuration

| Key in `.env` | Default | Purpose |
|---|---|---|
| `WIFI_SSID` | `YOUR_WIFI_SSID` | Enables the optional Wi-Fi connection when changed. |
| `WIFI_PASS` | `YOUR_WIFI_PASSWORD` | Wi-Fi password. |
| `MQTT_BROKER` | `broker.hivemq.com` | MQTT broker hostname. |
| `MQTT_PORT` | `1883` | MQTT broker port; must be between 1 and 65535. |

Copy `.env.example` to `.env` at the repository root. PlatformIO reads it at
build time; the values are compiled into the firmware image. `.env` is ignored
by Git. The default MQTT connection is unencrypted and uses a public broker;
do not send private telemetry through it.

Pin assignments, calibration defaults, thresholds, and timing are in
[`config.h`](firmware/include/config.h). Verify electrical details and
calibration for the actual hardware before use.

## Testing

Run the native test suite from `firmware/`:

```powershell
python -m platformio test -e native
```

It covers soil mapping, invalid frames, debounce, environment limits, tank
interlock, cooldown, watchdog behavior, and the watering path. It does not
validate sensor hardware, wiring, pump behavior, or the Wokwi sketch. See the
[validation checklist](docs/validation.md). CI runs the firmware build, native
tests, and formatting check on pushes and pull requests.

## Progress

- [x] Production ESP32 firmware builds with PlatformIO.
- [x] Twelve native tests pass in the development environment.
- [x] Code-derived Mermaid diagrams are in `docs/diagrams/`.
- [ ] Confirm component models, electrical wiring, relay polarity, and power
  requirements against the actual hardware.
- [ ] Run and record Wokwi validation using the current simulator setup.
- [ ] Capture a genuine hardware or simulator screenshot.

## Roadmap

- Verify the electrical design and replace the unverified wiring illustration.
- Run the documented Wokwi scenarios and record reproducible evidence.
- Review MQTT security and deployment configuration before using real telemetry.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md) for the build, test, and review steps.

## License

MIT. See [LICENSE](LICENSE).

## Author

Baliji Niroop

[GitHub](https://github.com/Baliji-Niroop) ·
[Email](mailto:niroop.2015@gmail.com)

[Progress](docs/progress.md) · [Changelog](CHANGELOG.md)
