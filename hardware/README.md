# Hardware notes

The repository does not establish a verified physical build. Exact component
models, electrical ratings, power requirements, relay polarity, and pump
wiring are **TODO: confirm** against the parts in use.

The production firmware defaults in `firmware/include/config.h` assign:

| Signal | GPIO |
|---|---:|
| Soil ADC | 34 |
| DHT22 data | 4 |
| Tank switch | 5 |
| Relay control | 18 |

These are software pin assignments only. They are not a wiring specification.
The existing [`wiring-diagram.png`](wiring/wiring-diagram.png) conflicts with
the firmware pin map; do not use it to assemble or power hardware.

The [BOM](components/bom.txt), [component notes](components/README.md),
[wiring notes](wiring/README.md), and [build guide](wiring/build-guide.md)
retain useful project context but are not verified sourcing or assembly
instructions. Confirm electrical compatibility independently before
connecting a pump.

For code-derived GPIO visualization, see the [GPIO map](../docs/diagrams/gpio-map.svg).
