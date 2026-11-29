# Smart Street Lighting System for Future Smart Cities

An IoT-based intelligent street lighting concept using ambient-light
sensing, ultrasonic vehicle detection, an ESP32 controller, LED dimming,
and solar energy integration.

## Project overview

This project is based on the published paper **“Design and Implement
IoT-Based Intelligent Manageable Smart Street Lighting Systems for
Future Smart City”** (Engineering Proceedings, 2023, 56, 147).

The proposed system uses an LDR to detect daylight conditions and
ultrasonic sensors to detect vehicle movement. The controller adjusts
LED brightness so that lighting is reduced when no vehicle is detected
and increased when a vehicle approaches.

## Repository contents

- `code/smart_street_lighting.ino` — ESP32 Arduino starter implementation.
- `images/circuit-screenshot.png` — circuit diagram (add your image here).
- `research/research-paper.pdf` — published paper (add the PDF here).
- `HARDWARE_NOTES.md` — assumed pin mapping, wiring guidance, and limitations.

## Hardware components

- ESP32 development board
- Light Dependent Resistor (LDR)
- Ultrasonic sensors
- LEDs and current-limiting resistors
- Solar panel and battery power system
- Suitable voltage regulation and LED driver circuitry

## Working principle

1. The LDR measures ambient light.
2. During daylight, the LEDs remain off.
3. At night, ultrasonic sensors monitor the detection zones.
4. When a vehicle is detected, the corresponding LED is set to full
   brightness.
5. When no vehicle is detected, the corresponding LED stays at a
   low standby brightness.

## Circuit diagram

Add the circuit image at `images/circuit-screenshot.png`.

![Smart street lighting circuit](images/circuit-screenshot.png)

## Source code

The Arduino sketch is in [`code/smart_street_lighting.ino`](code/smart_street_lighting.ino).

The code is a new implementation based on the paper's described
operating principle. It is **not the original source code** from the
research project. The paper does not publish its original code or a
complete ESP32 GPIO pin table. The pin assignments in this repository
are implementation assumptions and must be checked against the actual
hardware before use.

See [`HARDWARE_NOTES.md`](HARDWARE_NOTES.md) before wiring or running it.

## Research results reported in the paper

For the paper's modeled 1 km road scenario, the reported daily energy
consumption is:

| Lighting system | Daily energy consumption |
|---|---:|
| Methyl halide lighting | 120 kWh |
| Conventional LED lighting | 28.8 kWh |
| Proposed dimming LED | 19.68 kWh |

The paper reports potential energy savings of up to 80% compared with
traditional streetlamp systems. These are results reported by the
publication, not measurements produced by this starter sketch.

## Research publication

**Title:** Design and Implement IoT-Based Intelligent Manageable Smart
Street Lighting Systems for Future Smart City

**Authors:** Md. Humayun Kabir, Abdullah Al Noman, Abdullah Al Afiq,
Reajul Hasan Raju, Mohammad Nadib Hasan, and Ahmad.

**Published in:** Engineering Proceedings, 2023, 56, 147.

**DOI:** https://doi.org/10.3390/ASEC2023-15535

Add the paper PDF to `research/research-paper.pdf`.

## Safety and implementation notes

- ESP32 GPIOs are not 5V tolerant. Use a voltage divider or level
  shifter for 5V ultrasonic Echo signals.
- Do not drive high-power streetlights directly from ESP32 pins.
  Use a suitably rated LED driver or switching stage.
- Calibrate the LDR threshold and vehicle detection distance.
- The paper also discusses RTC-based control and remote management;
  those features are not implemented in this starter sketch.

## Author

**Abdullah Al Noman**

GitHub: https://github.com/Noman87370
