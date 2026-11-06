# Setup

These steps build and test the production firmware. Building does not require
physical hardware; uploading and watering do.

## Requirements

- Python 3 and internet access for the first PlatformIO build.
- A GCC-compatible C++ compiler (`gcc` and `g++`) for native tests. Windows
  users need MinGW-w64 available on `PATH`.
- An ESP32 DevKit V1 and USB serial driver only if uploading to a board.

## Install PlatformIO

From the repository root:

```powershell
python -m pip install platformio
```

PlatformIO installs the ESP32 platform and declared libraries on the first
build. The declared firmware libraries are DHT sensor library for ESPx and
PubSubClient.

## Optional Wi-Fi and MQTT configuration

1. Copy the sample configuration:

   ```powershell
   Copy-Item .env.example .env
   ```

2. Replace the placeholder Wi-Fi SSID and password. Set the MQTT broker and
   port if you do not want the defaults.
3. Build the firmware again. `firmware/load_env.py` reads `.env` during the
   PlatformIO build.

`.env` is ignored by Git. Do not commit it. The values are compiled into the
firmware image, so do not publish a firmware binary built with private
credentials. MQTT uses plaintext on the configured port; the current default
is a public broker and shared topic.

## Build the production firmware

```powershell
Set-Location firmware
python -m platformio run -e esp32doit-devkit-v1
```

The output is generated under `firmware/.pio/build/` and is ignored by Git.

## Run native tests

From `firmware/`:

```powershell
python -m platformio test -e native
```

The native environment uses Unity and requires `gcc`/`g++`. If PlatformIO says
one of these commands is not recognized, install a MinGW-w64 toolchain and
open a new terminal with its `bin` directory on `PATH`.

## Upload and open the serial monitor

Connect the ESP32, verify the physical wiring independently, and run:

```powershell
python -m platformio run -e esp32doit-devkit-v1 -t upload
python -m platformio device monitor -b 115200
```

If upload cannot find a port, list available devices with
`python -m platformio device list`. Do not connect a pump until the board pins,
relay polarity, voltage compatibility, power supply, and wiring are confirmed
for the actual components. The checked-in wiring PNG does not match the
firmware pins.

## Optional Wokwi simulation

The simulator uses `simulation/wokwi/sketch.ino`, a separate sketch with
different timing, mapping, and relay polarity. It is not the production
firmware.

The repository includes PowerShell build and start helpers under
`simulation/wokwi/scripts/`. They require Arduino CLI; launching the simulator
also requires the Wokwi VS Code extension/CLI setup. The current
`wokwi.toml` contains a placeholder license value. **Wokwi token configuration
without editing a tracked file is TODO: confirm.** Do not put a real token in a
committed file.

## Troubleshooting

| Message or symptom | Check |
|---|---|
| `platformio` is not recognized | Use `python -m platformio` from the project. |
| `gcc` or `g++` is not recognized | Install MinGW-w64 and add its `bin` directory to `PATH`; restart the terminal. |
| ESP32 platform or library download fails | Check internet access, then rerun the build command. |
| Upload cannot find the board | Check the USB cable, driver, port, and board connection. |
| Serial monitor is unreadable | Set the monitor speed to 115200 baud. |
| MQTT stays offline | Check the local `.env`, broker, network access, and configured port. MQTT is optional. |
| Pump behavior differs from the docs | Check configuration and calibration first; physical hardware behavior has not been verified in this repository. |

For calibration steps, see [calibration.md](calibration.md). For exact
firmware behavior, see [architecture.md](architecture.md).
