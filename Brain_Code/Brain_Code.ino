//#include <WiFi.h>
//#include <WiFiUdp.h>
#include "BluetoothSerial.h"

// --- Safety Check for Bluetooth ---
#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please update your ESP32 Arduino Core.
#endif

// --- Mode Switch Pin ---
const int modeSwitchPin = 23; // HIGH = RC Receiver Mode | LOW = Bluetooth Mode

// --- RC Receiver Pins ---
const int ch1Pin = 18; // Channel 1 (Steering / Turning)
const int ch2Pin = 19; // Channel 2 (Throttle / Forward-Backward)

// --- RC Calibration Constants ---
const int RC_MIN = 1000;    // Full reverse / left (µs)
const int RC_MAX = 2000;    // Full forward / right (µs)
const int RC_CENTER = 1500; // Neutral center (µs)
const int DEADZONE = 40;    // Deadzone (+/- 40µs around center)

// --- Bluetooth Name ---
const String bt_name = "SoccerBot_BT";

// --- Motor Pin Definitions ---
#define LRPWM 14
#define LLPWM 32
#define RRPWM 27
#define RLPWM 26

BluetoothSerial SerialBT;

// --- Watchdog Variables ---
unsigned long lastBtRecvTime = 0;
const unsigned long BT_TIMEOUT_MS = 500; // Stop motors if no BT command for 500ms

// --- Core Motor Functions ---
void stopMotors() {
  analogWrite(LRPWM, 0); analogWrite(LLPWM, 0);
  analogWrite(RRPWM, 0); analogWrite(RLPWM, 0);
}

void moveForward() {
  analogWrite(RRPWM, 128); analogWrite(RLPWM, 0);
  analogWrite(LRPWM, 128); analogWrite(LLPWM, 0);
}

void moveBackward() {
  analogWrite(RRPWM, 0); analogWrite(RLPWM, 128);
  analogWrite(LRPWM, 0); analogWrite(LLPWM, 128);
}

void turnLeft() {
  analogWrite(RRPWM, 128); analogWrite(RLPWM, 0);
  analogWrite(LRPWM, 0); analogWrite(LLPWM, 128);
}

void turnRight() {
  analogWrite(RRPWM, 0); analogWrite(RLPWM, 128);
  analogWrite(LRPWM, 128); analogWrite(RLPWM, 0);
}

// Drives BTS7960 motor drivers proportionally (-255 to 255)
void setMotorOutputs(int leftSpeed, int rightSpeed) {
  leftSpeed = constrain(leftSpeed, -255, 255);
  rightSpeed = constrain(rightSpeed, -255, 255);

  // Left Motor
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

  // Right Motor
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

// Arcade Drive Mixing Helper
void processArcadeDrive(int throttle, int steering) {
  int leftPower = throttle + steering;
  int rightPower = throttle - steering;

  setMotorOutputs(leftPower, rightPower);
}

// --- Execute Bluetooth Discrete Commands ("X:1", "Y:1", "JOY:X,Y") ---
void executeCommand(String cmd) {
  cmd.trim();

  // Handles Joystick Analog Format ("JOY:-86,23")
  if (cmd.startsWith("JOY:")) {
    String data = cmd.substring(4);
    int commaIndex = data.indexOf(',');

    if (commaIndex != -1) {
      int joyX = data.substring(0, commaIndex).toInt();
      int joyY = data.substring(commaIndex + 1).toInt();

      if (abs(joyX) < 5) joyX = 0;
      if (abs(joyY) < 5) joyY = 0;

      int steering = map(joyX, -100, 100, -255, 255);
      int throttle = map(joyY, -100, 100, -255, 255);

      processArcadeDrive(throttle, steering);
      digitalWrite(2, HIGH);
      lastBtRecvTime = millis();
    }
  }
  // Handles Discrete Button Formats
  else if (cmd == "X:1") {
    moveForward();
    digitalWrite(2, HIGH);
    lastBtRecvTime = millis();
  } else if (cmd == "Y:1") {
    moveBackward();
    digitalWrite(2, HIGH);
    lastBtRecvTime = millis();
  } else if (cmd == "A:1") {
    turnLeft();
    digitalWrite(2, HIGH);
    lastBtRecvTime = millis();
  } else if (cmd == "B:1") {
    turnRight();
    digitalWrite(2, HIGH);
    lastBtRecvTime = millis();
  } else {
    stopMotors();
    digitalWrite(2, LOW);
  }
}

// --- Setup ---
void setup() {
  Serial.begin(115200);

  // Initialize Mode Switch Pin (Pull-down prevents floating pin voltage)
  pinMode(modeSwitchPin, INPUT_PULLDOWN);

  // Initialize RC Pins
  pinMode(ch1Pin, INPUT);
  pinMode(ch2Pin, INPUT);

  // Initialize Motor Pins & Onboard LED
  pinMode(LRPWM, OUTPUT); pinMode(LLPWM, OUTPUT);
  pinMode(RRPWM, OUTPUT); pinMode(RLPWM, OUTPUT);
  pinMode(2, OUTPUT);

  stopMotors();

  // Initialize Bluetooth
  SerialBT.begin(bt_name);
  Serial.println("Switched RC / Bluetooth Controller Ready.");
}

// --- Main Loop ---
void loop() {
  int modeState = digitalRead(modeSwitchPin);

  // ==========================================
  // MODE A: RC RECEIVER CONTROL (Switch HIGH)
  // ==========================================
  if (modeState == HIGH) {
    // Read raw RC pulse duration (25ms timeout)
    unsigned long ch1Raw = pulseIn(ch1Pin, HIGH, 25000); // Steering
    unsigned long ch2Raw = pulseIn(ch2Pin, HIGH, 25000); // Throttle

    // RC Fail-Safe: Stop if transmitter disconnects or signal drops
    if (ch1Raw == 0 || ch2Raw == 0) {
      stopMotors();
      digitalWrite(2, LOW);
      return;
    }

    int ch1 = constrain(ch1Raw, RC_MIN, RC_MAX);
    int ch2 = constrain(ch2Raw, RC_MIN, RC_MAX);

    int throttle = 0;
    int steering = 0;

    // Apply Throttle Deadzone & Map to [-255, 255]
    if (abs((int)ch2 - RC_CENTER) > DEADZONE) {
      throttle = map(ch2, RC_MIN, RC_MAX, -255, 255);
    }

    // Apply Steering Deadzone & Map to [-255, 255]
    if (abs((int)ch1 - RC_CENTER) > DEADZONE) {
      steering = map(ch1, RC_MIN, RC_MAX, -255, 255);
    }

    processArcadeDrive(throttle, steering);
    digitalWrite(2, HIGH);
  } 
  
  // ==========================================
  // MODE B: BLUETOOTH CONTROL (Switch LOW)
  // ==========================================
  else {
    bool btPacketReceived = false;

    while (SerialBT.available()) {
      String incomingString = SerialBT.readStringUntil('\n');
      executeCommand(incomingString);
      btPacketReceived = true;
    }

    // BT Fail-Safe: Stop if no signal received within timeout window
    if (!btPacketReceived && (millis() - lastBtRecvTime > BT_TIMEOUT_MS)) {
      stopMotors();
      digitalWrite(2, LOW);
    }
  }

  delay(10);
}