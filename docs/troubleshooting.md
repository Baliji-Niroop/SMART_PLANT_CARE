# Troubleshooting

These checks cover the repository's build and configured firmware. Physical
fault-finding depends on the actual components and wiring, which are not
verified here.

| Symptom | Check |
|---|---|
| `python -m platformio` fails | Install PlatformIO with `python -m pip install platformio`. |
| Native test says `gcc` or `g++` is missing | Install a GCC-compatible compiler; on Windows, add MinGW-w64's `bin` folder to `PATH` and restart the terminal. |
| ESP32 build cannot download platform or libraries | Check internet access and retry the PlatformIO build. |
| Upload cannot find the board | Check the USB data cable, serial driver, selected port, and board connection. |
| Serial output is unreadable | Set the monitor baud rate to 115200. |
| Soil frame is invalid | Check that the ADC value and both calibration references are within 0..4095 and dry/wet references differ. Recalibrate using [calibration.md](calibration.md). |
| DHT values are invalid | Check the configured GPIO and sensor connection. Three consecutive DHT failures can move the controller into its error state. |
| Tank state is unexpected | The firmware uses `INPUT_PULLUP` and treats LOW as water present by default. Confirm the actual switch and wiring before use. |
| Pump does not start | Read the serial decision reason; check moisture threshold, three dry readings, environment limits, tank state, and cooldown. Do not infer a wiring fault from logic tests. |
| MQTT remains disconnected | Check the local `.env`, Wi-Fi access, broker hostname, and port. MQTT is optional. |

## Important pump behavior

The configured normal run duration is 5 seconds and the watchdog is 10
seconds. A single invalid frame does not immediately stop a pump that is
already running; the duration stop, watchdog, or error-state transition
stops it. A watchdog lock requires reset. Verify that this behavior is
acceptable for the actual installation before unattended use.

The wiring image in `hardware/wiring/` conflicts with the firmware's GPIO
assignments. Do not wire a real pump from that image or from unverified
historical build notes. See [hardware.md](hardware.md) and
[validation.md](validation.md).
