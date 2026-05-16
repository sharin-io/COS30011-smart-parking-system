# IoT-Enabled Smart-Parking and Environmental Management System with Dynamic Pricing Analytics

## Executive Summary

This project presents an intelligent, automated, full-stack smart parking ecosystem built upon a tiered "Sense-Analyze-Act" framework. The system moves away from traditional, static parking structures by incorporating multi-sensor array tracking, real-time edge computing decision intelligence, database synchronization, environmental protection loops, and a responsive web dashboard. By replacing raw, hardcoded variables with dynamic settings controlled completely via an administrative backend, the system demonstrates an industry-grade approach to asset tracking, data structures, and environmental automation.

## System Architecture & Component Mapping

The system is decoupled into four separate layers to achieve optimal processing performance and maintainability:

### Physical (Sensing) Layer

Controlled by an Arduino Uno R3, this layer interacts directly with physical elements using an asynchronous, non-blocking `millis()` architecture. It reads:

- Dual MFRC522 RFID modules for entrance and exit validation
- MQ-135 analog air quality sensor for exhaust monitoring
- Six LDR 5528 photoresistors via independent voltage dividers to determine individual spot occupancy

### Peripheral Expansion Layer

Two daisy-chained 74HC595 shift registers extend the Arduino's output capability using a 3-wire serial interface. This enables management of 12 indicator LEDs (6 green / 6 red) while preserving digital pins. A 20x4 I2C LCD provides real-time feedback at the gates.

### Edge & Analytics Layer

A Debian 12 Linux virtual machine hosts a multithreaded Python daemon communicating with the Arduino via `pyserial`. The edge layer:

- Processes serial telemetry from the Arduino
- Queries a 5-table MariaDB relational database
- Calculates optimal spot vectors with array sorting structures
- Adjusts MQ-135 safety bounds using external weather data
- Applies dynamic pricing with traffic congestion multipliers
- Handles administrative commands through a Telegram Bot API

### UI & Actuation Layer

A localized Apache2/PHP dashboard delivers real-time monitoring and configuration. Physical actuation is managed by:

- Dual SG90 servo motors controlling the entry and exit barrier gates
- A 5V DC fan driven by an L298N H-Bridge for environmental air flushing

## Core Workflows

### Entry & Check-In Sequence

1. A driver taps an RFID token at the entrance.
2. The Arduino sends the UID string downstream to the Debian edge server.
3. The Python engine verifies authorization and account balance against MariaDB.
4. If valid, the nearest vacant spot is assigned, the transaction is recorded, the pricing estimate is displayed, and the entrance servo opens the gate.
5. If invalid, the gate remains locked and an access-denied log is created.

### Continuous Monitoring & Safety Automation

- The Arduino continuously samples 6 LDR channels to detect spot occupancy.
- Occupancy changes are pushed to MariaDB and reflected on local spot indicators.
- A Python scheduler checks for overstaying vehicles and sends Telegram alerts if needed.
- The MQ-135 monitors air quality; on hazardous emission levels, the system logs a `GAS_ALERT`, engages the fan, and can lock gates until conditions stabilize.

### Exit, Dynamic Pricing, & Checkout Sequence

1. A driver taps out at the exit RFID scanner.
2. The Python billing routine calculates duration and applies the current pricing rules from the `Settings` table.
3. Rush-hour or traffic surge multipliers are applied when appropriate.
4. The fee is deducted from the user balance and the transaction is finalized.
5. The spot is released and the exit barrier opens.

## Project Strengths

- **Decoupled Design:** Separate firmware, edge, database, and web layers.
- **Hardware Optimization:** 74HC595 shift registers manage 12 LEDs with minimal Arduino pins.
- **Data-Driven Control:** Thresholds, rates, and API endpoints are configurable through the database.
- **Closed-Loop Automation:** Sensor telemetry and external APIs directly influence actuators and alerts.
- **Real-Time Management:** The PHP dashboard supports live monitoring and administrative overrides.

## System Architecture

The system is organized into four primary layers:

- `firmware/` — Arduino Uno sketch for sensor polling, serial transfer, and actuator commands.
- `edge/` — Python edge engine for serial ingestion, database updates, rule evaluation, and command dispatch.
- `database/` — SQL schema for the smart parking database.
- `web/` — PHP dashboard for viewing live parking status, analytics, transactions, and settings.

## Required Assignment Coverage

### Task 1: Physical Layer

- Uses Arduino Uno as the hardware controller.
- Includes at least one digital sensor and one analog sensor in the design.
- Includes at least two actuators in the architecture.
- Firmware is implemented in `firmware/smart_parking_uno/smart_parking_uno.ino`.

### Task 2: Serial Communication

- Serial communication is handled between Arduino and the edge device.
- The edge engine in `edge/main.py` is designed to receive sensor telemetry and return actuator commands.

### Task 3: Database Persistence

- `database/schema.sql` defines the smart parking database schema.
- Data flow follows: sensor → Arduino → edge server → database.

### Task 4: Edge Analytics

- The Python edge layer contains placeholder logic for conditional automation and analytics.
- The design supports simple automation rules such as triggering actuators when thresholds are exceeded.

### Task 5: User Interface

- A web dashboard is available under `web/`.
- Pages include live dashboard, analytics, settings, transactions, and database connectivity.
- The UI is built as a simple PHP website with CSS and JavaScript support.

## Repository Layout

```text
smart-parking-iot/
├── .gitignore
├── README.md
├── database/
│   └── schema.sql
├── firmware/
│   └── smart_parking_uno/
│       └── smart_parking_uno.ino
├── edge/
│   ├── main.py
│   └── config.py
└── web/
    ├── css/
    │   └── style.css
    ├── js/
    │   └── analytics.js
    ├── index.php
    ├── analytics.php
    ├── settings.php
    ├── transactions.php
    └── db_connect.php
```

## Component Summary

- **Hardware controller:** Arduino Uno
- **Analog sensor example:** LDR or gas sensor input (light / air quality)
- **Digital sensor example:** parking bay occupancy or RFID/digital proximity
- **Actuators:** servo-driven gate, indicator LEDs, alarm/notification output
- **Edge device:** Raspberry Pi / Debian VM running Python 3.10+
- **Database:** MariaDB / MySQL
- **Web UI:** PHP 8.2+ dashboard

## Setup Instructions

1. Install `python3`, `mysql-server`/`mariadb`, and an Apache2/PHP web server.
2. Import `database/schema.sql` into MariaDB.
3. Update `edge/config.py` and `web/db_connect.php` with database credentials.
4. Deploy `web/` under your web server document root.
5. Connect Arduino to the edge device using a serial port and update `SERIAL_PORT` in `edge/config.py`.

## Future Enhancements

- Extend edge analytics to compute mean, min/max, and trend analysis.
- Add full serial payload parsing in `edge/main.py`.
- Implement live UI updates via AJAX or WebSocket.
- Add detailed database tables for users, transactions, and decision logs.
