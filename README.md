# ESP32 Smart Plant Care

![PlatformIO](https://img.shields.io/badge/PlatformIO-ESP32-000000?logo=platformio&logoColor=white)
![License: MIT](https://img.shields.io/badge/License-MIT-green.svg)
![Status](https://img.shields.io/badge/status-simulation%20%2B%20firmware-blue)

A small ESP32-based irrigation controller for keeping plants healthy without overwatering them.

## Demo

![Validation screenshot](assets/screenshots/validation_scenarios.png)

> Demo note: the project includes a validation screenshot in assets/screenshots; a real hardware photo can be added later if you want to show the installed system.

## Why I built it

Plants are easy to forget. This project keeps the watering decision simple and safe: it checks the soil, the environment, and the tank before turning on the pump.

## Features

- Reads soil moisture, temperature, humidity, and tank level.
- Blocks watering when sensor data is invalid or the environment is unsafe.
- Prevents rapid restart by using a cooldown period after each pump cycle.
- Stops the pump if it runs too long or if the tank is empty.
- Reports status through the serial monitor and optional MQTT/Wi-Fi telemetry.
- Includes a Wokwi simulation for safe testing before hardware use.

## Tech stack

| Area | Details |
|---|---|
| Controller | ESP32 DevKit V1 |
| Firmware | Arduino framework via PlatformIO |
| Sensors | Capacitive soil sensor, DHT22, float switch |
| Communication | Wi-Fi + PubSubClient for MQTT |
| Simulation | Wokwi |
| Testing | PlatformIO native tests |

## Project structure

```text
plant-care/
├── README.md                     # Project overview and setup guide
├── LICENSE                       # MIT license
├── .gitignore                    # Local build and editor exclusions
├── CONTRIBUTING.md               # Contribution notes
├── docs/                        # Architecture, hardware, calibration, troubleshooting
│   ├── README.md
│   ├── PROGRESS.md               # Build timeline and milestones
│   ├── CHANGELOG.md              # Short change log, newest first
│   ├── 01_architecture.md
│   ├── 04_calibration.md
│   ├── 06_validation.md
│   └── 07_troubleshooting.md
├── firmware/                     # Production ESP32 firmware and tests
│   ├── firmware.ino
│   ├── platformio.ini
│   ├── include/
│   └── test/
├── hardware/                    # Components, wiring diagrams, and build notes
│   ├── components/
│   └── wiring/
├── simulation/                   # Wokwi simulator files
│   ├── README.md
│   └── wokwi/
├── assets/                       # Diagrams and screenshots used in docs
│   ├── diagrams/
│   └── screenshots/
└── .vscode/                      # Local editor tasks
```

## How it works

```mermaid
flowchart TD
A[Read soil, temperature, humidity, tank state] --> B{Sensors valid?}
B -- No --> C[Hold and report fault]
B -- Yes --> D{Soil dry enough?}
D -- No --> E[Hold]
D -- Yes --> F{Environment safe?}
F -- No --> G[Hold]
F -- Yes --> H{Tank has water?}
H -- No --> I[Hold]
H -- Yes --> J{Cooldown finished?}
J -- No --> K[Hold]
J -- Yes --> L[Start pump]
L --> M[Pump runs for set time]
M --> N[Cooldown starts]
```

The controller checks the plant state and safety rules before watering. If one rule fails, the pump stays off.

## Getting started

### Prerequisites

- Python 3
- PlatformIO CLI
- ESP32 board support for PlatformIO
- For the native test target on Windows: a C/C++ toolchain such as MinGW/MSYS2 or Visual Studio Build Tools
- Optional: Wokwi account and CLI for simulation testing

### Install

```bash
git clone https://github.com/Baliji-Niroop/plant-care.git
cd plant-care
python -m pip install platformio
```

### Build the native test target

```bash
cd firmware
python -m platformio test -e native
```

### Build the ESP32 firmware

```bash
cd firmware
python -m platformio run -e esp32doit-devkit-v1
```

### Upload to hardware

```bash
cd firmware
python -m platformio run -e esp32doit-devkit-v1 -t upload
```

## Usage

Use the serial monitor at 115200 baud while the device runs:

```bash
cd firmware
python -m platformio device monitor -b 115200
```

Expected output includes messages such as:

```text
ESP32 Smart Plant Irrigation
System ready. Monitoring started.
[init] Production firmware online
```

If the sensor values are valid and the soil is dry, the controller may print a pump-start event and then move into cooldown.

## Project status

- [x] Firmware reads soil moisture, temperature, and humidity.
- [x] Tank-empty safety check is in place.
- [x] Pump start, cooldown, and watchdog logic exist.
- [x] Serial telemetry is implemented.
- [x] MQTT/Wi-Fi telemetry is available as an optional feature.
- [x] Wokwi simulation and validation notes are included.
- [x] Documentation and diagrams are in the repo.
- [ ] Real-world field deployment has not been recorded in this repo.
- [ ] No live hardware dashboard is included in the project.

## Future improvements

- Improve real-plant calibration notes with measured examples.
- Add a simple dashboard for live telemetry.
- Document full hardware assembly and testing steps for beginners.

## Author

Baliji Niroop  
GitHub: https://github.com/Baliji-Niroop  
Email: niroop.2015@gmail.com

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE).

[Progress log](docs/PROGRESS.md) | [Changelog](docs/CHANGELOG.md)
