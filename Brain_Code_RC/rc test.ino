#include <Arduino.h>

// Define ESP32 pins connected to receiver channel signal outputs
#define CH1_PIN 16 // Steering / Yaw (Right Stick X)
#define CH2_PIN 17 // Throttle (Right Stick Y)
#define CH5_PIN 18 // Switch SwA (Kicker)

void setup() {
  Serial.begin(115200);

  // Set receiver signal pins as inputs
  pinMode(CH1_PIN, INPUT);
  pinMode(CH2_PIN, INPUT);
  pinMode(CH5_PIN, INPUT);

  Serial.println("--- Flysky FS-i6X PWM Test (No i-BUS) ---");
}

void loop() {
  // Read pulse duration in microseconds (1000us to 2000us)
  // Timeout set to 25000us (25ms)
  unsigned long ch1_Yaw      = pulseIn(CH1_PIN, HIGH, 25000);
  unsigned long ch2_Throttle = pulseIn(CH2_PIN, HIGH, 25000);
  unsigned long ch5_SwA      = pulseIn(CH5_PIN, HIGH, 25000);

  // Failsafe check
  if (ch1_Yaw < 900 || ch2_Throttle < 900) {
    Serial.println("STATUS: Signal lost or pin disconnected.");
  } else {
    Serial.print("Ch1 (Yaw): ");
    Serial.print(ch1_Yaw);
    Serial.print(" us | Ch2 (Throttle): ");
    Serial.print(ch2_Throttle);
    Serial.print(" us | Ch5 (SwA): ");
    Serial.print(ch5_SwA);
    Serial.println(" us");
  }

  delay(100);
}