#include <Arduino.h>
#include <IBusBM.h>

// Define ESP32 pins connected to receiver channel signal outputs
//#define CH1_PIN 13  // Steering / Yaw (Right Stick X)
//#define CH2_PIN 12  // Throttle (Right Stick Y)
// #define CH3_PIN 14  // Throttle (Left Stick Y)
// #define CH4_PIN 27  // Steering (Left Stick X)
// #define CH5_PIN 25  // Switch SwA (Kicker)
// #define CH6_PIN 33  // Switch SwB (Kicker)

IBusBM IBus;

void setup() {
  Serial.begin(115200);

  /*

  // Set receiver signal pins as inputs
  pinMode(CH1_PIN, INPUT);
  pinMode(CH2_PIN, INPUT);
  pinMode(CH3_PIN, INPUT);
  pinMode(CH4_PIN, INPUT);
  pinMode(CH5_PIN, INPUT);
  pinMode(CH6_PIN, INPUT);

  Serial.println("--- Flysky FS-i6X PWM Test (No i-BUS) ---");

  */
  
  // Initialize Serial2 with RX on GPIO 18 and TX on GPIO 17
  // Serial2.begin(115200, SERIAL_8N1, 18, 17);
  IBus.begin(Serial2, IBUSBM_NOTIMER, 18, 17);
  Serial.println("iBUS receiver initialized on GPIO 18!");

  Serial.println("--- Flysky FS-i6X Receiver Test ---");
  Serial.println("iBUS receiver initialized!");
}



void loop() {
  /*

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

  Serial.println("");

  delay(2000);
  */

  // Read and print channels 1 through 6
  for (int i = 0; i < 10; i++) {
    Serial.print("Ch");
    Serial.print(i + 1);
    Serial.print(": ");
    Serial.print(IBus.readChannel(i));
    Serial.print("\t");
  }
  Serial.println();
  delay(50);
}