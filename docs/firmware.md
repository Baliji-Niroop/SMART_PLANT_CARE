# Firmware overview

The production ESP32 firmware is in `firmware/` and is built with PlatformIO.
It reads soil moisture, temperature, humidity, and tank state; evaluates
watering conditions; controls the configured relay output; and reports status
to serial. Optional Wi-Fi/MQTT support publishes telemetry.

## Modules

- `src/main.cpp` coordinates setup and the main loop.
- `include/config.h` contains GPIO, threshold, timing, and default network
  settings.
- `include/calibration.h` manages dry/wet soil references in ESP32 NVS.
- `include/sensor_data.h` defines a sensor frame and soil mapping validation.
- `include/sensors.h` reads and validates sensor inputs and debounces the tank
  switch.
- `include/irrigation.h` evaluates decisions and manages relay/pump timing.
- `include/telemetry.h` prints serial status.
- `include/wifi_telemetry.h` manages optional network telemetry.

## Build and tests

Install PlatformIO with:

```powershell
python -m pip install platformio
```

From `firmware/`, build the production target and run the native tests:

```powershell
python -m platformio run -e esp32doit-devkit-v1
python -m platformio test -e native
```

Native tests require `gcc` and `g++`. The development environment has passed
the ESP32 build and 10 native tests. These checks do not validate physical
hardware or the separate Wokwi sketch.

See the root [README](../README.md), [setup guide](setup.md), and
[architecture](architecture.md) for user workflows and safety limitations.
