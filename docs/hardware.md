# Hardware Architecture

For detailed component sourcing and wiring, see the [Hardware Directory](../hardware/).

## Core Components
- **Microcontroller**: ESP32 DevKit V1
- **Sensors**: Capacitive Soil Sensor, DHT22 (Temp/Humidity), Float Switch
- **Actuators**: 5V DC Pump driven via 1-Channel Relay
- **Power**: Split rail power supply to prevent ESP32 brownouts during pump inrush.

The committed wiring PNG conflicts with the pin assignments in the firmware.
Do not use it as an assembly guide. The [GPIO map](diagrams/gpio-map.svg)
shows pin assignments from `config.h` only; power, voltage compatibility,
relay polarity, and pump wiring are **TODO: confirm** against the actual parts.
