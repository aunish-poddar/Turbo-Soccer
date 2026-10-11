#ifndef BTS7960_H
#define BTS7960_H

#include "Arduino.h"

// --- Motor Driver Control for BTS7960 ---

void stopMotor(int RPWM_PIN, int LPWM_PIN)
{
    analogWrite(RPWM_PIN, 0);
    analogWrite(LPWM_PIN, 0);
}

void moveForward(int RPWM_PIN, int LPWM_PIN, int speed)
{
    analogWrite(RPWM_PIN, speed);
    analogWrite(LPWM_PIN, 0);
}

void moveBackward(int RPWM_PIN, int LPWM_PIN, int speed)
{
    analogWrite(RPWM_PIN, 0);
    analogWrite(LPWM_PIN, abs(speed));
}


// --- Drives BTS7960 motor drivers proportionally (-255 to 255) ---

void setMotorOutput(int RPWM_PIN, int LPWM_PIN, int SPEED)
{
    SPEED = constrain(SPEED, -255, 255);
    // Motor Output according to speed and its sign
    if (SPEED > 0)
    {
        moveForward(RPWM_PIN, LPWM_PIN, SPEED); // Using motor driver's pins
                                             // analogWrite(RPWM, leftSpeed);
                                             // analogWrite(LPWM, 0);
    }
    else if (SPEED < 0)
    {
        moveBackward(RPWM_PIN, LPWM_PIN, SPEED); // Using motor driver's pins
                                              // analogWrite(RPWM, 0);
                                              // analogWrite(LPWM, abs(leftSpeed));
    }
    else
    {
        stopMotor(RPWM_PIN, LPWM_PIN); // Using motor driver's pins
                                 // analogWrite(RPWM, 0);
                                 // analogWrite(LPWM, 0);
    }
}

#endif