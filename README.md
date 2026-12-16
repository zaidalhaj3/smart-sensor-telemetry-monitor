# Smart Sensor Telemetry & Threshold Monitor

An embedded systems and Python telemetry project that acquires multi-sensor analog readings (temperature and linear displacement) on Arduino, applies noise-reduction filtering, triggers hardware threshold alerts, and summarizes telemetry logs in Python.

## System Architecture
- **Firmware (`sensor_monitor.ino`):** Samples analog channels with moving-average filtering, converts ADC values to physical units (°C and mm), controls threshold alert indicators, and streams CSV telemetry over Serial.
- **Analytics Script (`telemetry_parser.py`):** Parses telemetry frames and computes min, max, average metrics, and alert counts into `telemetry_summary.json`.

## Hardware & Tools
- Arduino (C/C++), Tinkercad Circuits, Analog Sensors (RTD/LM35, LVDT), Python 3