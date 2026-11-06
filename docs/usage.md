# Using the plant-care firmware

The current interface is the ESP32 serial monitor. The repository does not
include a web dashboard or remote pump controls.

## Read serial status

1. Build and upload the production firmware using the steps in [setup.md](setup.md).
2. Open the serial monitor at **115200 baud**:

   ```powershell
   Set-Location firmware
   python -m platformio device monitor -b 115200
   ```

3. During startup, the firmware opens a 10-second calibration window. Send
   `D` to store the current soil ADC value as dry, or `W` to store it as wet.
   If you do not send either command, the saved references or code defaults
   remain in use.
4. Read the status report, printed every three seconds. It shows sensor-frame
   validity, soil moisture, temperature, humidity, tank state, the irrigation
   decision and reason, system mode, and pump state.

The pump decision uses the configured moisture threshold, three consecutive
dry readings, environmental bounds, tank state, and cooldown. See
[architecture.md](architecture.md) for the decision flow and exact defaults.

## Try the Wokwi simulation

The simulation is a separate, simplified sketch. Follow
[the simulation guide](../simulation/wokwi/README.md) and
[the validation checklist](validation.md). Simulation timing, moisture mapping,
and relay polarity differ from production. Do not flash the simulation sketch
to physical hardware.

## Optional MQTT telemetry

Wi-Fi and MQTT are disabled while the default placeholder SSID is configured.
To enable them, copy the root `.env.example` to `.env`, enter your network
settings, then rebuild and upload. The build reads those values from `.env`;
the firmware does not read the file at runtime.

Telemetry is published to `/plant/telemetry` over unencrypted MQTT. The
firmware subscribes to `/plant/override`, but a `PUMP_ON` message is only
logged; it does not operate the pump. Use a broker and network you trust.
