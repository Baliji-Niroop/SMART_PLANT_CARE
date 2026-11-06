# Progress log

## Phase 1: Repo foundation and hardware structure ✅ Done
- The project was organized around the main system areas: firmware, hardware, simulation, docs, and assets.
- Hardware documentation and the wiring diagram were added to support assembly and troubleshooting.

## Phase 2: Modular firmware and safety logic ✅ Done
- The ESP32 firmware was split into separate logic modules for sensors, calibration, pump control, and telemetry.
- Safety rules were added to avoid watering when the soil is not dry, the environment is unsafe, the tank is empty, or the cooldown is active.

## Phase 3: Calibration and validation workflow ✅ Done
- Calibration logic was added to store dry and wet soil references in non-volatile memory.
- Validation docs were added for simulator scenarios and expected behavior.

## Phase 4: Documentation and project polish ✅ Done
- Architecture, deployment, troubleshooting, and hardware notes were expanded into a clearer docs set.
- The repo README was cleaned up for easier first-time onboarding.

## Phase 5: MQTT safety and soil mapping refactor ✅ Done
- MQTT reconnect logic was made non-blocking to avoid blocking the main loop.
- Soil mapping logic was made safer and less error-prone during dry/wet calibration.
