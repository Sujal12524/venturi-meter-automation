# Venturi-Meter Automation

An automated water-dispensing and flow-measurement setup built around a Venturi meter.
An **ESP32** measures flow with a YF-S403 sensor and shows it on a Nokia 5110 LCD, while a
**Delta PLC** opens a solenoid valve to dispense a selected quantity of water and closes it
when a level switch in the output tank trips.

Diploma final-year project, Department of Electronics & Telecommunication Engineering,
Vidyalankar Polytechnic, Mumbai (MSBTE), academic year 2023-24.

![Prototype showing flow rate on the LCD](images/prototype-flow-display.png)

## How it works

1. Water flows from the tank through the flow sensor and the Venturi meter.
2. The ESP32 counts sensor pulses and displays flow rate (L/min) on the LCD.
3. The user selects a quantity (2 / 4 / 6 / 8 L) with switches wired to the PLC.
4. The PLC opens the solenoid valve; a manometer shows the Venturi pressure difference.
5. A horizontal level switch in the output tank signals the PLC to close the valve.

See [docs/system-design.md](docs/system-design.md) for the block diagram, circuit, and algorithm.

## Repository layout

```
firmware/flow_display_esp32/   ESP32 sketch (flow rate -> Nokia 5110 LCD + serial)
hardware/bill-of-materials.md  Parts list and cost (about INR 9,030)
docs/system-design.md          Principle, block diagram, circuit, algorithm, scope
images/                        Diagrams, schematic, prototype and component photos
```

## Getting started

1. Install the Arduino IDE with ESP32 board support.
2. Install the libraries **Adafruit GFX Library** and **Adafruit PCD8544 Nokia 5110 LCD**.
3. Open `firmware/flow_display_esp32/flow_display_esp32.ino`, select your ESP32 board, upload.
4. Open the Serial Monitor at 115200 baud to see flow rate and cumulative volume.

**Wiring (ESP32):** flow sensor signal to GPIO 27; Nokia 5110 CLK 18, DIN 23, D/C 4, CE 15, RST 2.

Tune `calibrationFactor` in the sketch (default 4.5) against a known volume for your sensor.

## Hardware

ESP32, YF-S403 flow sensor, Nokia 5110 LCD, Delta DVP-ES series PLC, 12 V normally-closed
solenoid valve, relay board, horizontal level switches, toggle switches, 12 V / 5 V supplies.
Full list in [hardware/bill-of-materials.md](hardware/bill-of-materials.md).

## Not included

The PLC ladder program (WPLSoft) was not part of the project report. Add it under `plc/` if you
have the file.

## Team

Sujal Bhandari, Vishu Rawate, Amey Jadhav. Guide: Dr. Sandhya Kumari.

## License

MIT, see [LICENSE](LICENSE).
