# Hardware and Wiring Notes

This source code is a new ESP32 implementation based on the operating
principle described in the supplied 2023 paper. It is not recovered
original source code; the paper does not include a code listing.

## Assumed ESP32 pin mapping

| Function | ESP32 GPIO |
|---|---:|
| LDR analog output | 34 |
| Ultrasonic 1 TRIG / ECHO | 5 / 13 |
| Ultrasonic 2 TRIG / ECHO | 18 / 14 |
| Ultrasonic 3 TRIG / ECHO | 19 / 27 |
| LED 1 / LED 2 / LED 3 | 25 / 26 / 33 |

These are suggested pins for this implementation, not pin assignments
specified by the paper. Confirm your exact board and wiring before use.

## Important electrical notes

- Use a suitable current-limiting resistor with every LED.
- The ESP32 GPIO pins are not 5V tolerant. If using HC-SR04 sensors
  powered at 5V, reduce each Echo signal to 3.3V with a voltage divider
  or logic-level shifter before connecting it to the ESP32.
- Connect all grounds together.
- The LDR must be wired as a voltage divider. Adjust `NIGHT_THRESHOLD`
  after observing the ADC readings in bright and dark conditions.
- Adjust `VEHICLE_DISTANCE_CM` for the intended detection range.
- Check the LDR divider orientation. If the ADC reading increases in
  darkness rather than decreases, reverse the night-detection comparison.

## Scope and limitations

The paper describes LDR sensing, ultrasonic vehicle detection, ESP32
control, LED dimming, solar power, and an RTC. The supplied circuit
image does not clearly show an RTC module or a dedicated LED driver.
This starter sketch implements the central LDR + three ultrasonic
sensor + three LED control loop. RTC-based scheduling, cloud/remote
monitoring, solar charging control, and a power LED driver are not
implemented in this sketch.

Test the code with low-voltage LEDs first. Do not connect streetlight
mains or high-power LED loads directly to ESP32 pins; use a correctly
rated driver/MOSFET stage and appropriate electrical protection.
