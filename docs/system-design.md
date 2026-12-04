# System Design

## Principle

A Venturi meter narrows the pipe so the fluid speeds up and its pressure drops.
The pressure difference between the inlet and the throat (read on a manometer)
is related to the flow rate through Bernoulli's equation and the continuity equation.

A Venturi meter has four sections: cylindrical inlet, conical convergent section,
cylindrical throat, and conical divergent outlet.

![Venturi meter parts](../images/venturi-meter-parts.png)

## Block diagram

![Block diagram](../images/block-diagram.png)

| Block | Role |
|-------|------|
| Flow meter | Measures the flow of water through the line |
| ESP32 | Reads the flow sensor pulses and drives the display |
| Display | Shows flow rate (Nokia 5110 LCD in the built prototype) |
| Venturi meter | Differential-pressure flow measurement; manometer shows the pressure difference |
| Solenoid valve | Starts/stops water flow |
| Level switch | Detects when the output tank reaches the target level |
| PLC | Opens/closes the valve based on keypad/toggle input and level-switch feedback |
| Keypad / toggle switches | Select the desired quantity of water (2, 4, 6, 8 litres) |

## Circuit

![ESP32 + flow sensor + LCD schematic](../images/circuit-schematic.png)

The ESP32 reads the flow sensor on GPIO 27 (interrupt on falling edge) and drives
the Nokia 5110 over SPI.

| Nokia 5110 pin | ESP32 GPIO |
|----------------|-----------:|
| CLK | 18 |
| DIN | 23 |
| D/C | 4 |
| CE | 15 |
| RST | 2 |

## Operating algorithm

1. Water flows from the tank through the flow meter to the Venturi meter.
2. The flow rate is displayed on the Nokia 5110 LCD.
3. The desired quantity is selected using toggle switches connected to the PLC.
4. The manometer shows the pressure difference across the Venturi meter.
5. The PLC opens the solenoid valve according to the selected input.
6. The valve stays open until the desired amount reaches the output tank.
7. The horizontal level switch signals the PLC to close the valve when the target is reached.

![Flowchart](../images/flowchart.png)

## Advantages and limitations

**Advantages:** accurate; accuracy is independent of temperature and pressure in the pipe;
no moving parts; very low energy loss; high discharge coefficient and pressure recovery;
works with water, slurries, chemicals and dirty liquids; installable horizontally,
inclined or vertically; little risk of clogging.

**Limitations:** large, so hard to fit where space is limited; costlier than other flowmeters;
limited flow range; unsuitable for very small pipe diameters.

## Applications

Water treatment plants, chemical processing, HVAC systems, power generation, oil and gas.

## Future scope

- Advanced sensing (laser-based, non-intrusive ultrasonic)
- Machine learning for anomaly detection and predictive maintenance
- Wireless / IoT connectivity for remote monitoring and control
- Multi-parameter measurement (temperature, viscosity, density)
- Calibration drift and sensor-fouling mitigation
- Miniaturization / microfluidics
- Environmental monitoring (rivers, wastewater)
