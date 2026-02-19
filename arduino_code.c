#include <Wire.h>
const int MPU = 0x68;  // MPU-6050 I2C address

// Accelerometer Data
float AccX, AccY, AccZ;

// Thresholds for Impact Detection
const float thresholdAccXBack  = 0.50;   // Threshold for detecting back impact
const float thresholdAccYRight = -0.20;  // Threshold for detecting right-side impact
const float thresholdAccYLeft  = 0.10;   // Threshold for detecting left-side lift
const float thresholdAccZ      = -0.80;  // Relaxed AccZ threshold

// Built-in LED Pin and Pin 3
const int ledPin = LED_BUILTIN;  // Built-in LED
const int pin3 = 3;              // Pin 3

// Timing Variables
unsigned long accidentDetectedTime = 0;  // Time when accident was detected
const unsigned long ledDuration = 3000;  // LED glow duration (3 seconds)
const unsigned long pin3Duration = 8000; // Pin 3 high duration (8 seconds)
bool accidentDetected = false;

void setup() {
  Wire.begin();
  Wire.beginTransmission(MPU);
  Wire.write(0x6B);  // Wake up the MPU-6050
  Wire.write(0);
  Wire.endTransmission(true);

  Serial.begin(9600);

  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);  // Ensure LED is off initially

  pinMode(pin3, OUTPUT);
  digitalWrite(pin3, LOW);    // Ensure Pin 3 is low initially
}

void loop() {
  // Request data from MPU-6050
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);  // Starting with register 0x3B (ACCEL_XOUT_H)
  Wire.endTransmission(false);
  Wire.requestFrom(MPU, 6, true);  // Request 6 bytes for accelerometer

  // Read accelerometer data
  AccX = (Wire.read() << 8 | Wire.read()) / 16384.0;
  AccY = (Wire.read() << 8 | Wire.read()) / 16384.0;
  AccZ = (Wire.read() << 8 | Wire.read()) / 16384.0;

  // Print values to the serial monitor
  Serial.print("AccX: "); Serial.print(AccX);
  Serial.print(" AccY: "); Serial.print(AccY);
  Serial.print(" AccZ: "); Serial.println(AccZ);

  // Detect impact
  if ((AccX > thresholdAccXBack && AccZ < thresholdAccZ) ||
      (AccY < thresholdAccYRight && AccZ < thresholdAccZ) ||
      (AccY > thresholdAccYLeft && AccZ < thresholdAccZ)) {

    if (!accidentDetected) {
      Serial.println("Accident detected!");
      accidentDetected = true;
      accidentDetectedTime = millis();  // Record time of detection
    }
  }

  // Manage LED glow (3 seconds)
  if (accidentDetected && millis() - accidentDetectedTime < ledDuration) {
    digitalWrite(ledPin, HIGH);  // Turn on the LED
  } else {
    digitalWrite(ledPin, LOW);   // Turn off the LED after 3 seconds
  }

  // Manage Pin 3 state (8 seconds)
  if (accidentDetected && millis() - accidentDetectedTime < pin3Duration) {
    digitalWrite(pin3, HIGH);  // Keep Pin 3 high
  } else {
    digitalWrite(pin3, LOW);   // Set Pin 3 low after 8 seconds
    accidentDetected = false;  // Reset accident detection flag
  }
}