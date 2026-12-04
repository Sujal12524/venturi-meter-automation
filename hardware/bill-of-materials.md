# Bill of Materials

| # | Component | Qty | Cost (INR) |
|---|-----------|-----|-----------:|
| 1 | Flow sensor YF-S403, 0.75" | 1 | 150 |
| 2 | ESP32 dev board | 1 | 350 |
| 3 | Nokia 5110 LCD module | 1 | 310 |
| 4 | Toggle switch | 4 | 30 |
| 5 | Horizontal level switch | 4 | 450 |
| 6 | Delta DVP-ES2 PLC | 1 | 7000 |
| 7 | 12 V power supply | 1 | 150 |
| 8 | 12 V relay board | 1 | 80 |
| 9 | 5 V power supply | 2 | 200 |
| 10 | Connecting wires (10 m) | – | 100 |
| 11 | Solenoid valve, 12 V DC, normally closed | 1 | 210 |
| | **Total** | | **9,030** |

## Component notes

- **ESP32** - dual-core MCU with Wi-Fi/Bluetooth; reads the flow sensor and drives the LCD.
- **YF-S403 flow sensor** - hall-effect turbine sensor; outputs pulses proportional to flow.
- **Nokia 5110 LCD** - 84x48 monochrome SPI display (PCD8544 controller).
- **Solenoid valve** - electrically opens/closes the water line; controlled by the PLC through the relay board.
- **Delta DVP-ES series PLC** - runs the valve-control logic (programmed with WPLSoft).
- **Horizontal level switch** - float switch in the output tank; tells the PLC when the target volume is reached.
