# Soil sensor calibration

Production firmware maps the soil ADC reading to a moisture percentage using
dry and wet reference values. It stores those references in ESP32 non-volatile
storage (NVS). Calibration values depend on the actual sensor and setup; the
repository defaults are not measured for your installation.

## Startup calibration

At startup the firmware opens a 10-second serial calibration window. The
serial monitor uses 115200 baud.

1. Connect the ESP32 and open the serial monitor.
2. During the calibration window, send `D` to save the current soil ADC value
   as the dry reference, or `W` to save it as the wet reference.
3. Use a consistent dry condition and a representative wet-soil condition for
   the sensor. Do not assume that a reading in air or submerged in water
   represents the soil conditions you intend to measure.
4. Confirm the saved values and resulting moisture readings in serial output.

The default references in `firmware/include/calibration.h` are dry `3950` and
wet `1650`. These values are examples in the code, not verified measurements
for a particular sensor.

## Validation and failures

The raw ADC value and both references must be in the range `0..4095`, and the
two references must differ. If they do not, the conversion fails and the
sensor frame is marked invalid, so a new watering cycle is not started.

The conversion clamps results to `0..100%`. With the default references,
values near the dry reference map toward 0%; values near the wet reference map
toward 100%. The production dry threshold is 60%, and the controller requires
three consecutive dry frames before considering a watering decision.

Check calibration with the serial output as the sensor is placed in known
conditions for your setup. Do not rely on a software test as evidence of
physical sensor accuracy. For the decision rules and limitations, see
[architecture.md](architecture.md) and [validation.md](validation.md).

## Wokwi difference

`simulation/wokwi/sketch.ino` uses a linear `0..4095` mapping and a 35%
threshold. It does not use the production calibration storage. Simulator
readings therefore do not verify production calibration.
