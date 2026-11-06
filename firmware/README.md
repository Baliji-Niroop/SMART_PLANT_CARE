# Production firmware

This PlatformIO project builds the production firmware for the configured
ESP32 DevKit V1 target. A successful build does not verify physical wiring,
sensors, relay, or pump.

## Code layout

| File | Role |
|---|---|
| `src/main.cpp` | Initializes firmware modules and coordinates the main loop. |
| `include/config.h` | GPIO assignments, thresholds, timings, defaults, and system states. |
| `include/calibration.h` | Loads and saves soil references in ESP32 NVS. |
| `include/sensor_data.h` | Sensor frame and validated soil moisture mapping. |
| `include/sensors.h` | Reads the ADC, DHT22, and debounced tank switch. |
| `include/irrigation.h` | Evaluates watering conditions and manages relay timing. |
| `include/telemetry.h` | Formats serial status output. |
| `include/wifi_telemetry.h` | Optional Wi-Fi connection and MQTT telemetry. |
| `test/test_irrigation.cpp` | Native Unity tests for mapping and controller behavior. |

## Build and test

Install PlatformIO with `python -m pip install platformio`, then run these
commands from this directory:

```powershell
python -m platformio run -e esp32doit-devkit-v1
python -m platformio test -e native
```

The native environment requires a GCC-compatible compiler (`gcc` and `g++`).
See [setup](../docs/setup.md) for Windows toolchain setup.

To upload and monitor a connected board:

```powershell
python -m platformio run -e esp32doit-devkit-v1 -t upload
python -m platformio device monitor -b 115200
```

## Actual firmware defaults

Values below are defined in `include/config.h`:

| Setting | Default |
|---|---:|
| Soil ADC | GPIO 34 |
| DHT22 data | GPIO 4 |
| Tank switch | GPIO 5 |
| Relay control | GPIO 18, active-high |
| Tank water-present level | LOW with `INPUT_PULLUP` |
| Soil threshold | 60% |
| Consecutive dry readings | 3 |
| Sensor interval | 2 seconds |
| Normal pump duration | 5 seconds |
| Pump watchdog | 10 seconds |
| Cooldown | 60 seconds |
| Serial speed | 115200 baud |

These are source defaults, not measured hardware characteristics or
recommendations for a particular plant. Verify component compatibility,
electrical connections, and relay polarity before connecting a pump.

## Watering decision

The controller requires a valid sensor frame, soil below the configured
moisture threshold for three readings, an in-range temperature and humidity,
water present in the tank, and an expired cooldown. The configured environment
ranges are 15–40 °C and 30–80% humidity.

An invalid frame prevents a new watering cycle. One invalid frame does not
immediately stop a pump that is already running. A normal duration stop, the
watchdog, or entry to the error state after repeated DHT failures stops it.
The watchdog lock requires a reset. Review this behavior before any unattended
use; software tests do not establish physical safety.

## Soil calibration

The firmware opens a 10-second serial calibration window at startup. Send `D`
to save the current raw ADC value as dry, or `W` to save it as wet. References
are stored in ESP32 NVS. The source defaults are dry `3950`, wet `1650`.
References must be distinct and in the valid ADC range. See
[calibration.md](../docs/calibration.md).

## Optional Wi-Fi and MQTT

Copy the repository-root `.env.example` to `.env` and set values before
building. The pre-build script `load_env.py` validates recognized keys and
provides compile-time definitions. Credentials are embedded in the resulting
firmware image. MQTT defaults to the unencrypted public broker
`broker.hivemq.com:1883`; do not use that default for private telemetry.
Messages on `/plant/override` are logged but do not control the pump.

## Simulation boundary

Use `simulation/wokwi/sketch.ino` only with Wokwi. It is a separate sketch
with different moisture mapping, threshold, timing, and relay polarity. It is
not interchangeable with this firmware. Physical wiring remains **TODO:
confirm**; the legacy wiring illustration conflicts with these GPIO defaults.

For the complete architecture, see [architecture.md](../docs/architecture.md).
