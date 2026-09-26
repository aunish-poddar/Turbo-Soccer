#include "BluetoothSerial.h"

// Check if Bluetooth Classic is enabled on the ESP32
#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please enable it in tools/menuconfig.
#endif

BluetoothSerial SerialBT;

// --- Motor Pin Definitions (BTS7960 R_PWM / L_PWM) ---
#define LRPWM 14
#define LLPWM 32
#define RRPWM 27
#define RLPWM 26

// --- Safety Fail-safe Variables ---
unsigned long lastRecvTime = 0;
const unsigned long BT_TIMEOUT_MS = 500; // Stop motors if no data received for 500ms

void stopMotors() {
  analogWrite(LRPWM, 0);
  analogWrite(LLPWM, 0);
  analogWrite(RRPWM, 0);
  analogWrite(RLPWM, 0);
}

// Drives BTS7960 drivers using PWM values from -255 to 255
void setMotorOutputs(int leftSpeed, int rightSpeed) {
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

// Convert incoming Joystick X,Y coordinates (-100 to 100) into Arcade Drive motor powers
void processJoystickData(int joyX, int joyY) {
  // Apply a small deadzone to prevent crawling when stick is near center
  if (abs(joyX) < 5) joyX = 0;
  if (abs(joyY) < 5) joyY = 0;

  // Map joystick inputs (-100 to 100) to PWM duty cycle (-255 to 255)
  int steering = map(joyX, -100, 100, -255, 255);
  int throttle = map(joyY, -100, 100, -255, 255);

  // Arcade Drive Mixing
  int leftPower = throttle + steering;
  int rightPower = throttle - steering;

  // Send power levels to BTS7960 drivers
  setMotorOutputs(leftPower, rightPower);
}

// Parse string formats like "JOY:-86,23"
void parseCommand(String cmd) {
  cmd.trim(); // Remove trailing newline (\n) or carriage return (\r)

  if (cmd.startsWith("JOY:")) {
    String data = cmd.substring(4); // Extract string after "JOY:" (e.g. "-86,23")
    int commaIndex = data.indexOf(',');

    if (commaIndex != -1) {
      int joyX = data.substring(0, commaIndex).toInt();
      int joyY = data.substring(commaIndex + 1).toInt();

      // Process movement and refresh connection timer
      processJoystickData(joyX, joyY);
      lastRecvTime = millis();
    }
  }
}

void setup() {
  Serial.begin(115200);

  // Initialize Bluetooth Classic with a broadcast name
  SerialBT.begin("SoccerBot_BT");
  Serial.println("Bluetooth initialized! Pair your phone with 'SoccerBot_BT'.");

  // Initialize Motor Pins
  pinMode(LRPWM, OUTPUT);
  pinMode(LLPWM, OUTPUT);
  pinMode(RRPWM, OUTPUT);
  pinMode(RLPWM, OUTPUT);

  stopMotors();
}

void loop() {
  // Read incoming serial stream from mobile app over Bluetooth
  while (SerialBT.available()) {
    String incomingLine = SerialBT.readStringUntil('\n');
    Serial.print("Received full command: ");
    Serial.println(incomingLine);
    parseCommand(incomingLine);
  }

  // Connection Fail-safe: automatically stop if the phone disconnects or goes out of range
  if (millis() - lastRecvTime > BT_TIMEOUT_MS) {
    stopMotors();
  }

  delay(10);
}