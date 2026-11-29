/*
  Smart Street Lighting System for Future Smart Cities
  ESP32 implementation based on the supplied research paper:
  "Design and Implement IoT-Based Intelligent Manageable Smart
   Street Lighting Systems for Future Smart City" (Engineering
   Proceedings, 2023, 56, 147).

  Function:
  - LDR detects day/night.
  - Three ultrasonic sensors monitor three detection zones.
  - Each zone controls one LED.
  - At night, a detected vehicle turns the corresponding LED to
    full brightness; otherwise it remains at the low standby level.
  - During daylight, all LEDs are off.

  IMPORTANT:
  The paper does not publish a source-code listing or a definitive
  ESP32 GPIO pin table. The GPIO assignments below are practical
  implementation assumptions, not verified original project pins.
  Check and adapt them to your physical wiring before powering on.

  Hardware assumptions:
  - ESP32 development board
  - 1 LDR + 10k resistor as a voltage divider
  - 3 HC-SR04-compatible ultrasonic sensors
  - 3 LEDs, each with a suitable current-limiting resistor
  - Common ground between the ESP32 and sensor power supply

  SAFETY:
  HC-SR04 Echo outputs are commonly 5V. ESP32 GPIOs are NOT 5V
  tolerant. Use a voltage divider or level shifter on each Echo pin.
*/

#include <Arduino.h>

// ---------------- Pin configuration ----------------
// Change these pins to match your ESP32 board and wiring.
const int LDR_PIN = 34;  // ADC input; LDR voltage-divider midpoint

const int TRIG_PINS[3] = {5, 18, 19};
const int ECHO_PINS[3] = {13, 14, 27};

const int LED_PINS[3] = {25, 26, 33};

// ---------------- Control settings ----------------
const int NIGHT_THRESHOLD = 1800;       // Calibrate for your LDR circuit
const float VEHICLE_DISTANCE_CM = 100.0; // Detection distance
const int ACTIVE_BRIGHTNESS = 255;       // 100%
const int STANDBY_BRIGHTNESS = 26;       // approximately 10%
const int DAY_BRIGHTNESS = 0;

const unsigned long SENSOR_INTERVAL_MS = 100;
const unsigned long ECHO_TIMEOUT_US = 30000;

unsigned long lastSensorRead = 0;
float distances[3] = {-1, -1, -1};

float readDistanceCm(int index) {
  digitalWrite(TRIG_PINS[index], LOW);
  delayMicroseconds(3);
  digitalWrite(TRIG_PINS[index], HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PINS[index], LOW);

  unsigned long duration = pulseIn(ECHO_PINS[index], HIGH, ECHO_TIMEOUT_US);
  if (duration == 0) {
    return -1; // No valid echo
  }

  return (duration * 0.0343f) / 2.0f;
}

bool vehicleDetected(float distanceCm) {
  return distanceCm > 0 && distanceCm <= VEHICLE_DISTANCE_CM;
}

void setLedBrightness(int index, int brightness) {
  analogWrite(LED_PINS[index], constrain(brightness, 0, 255));
}

void setup() {
  Serial.begin(115200);

  pinMode(LDR_PIN, INPUT);

  for (int i = 0; i < 3; i++) {
    pinMode(TRIG_PINS[i], OUTPUT);
    pinMode(ECHO_PINS[i], INPUT);
    pinMode(LED_PINS[i], OUTPUT);
    digitalWrite(TRIG_PINS[i], LOW);
    setLedBrightness(i, DAY_BRIGHTNESS);
  }

  Serial.println();
  Serial.println("Smart Street Lighting System started.");
  Serial.println("Calibrate NIGHT_THRESHOLD and VEHICLE_DISTANCE_CM for your setup.");
}

void loop() {
  int lightLevel = analogRead(LDR_PIN);

  // This assumes the LDR divider produces a lower ADC value in darkness.
  // If your divider is wired the other way around, reverse this comparison.
  bool isNight = lightLevel < NIGHT_THRESHOLD;

  if (!isNight) {
    for (int i = 0; i < 3; i++) {
      setLedBrightness(i, DAY_BRIGHTNESS);
    }
    Serial.printf("Daylight | LDR: %d | All lights OFF\n", lightLevel);
    delay(250);
    return;
  }

  if (millis() - lastSensorRead >= SENSOR_INTERVAL_MS) {
    lastSensorRead = millis();

    for (int i = 0; i < 3; i++) {
      distances[i] = readDistanceCm(i);
      bool detected = vehicleDetected(distances[i]);

      setLedBrightness(
        i,
        detected ? ACTIVE_BRIGHTNESS : STANDBY_BRIGHTNESS
      );

      Serial.printf(
        "Zone %d: distance = %.1f cm | vehicle = %s | LED = %s\n",
        i + 1,
        distances[i],
        detected ? "YES" : "NO",
        detected ? "100%" : "10%"
      );
    }

    Serial.printf("Night mode | LDR: %d\n\n", lightLevel);
  }
}
