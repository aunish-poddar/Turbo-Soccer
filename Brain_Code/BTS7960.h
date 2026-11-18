#ifndef BTS7960_H
#define BTS7960_H

#include "Arduino.h"

// --- LED for Receiving Signal ---
const int LED_PIN = 2;

class motorDrive
{
  int RPWM_PIN, LPWM_PIN;
  // --- Motor Driver Control for BTS7960 ---
  void stopMotor()
  {
    analogWrite(RPWM_PIN, 0);
    analogWrite(LPWM_PIN, 0);
  }

  void moveForward(int speed)
  {
    analogWrite(LPWM_PIN, 0);
    analogWrite(RPWM_PIN, speed);
  }

  void moveBackward(int speed)
  {
    analogWrite(RPWM_PIN, 0);
    analogWrite(LPWM_PIN, abs(speed));
  }

public:
  motorDrive(int RPWM, int LPWM) // Assigning the pins easily with the function
  {
    RPWM_PIN = RPWM;
    LPWM_PIN = LPWM;
  }
  void begin()
  {
    pinMode(RPWM_PIN, OUTPUT);
    pinMode(LPWM_PIN, OUTPUT);
  }

  // --- Drives BTS7960 motor drivers proportionally (-255 to 255) ---
  void setMotorOutput(int SPEED)
  {
    SPEED = constrain(SPEED, -255, 255);
    // Motor Output according to speed and its sign
    if (SPEED > 0)
    {
      moveForward(SPEED); // Using motor driver's pins
                          // analogWrite(RPWM, leftSpeed);
                          // analogWrite(LPWM, 0);
    }
    else if (SPEED < 0)
    {
      moveBackward(SPEED); // Using motor driver's pins
                           // analogWrite(RPWM, 0);
                           // analogWrite(LPWM, abs(leftSpeed));
    }
    else
    {
      stopMotor(); // Using motor driver's pins
                   // analogWrite(RPWM, 0);
                   // analogWrite(LPWM, 0);
    }
  }
  void motorTest()
  {
    Serial.println("Motor Forward (Half Speed)...");
    // Motor Forward Run
    setMotorOutput(128); // 50% duty cycle (0-255)
    digitalWrite(LED_PIN, HIGH);
    delay(3000);

    Serial.println("Motor Stop...");
    // Motor Stop
    setMotorOutput(0);
    digitalWrite(LED_PIN, LOW);
    delay(1000);

    Serial.println("Motor Backward (Half Speed)...");
    // Motor Backward Run
    setMotorOutput(-128); // 50% duty cycle (0-255)
    digitalWrite(LED_PIN, HIGH);
    delay(3000);

    Serial.println("Motor Stop...");
    // Motor Stop
    setMotorOutput(0);
    digitalWrite(LED_PIN, LOW);
    delay(1000);
  }
};

#endif