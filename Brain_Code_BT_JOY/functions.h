#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <Arduino.h>

extern unsigned long lastRecvTime;
extern const int LRPWM;
extern const int LLPWM;
extern const int RRPWM;
extern const int RLPWM;

inline void stopMotors() {
  analogWrite(LRPWM, 0);
  analogWrite(LLPWM, 0);
  analogWrite(RRPWM, 0);
  analogWrite(RLPWM, 0);
}

inline void setMotorOutputs(int leftSpeed, int rightSpeed) {
  leftSpeed = constrain(leftSpeed, -255, 255);
  rightSpeed = constrain(rightSpeed, -255, 255);

  // Left Motor Output
  if (leftSpeed > 0) {
    analogWrite(LRPWM, leftSpeed);
    analogWrite(LLPWM, 0);
  } else if (leftSpeed < 0) {
    analogWrite(LRPWM, 0);
    analogWrite(LLPWM, abs(leftSpeed));
  } else {
    analogWrite(LRPWM, 0);
    analogWrite(LLPWM, 0);
  }

  // Right Motor Output
  if (rightSpeed > 0) {
    analogWrite(RRPWM, rightSpeed);
    analogWrite(RLPWM, 0);
  } else if (rightSpeed < 0) {
    analogWrite(RRPWM, 0);
    analogWrite(RLPWM, abs(rightSpeed));
  } else {
    analogWrite(RRPWM, 0);
    analogWrite(RLPWM, 0);
  }
}

inline void processJoystickData(int joyX, int joyY) {
  if (abs(joyX) < 5) joyX = 0;
  if (abs(joyY) < 5) joyY = 0;

  int steering = map(joyX, -100, 100, -255, 255);
  int throttle = map(joyY, -100, 100, -255, 255);

  int leftPower = throttle + steering;
  int rightPower = throttle - steering;

  setMotorOutputs(leftPower, rightPower);
}

inline void parseCommand(String cmd) {
  cmd.trim();

  if (cmd.startsWith("JOY:")) {
    String data = cmd.substring(4);
    int commaIndex = data.indexOf(',');

    if (commaIndex != -1) {
      int joyX = data.substring(0, commaIndex).toInt();
      int joyY = data.substring(commaIndex + 1).toInt();

      processJoystickData(joyX, joyY);
      lastRecvTime = millis();
    }
  }
}

#endif