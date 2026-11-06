# Hardware notes

The repository does not establish a verified physical build. Exact component
models, electrical ratings, power requirements, relay polarity, and pump
wiring are **TODO: confirm** against the parts in use. Do not connect a pump
based only on these pin assignments.

The production firmware defaults in `../firmware/include/config.h` assign:

| Signal | GPIO |
|---|---:|
| Soil ADC | 34 |
| DHT22 data | 4 |
| Tank switch | 5 |
| Relay control | 18 |

These are software pin assignments only, not a wiring specification.

For code-derived GPIO visualization, see the [GPIO map](../docs/diagrams/gpio-map.svg).
For system behavior and safety limitations, see
[architecture](../docs/architecture.md) and
[validation requirements](../docs/validation.md).
