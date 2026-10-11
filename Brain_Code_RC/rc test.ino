#include <Arduino.h>

// Define ESP32 pins connected to receiver channel signal outputs
#define CH1_PIN 13  // Steering / Yaw (Right Stick X)
#define CH2_PIN 12  // Throttle (Right Stick Y)
#define CH3_PIN 14  // Throttle (Left Stick Y)
#define CH4_PIN 27  // Steering (Left Stick X)
#define CH5_PIN 25  // Switch SwA (Kicker)
#define CH6_PIN 33  // Switch SwB (Kicker)

void setup() {
  Serial.begin(115200);

  // Set receiver signal pins as inputs
  pinMode(CH1_PIN, INPUT);
  pinMode(CH2_PIN, INPUT);
  pinMode(CH3_PIN, INPUT);
  pinMode(CH4_PIN, INPUT);
  pinMode(CH5_PIN, INPUT);
  pinMode(CH6_PIN, INPUT);

  Serial.println("--- Flysky FS-i6X PWM Test (No i-BUS) ---");
}

void loop() {
  // Read pulse duration in microseconds (1000us to 2000us)
  // Timeout set to 25000us (25ms)
  unsigned long ch1 = pulseIn(CH1_PIN, HIGH, 25000);
  unsigned long ch2 = pulseIn(CH2_PIN, HIGH, 25000);
  unsigned long ch3 = pulseIn(CH3_PIN, HIGH, 25000);
  unsigned long ch4 = pulseIn(CH4_PIN, HIGH, 25000);
  unsigned long ch5 = pulseIn(CH5_PIN, HIGH, 25000);
  unsigned long ch6 = pulseIn(CH6_PIN, HIGH, 25000);

  // Failsafe check
  if (ch1 < 900) {
    Serial.println("STATUS: Signal lost or pin1 disconnected.");
  }

  if (ch2 < 900) {
    Serial.println("STATUS: Signal lost or pin2 disconnected.");
  }

  if (ch3 < 900) {
    Serial.println("STATUS: Signal lost or pin3 disconnected.");
  }

  if (ch4 < 900) {
    Serial.println("STATUS: Signal lost or pin4 disconnected.");
  }

  if (ch5 < 900) {
    Serial.println("STATUS: Signal lost or pin5 disconnected.");
  }

  if (ch6 < 900) {
    Serial.println("STATUS: Signal lost or pin6 disconnected.");
  }



  Serial.print("Ch1 (Yaw): ");
  Serial.print(ch1);
  Serial.print(" us | Ch2 (Throttle): ");
  Serial.print(ch2);
  Serial.print(" us | Ch3 (Throttle): ");
  Serial.print(ch3);
  Serial.print(" us | Ch4 (Yaw): ");
  Serial.print(ch4);
  Serial.print(" us | Ch5 (SWA): ");
  Serial.print(ch5);
  Serial.print(" us | Ch6 (SwB): ");
  Serial.print(ch6);
  Serial.println(" us");

  delay(2000); // For Better Analysis
}