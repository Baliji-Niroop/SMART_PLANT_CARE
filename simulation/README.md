# Simulation

The Wokwi project is a separate software-only sketch under `wokwi/`. It
provides a way to explore simplified sensor and irrigation logic; it does not
run the production PlatformIO firmware and does not verify physical hardware.

The simulation sketch uses a linear soil mapping, a 35% dry threshold,
active-low relay output, 6-second normal run, 10-second watchdog,
15-second cooldown, and a 1-second control interval. These values differ
from production. See [the Wokwi guide](wokwi/README.md) and
[validation checklist](../docs/validation.md).

The current simulator project has not been independently run and recorded
during this upgrade. No simulator screenshot is claimed as validation
evidence.
