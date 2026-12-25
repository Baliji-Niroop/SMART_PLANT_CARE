# Validation

This page distinguishes automated checks from manual checks that still need to
be run. The native tests exercise controller logic; they do not prove that
physical sensors, wiring, pump, or Wokwi behavior work.

## Automated checks

Run these commands from `firmware/`:

```powershell
python -m platformio run -e esp32doit-devkit-v1
python -m platformio test -e native
```

In the current development environment, the ESP32 build succeeds and the
native suite reports 12 passing tests. The native coverage includes soil
mapping and invalid calibration references, invalid sensor-frame hold,
wet-soil hold, dry-reading debounce, temperature and humidity limits,
empty-tank hold, cooldown after a normal or early stop, watchdog lockout, and the watering path. Tank
switch debounce and DHT error recovery are not covered by the native suite.

## Manual checks — not yet recorded

Do not treat the following as passed until a dated run and its evidence are
added. Confirm electrical design and relay polarity before connecting a pump.

### Production board

- [ ] Confirm the actual board, sensor models, pin wiring, power rails, and
  relay polarity.
- [ ] Verify serial output at 115200 baud with valid sensor readings.
- [ ] Verify dry and wet calibration using the actual soil sensor and setup.
- [ ] Verify wet-soil hold, valid dry-soil decision, empty-tank hold, and
  environment-limit holds without a pump load first.
- [ ] Verify pump run duration, watchdog, and cooldown only with a reviewed,
  electrically safe setup.
- [ ] Record the board, firmware revision, configuration, date, and observed
  results. Avoid publishing Wi-Fi credentials or other secrets in evidence.

### Wokwi simulator

The Wokwi sketch is a separate implementation. It uses a 35% moisture
threshold, linear `0..4095` mapping, active-low relay output, 6-second normal
run, 10-second watchdog, 15-second cooldown, and a 1-second loop interval.
These differ from production settings. The simulator run has not been
independently verified during this upgrade.

- [ ] Build and launch the current Wokwi project using its documented local
  toolchain.
- [ ] Observe wet-soil hold and dry-soil watering.
- [ ] Observe tank-empty and unsafe-environment holds.
- [ ] Observe normal stop, cooldown, and watchdog behavior.
- [ ] Save genuine simulator evidence and note tool/version details.

## Evidence policy

Do not mark a scenario complete based on source code, an old screenshot, or an
expected output example. Record only actions that were actually performed.
