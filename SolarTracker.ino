/*
  SolarTracker.ino
  Angle-scan solar tracker for a 3V/0.3W panel
  - Scans 0..180° to find max panel voltage
  - Rechecks periodically; rescans on performance drop
  - Prints human-readable lines AND CSV for logging
*/

#include <Servo.h>

/*** Pins ***/
const int SOLAR_PIN = A0;   // Panel + into A0 (panel - to GND)
const int SERVO_PIN = 9;    // Servo signal pin (servo powered from external 5V)

/*** Tuning ***/
const unsigned long CHECK_INTERVAL_MS = 5000; // 5 s interval between checks
const float DROP_THRESHOLD = 0.75f;           // Re-scan if current < 75% of max
const int   STEP_DEG = 2;                     // Scan resolution in degrees
const float PANEL_MAX_VOLTAGE = 3.0f;         // Max expected panel voltage (V)

/*** Sampling ***/
const int SAMPLES = 10;                       // Number of samples per reading
const unsigned long SAMPLE_DELAY_MS = 10;     // Delay between samples

/*** Globals ***/
Servo trackerServo;
float maxVoltage = 0.0f;
int   bestAngle = 90;
unsigned long lastCheck = 0;
bool  isSearching = false;

float readFilteredVoltage() {
  // Average of multiple ADC reads, scaled to volts
  float sum = 0.0f;
  for (int i = 0; i < SAMPLES; i++) {
    int raw = analogRead(SOLAR_PIN); // 10-bit: 0..1023
    float v = (raw / 1023.0f) * PANEL_MAX_VOLTAGE;
    sum += v;
    delay(SAMPLE_DELAY_MS);
  }
  return sum / SAMPLES;
}

void findOptimalAngle() {
  isSearching = true;
  float localMax = -1.0f;
  int localBest = bestAngle;

  Serial.println(F("=== Scan start ==="));
  for (int angle = 0; angle <= 180; angle += STEP_DEG) {
    trackerServo.write(angle);
    delay(300); // allow panel/servo to settle
    float v = readFilteredVoltage();
    Serial.print(angle);
    Serial.print(F(" : "));
    Serial.print(v, 3);
    Serial.println(F(" V"));

    if (v > localMax) {
      localMax = v;
      localBest = angle;
    }
  }

  if (localMax > maxVoltage) {
    maxVoltage = localMax;
  }
  bestAngle = localBest;

  trackerServo.write(bestAngle);
  Serial.print(F(">>> Locked angle: "));
  Serial.print(bestAngle);
  Serial.print(F(" deg (max="));
  Serial.print(maxVoltage, 3);
  Serial.println(F(" V)"));
  Serial.println(F("=== Scan end ==="));
  isSearching = false;
}

void setup() {
  Serial.begin(9600);
  trackerServo.attach(SERVO_PIN);

  // Move to neutral while starting
  trackerServo.write(bestAngle);
  delay(500);

  // Initial calibration scan
  findOptimalAngle();

  // CSV header (angle,voltage,timestamp_ms)
  Serial.println(F("angle,voltage,timestamp_ms"));
}

void loop() {
  unsigned long now = millis();
  if (!isSearching && (now - lastCheck >= CHECK_INTERVAL_MS)) {
    float currentV = readFilteredVoltage();

    // Emit CSV row at the locked angle
    Serial.print(bestAngle);
    Serial.print(',');
    Serial.print(currentV, 3);
    Serial.print(',');
    Serial.println(now);

    if (currentV < (maxVoltage * DROP_THRESHOLD)) {
      Serial.println(F("Drop detected -> re-scan"));
      findOptimalAngle();
    }
    lastCheck = now;
  }
}
