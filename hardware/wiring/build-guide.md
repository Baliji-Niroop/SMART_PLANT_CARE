# Hardware verification notes

This is not an assembly or wiring procedure. The actual component models and
electrical design have not been verified, and the checked-in wiring image
conflicts with the firmware pin assignments. Do not connect or power a pump
using this file or the legacy image.

Before creating an assembly guide, confirm and document:

- The exact ESP32 board and sensor, switch, relay, and pump model numbers.
- GPIO and ADC compatibility, logic voltage, and the actual relay input
  polarity.
- Power-source ratings and pump startup/run current.
- Isolation, grounding, protection, and safe switching requirements for the
  chosen relay and load.
- Whether firmware pin assignments and the physical circuit agree.

Firmware GPIO defaults are listed in [hardware/README.md](../README.md) and
shown in the code-derived [GPIO map](../../docs/diagrams/gpio-map.svg). That
diagram only maps signal names to GPIOs. It does not show power or establish
electrical safety.

After the physical design has been reviewed, replace this note with
component-specific assembly instructions and record actual validation in
[docs/validation.md](../../docs/validation.md). Until then, hardware wiring is
**TODO: confirm**.
