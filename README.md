# Environmental Data Logger
### Arduino Uno + DHT11 Sensor

A real-time environmental monitoring system that continuously reads, timestamps, and logs temperature and humidity data — with configurable threshold alerting and session statistics.

Built to mirror the remote sensor logging systems used in oilfield, industrial survey, and environmental monitoring operations.

---

## Features

- Real-time temperature and humidity readings every 2 seconds
- Heat index calculation
- Timestamped data log (HH:MM:SS from session start)
- Configurable high/low threshold alerts for both temperature and humidity
- Session statistics summary (max/min values) every 10 readings
- Clean formatted serial output — readable as a live field data feed
- Robust error handling for sensor read failures

---

## Hardware Required

| Component | Quantity |
|---|---|
| Arduino Uno | 1 |
| DHT11 Temperature & Humidity Sensor | 1 |
| Jumper wires | 3 |
| USB cable | 1 |

---

## Wiring

```
DHT11 Module    →    Arduino Uno
────────────────────────────────
VCC             →    5V
GND             →    GND
DATA/OUT        →    Digital Pin 2
```

---

## Libraries Required

Install via Arduino IDE → Sketch → Include Library → Manage Libraries:

- **DHT sensor library** by Adafruit
- **Adafruit Unified Sensor** by Adafruit

---

## Configuration

All thresholds and intervals are defined at the top of the sketch for easy adjustment:

```cpp
#define TEMP_HIGH        40.0   // °C — high temperature alert
#define TEMP_LOW          5.0   // °C — low temperature alert
#define HUMIDITY_HIGH    80.0   // %  — high humidity alert
#define HUMIDITY_LOW     20.0   // %  — low humidity alert
#define LOG_INTERVAL_MS  2000   // Logging interval in milliseconds
```

---

## Serial Monitor Output

Set baud rate to **9600** in Arduino IDE Serial Monitor.

```
  ╔══════════════════════════════════════╗
  ║    ENVIRONMENTAL DATA LOGGER v1.0    ║
  ║    Arduino Uno + DHT11 Sensor        ║
  ╚══════════════════════════════════════╝
  Log interval   : 2 seconds
  Temp thresholds: 5.0 C  /  40.0 C
  Humid thresholds: 20.0 %  /  80.0 %
  ──────────────────────────────────────
  Initialising sensor...
  Sensor ready. Logging started.

  [TIME]     Temp        Humidity    HeatIndex   Status          Reading
  ─────────────────────────────────────────────────────────────────────
  [00:00:02] Temp: 28.0 C  |  Humidity: 65.0 %  |  HeatIdx: 30.2 C  |  NORMAL  |  Reading #1
  [00:00:04] Temp: 28.0 C  |  Humidity: 65.0 %  |  HeatIdx: 30.2 C  |  NORMAL  |  Reading #2
  ...

  ┌─────────────────────────────────────┐
  │         SESSION SUMMARY              │
  │  Readings taken : 10
  │  Temp  max/min  : 29.0 C / 27.5 C
  │  Humid max/min  : 67.0 % / 63.0 %
  └─────────────────────────────────────┘
```

---

## Real-World Relevance

This project demonstrates core concepts used in professional field instrumentation:

- **Sensor interfacing** — reading digital sensor data via single-wire protocol
- **Threshold monitoring** — automated alerting when values exceed safe limits
- **Data timestamping** — essential for any field data logging system
- **Session statistics** — min/max tracking mirrors data QC in survey operations
- **Serial communication** — the foundation of how field instruments transmit data

---

## Project Structure

```
EnvironmentalDataLogger/
├── EnvironmentalDataLogger.ino   # Main Arduino sketch
└── README.md                     # This file
```

---

## Author
Utkarsh — Embedded Systems & Field Engineering Portfolio  
Part of a hands-on embedded systems learning series targeting field engineering roles in oilfield and environmental monitoring sectors.
