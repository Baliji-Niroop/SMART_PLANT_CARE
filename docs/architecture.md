# Architecture

## What the firmware does

The production ESP32 firmware samples soil moisture, temperature, humidity,
and tank state. It starts the pump only when the sensor frame is valid and the
configured watering checks pass. The firmware reports state over serial and
can publish optional MQTT telemetry.

This repository contains no web dashboard, database, or machine-learning
pipeline. Wokwi uses a separate simulation sketch.

## System architecture

```mermaid
flowchart LR
    soil["Capacitive soil sensor"] --> sensors["Sensors"]
    dht["DHT22"] --> sensors
    tank["Tank float switch"] --> sensors
    calibration["Calibration<br/>ESP32 NVS"] --> sensors
    config["config.h<br/>pins, thresholds, timers"] --> sensors
    config --> control["IrrigationController<br/>evaluate + pump safety"]
    sensors --> frame["SensorData"]
    frame --> control
    control --> relay["Relay GPIO 18"]
    relay --> pump["Pump"]
    frame --> serial["Serial telemetry<br/>115200 baud"]
    control --> serial
    frame -. optional .-> mqtt["Wi-Fi / MQTT telemetry"]
    control -. status .-> mqtt
    mqtt -.-> broker["Configured MQTT broker"]
```

The [source diagram](diagrams/system-architecture.mmd) is the editable version;
its [SVG](diagrams/system-architecture.svg) and [PNG](diagrams/system-architecture.png)
are generated previews.

## Sensor and decision flow

```mermaid
flowchart TD
    adc["ADC soil value<br/>GPIO 34"] --> map["Map with dry/wet references<br/>clamp to 0-100%"]
    temp["DHT22 temperature + humidity<br/>GPIO 4"] --> frame["Build SensorData frame"]
    map --> frame
    tank["Debounced tank switch<br/>GPIO 5"] --> frame
    refs["Calibration references<br/>ESP32 NVS or defaults"] --> map
    frame --> valid{"Frame valid?"}
    valid -->|No| invalidHold["HOLD<br/>Invalid sensor frame"]
    valid -->|Yes| checks["Check dry threshold<br/>3 consecutive readings<br/>environment, tank, cooldown"]
    checks --> decision{"All conditions pass?"}
    decision -->|No| decisionHold["HOLD<br/>Decision reason"]
    decision -->|Yes| relay["Set relay output<br/>GPIO 18"]
    relay --> pump["Pump runs for configured duration"]
    pump --> cooldown["Cooldown begins"]
    frame --> serial["Serial status report"]
    checks --> serial
    checks -. optional .-> mqtt["MQTT telemetry"]
```

The moisture mapping and watering decision are separate. The sensor module
converts the soil ADC reading using calibration references; the irrigation
controller then checks that frame and the configured safety conditions.

## Main interaction

```mermaid
sequenceDiagram
    autonumber
    actor User as Maintainer
    participant Main as firmware/src/main.cpp
    participant Cal as Calibration
    participant Sensors
    participant Logic as IrrigationController
    participant Relay as Relay output
    participant Serial as Serial telemetry
    participant MQTT as Optional MQTT

    Main->>Serial: begin at 115200 baud
    Main->>Cal: setup and open 10-second calibration window
    opt User sends D or W during window
        User->>Cal: calibration character over serial
        Cal->>Cal: save ADC reference in NVS
    end
    Main->>Sensors: begin
    Main->>Logic: begin and set relay off
    Main->>MQTT: setup if configured
    loop Firmware loop
        Main->>Logic: update pump timer and watchdog
        Main->>Sensors: update tank debounce
        Main->>MQTT: service connection if enabled
        opt Sensor interval elapsed (2 seconds)
            Main->>Sensors: read sensor frame
            Sensors->>Cal: read dry/wet references
            Sensors-->>Main: SensorData
            Main->>Logic: evaluate frame
            alt All watering conditions pass
                Logic-->>Main: shouldWater
                Main->>Logic: startPump
                Logic->>Relay: switch on
            else A condition fails
                Logic-->>Main: hold with reason
            end
        end
        opt Serial report interval elapsed (3 seconds)
            Main->>Serial: print sensor, decision, mode, pump
        end
        opt MQTT is connected and publish interval elapsed (30 seconds)
            Main->>MQTT: publish telemetry
        end
    end
```

The [sequence source](diagrams/main-sequence.mmd) and its
[SVG](diagrams/main-sequence.svg) and [PNG](diagrams/main-sequence.png) previews
are kept together.

## Irrigation states

```mermaid
stateDiagram-v2
    [*] --> Monitoring
    Monitoring --> Watering: shouldWater and pump starts
    Watering --> Cooldown: configured run duration ends
    Watering --> Cooldown: watchdog stops pump
    Cooldown --> Monitoring: cooldown expires
    Monitoring --> Error: three consecutive DHT failures
    Watering --> Error: three consecutive DHT failures
    Cooldown --> Error: watchdog lock detected
    Error --> Monitoring: sensors recover and no watchdog lock
    Error --> Error: watchdog lock requires reset
```

The state diagram's [Mermaid source](diagrams/irrigation-state-machine.mmd),
[SVG](diagrams/irrigation-state-machine.svg), and
[PNG](diagrams/irrigation-state-machine.png) are available.

## Modules

| File | Responsibility |
|---|---|
| `firmware/src/main.cpp` | Initializes modules and coordinates the loop. |
| `firmware/include/config.h` | Pin assignments, limits, timings, and Wi-Fi/MQTT defaults. |
| `firmware/include/sensors.h` | Reads the DHT22, soil ADC, and debounced tank switch. |
| `firmware/include/sensor_data.h` | Sensor frame and validated soil-moisture mapping. |
| `firmware/include/calibration.h` | Loads and stores soil references in ESP32 NVS. |
| `firmware/include/irrigation.h` | Evaluates watering conditions and controls pump timing. |
| `firmware/include/telemetry.h` | Prints status to the serial monitor. |
| `firmware/include/wifi_telemetry.h` | Optional Wi-Fi connection and MQTT telemetry. |
| `firmware/test/test_irrigation.cpp` | Native tests for mapping and irrigation decisions. |

The [module diagram](diagrams/project-structure.mmd) shows the related folders;
generated copies are [SVG](diagrams/project-structure.svg) and
[PNG](diagrams/project-structure.png).

## Defaults from `config.h`

| Setting | Default |
|---|---:|
| Soil input | GPIO 34 |
| DHT22 data | GPIO 4 |
| Tank switch | GPIO 5 |
| Relay output | GPIO 18 |
| Soil dry threshold | 60% |
| Dry readings required | 3 |
| Sensor sampling interval | 2 seconds |
| Normal pump run duration | 5 seconds |
| Pump watchdog limit | 10 seconds |
| Cooldown | 60 seconds |
| Serial speed | 115200 baud |

These are firmware defaults, not calibration results or recommendations for a
specific plant or installation. Check your sensor and hardware before use.

## Safety and error behavior

- An invalid sensor frame does not start a new watering cycle.
- A DHT22 failure count reaches the error-state threshold after three
  consecutive failed readings.
- When the controller is already watering, a single invalid frame does not
  immediately stop the pump. The normal run duration, watchdog, or transition
  to the error state stops it. Confirm this behavior is appropriate before
  unattended use.
- A failed soil calibration marks the frame invalid. References must be
  distinct and within the ESP32 ADC range.
- The watchdog locks the pump state until the controller is reset.
- Every stop of a running pump starts the cooldown, including an early stop in
  the error state.
- The firmware makes no MQTT calls while the pump runs, because a connection
  attempt can block the loop and delay the pump timer. Telemetry resumes when
  the pump stops, so the watering state itself is not published over MQTT.
- The watchdog is a software timer in the main loop. It cannot stop the pump if
  the ESP32 itself freezes.
- The relay's electrical polarity and the pump/power wiring must be verified
  for the actual modules before connecting a pump.

## Optional MQTT behavior

Copy the root `.env.example` to `.env` to provide Wi-Fi and broker settings to
the PlatformIO build. Credentials are compiled into the firmware image. The
current default broker is `broker.hivemq.com` on port `1883`; MQTT is
unencrypted and the topic `/plant/telemetry` is not private. Use only a broker
and network you trust.

The firmware subscribes to `/plant/override`, but a `PUMP_ON` message is only
logged; it does not operate the pump. MQTT is telemetry, not a remote control
interface.

## Hardware pin assignments

The diagram below reflects GPIO constants in `config.h`, not verified
electrical connections. The committed wiring image conflicts with these
assignments. Confirm the full circuit, voltage compatibility, relay polarity,
and pump wiring before physical use.

```mermaid
flowchart LR
    soil["Soil sensor output"] --> gpio34["GPIO 34<br/>ADC soil input"]
    dht["DHT22 data"] --> gpio4["GPIO 4<br/>DHT data"]
    tank["Tank switch"] --> gpio5["GPIO 5<br/>Tank input, pull-up"]
    gpio18["GPIO 18<br/>Relay output"] --> relay["Relay input"]
    note["GPIO assignments only.<br/>Power and electrical connections: TODO: confirm."]
    note -.-> gpio18
```

See the [GPIO diagram source](diagrams/gpio-map.mmd) and generated
[SVG](diagrams/gpio-map.svg) and [PNG](diagrams/gpio-map.png). The
[project structure diagram](diagrams/project-structure.mmd) is also provided
with exported [SVG](diagrams/project-structure.svg) and
[PNG](diagrams/project-structure.png).

## Simulation boundary

`simulation/wokwi/sketch.ino` is a separate simplified implementation. Its
moisture mapping, threshold, relay polarity, and timing differ from production.
The simulation checklist validates that sketch only; it is not evidence of
physical hardware behavior.
