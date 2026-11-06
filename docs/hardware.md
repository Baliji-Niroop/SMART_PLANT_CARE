# Hardware Architecture

For unverified component notes and wiring references, see the
[hardware directory](../hardware/).

The firmware targets an ESP32 board and refers to a soil ADC, DHT22,
tank-switch input, and relay output. Exact physical components and their
electrical design have not been verified.

The committed wiring PNG conflicts with the pin assignments in the firmware.
Do not use it as an assembly guide. The [GPIO map](diagrams/gpio-map.svg)
shows signal assignments from `config.h` only. Exact components, power,
voltage compatibility, relay polarity, and pump wiring are **TODO: confirm**
against the actual parts.
