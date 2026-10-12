#include "BluetoothSerial.h"
#include "BTS7960.h"

// --- Safety Check for Bluetooth ---
#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please update your ESP32 Arduino Core.
#endif

// --- Mode Switch Pin ---
const int modeSwitchPin = 23; // HIGH = RC Receiver Mode | LOW = Bluetooth Mode

// Motor Pins are defined with class motorDrive in setup().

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

// --- LED for Receiving Signal ---
const int LED_PIN = 2; // GPIO 2 for built in LED

BluetoothSerial SerialBT;

motorDrive leftMotor;
motorDrive rightMotor;

// --- Watchdog Variables ---
unsigned long lastBtRecvTime = 0;
const unsigned long BT_TIMEOUT_MS = 10000; // Stop motors if no BT command for 10000ms

// BTS7960 Motor Driver Related functions are transfered to separate header file.

// Arcade Drive Mixing Helper
void processArcadeDrive(int throttle, int steering)
{
  int leftPower = throttle + steering;
  int rightPower = throttle - steering;

  leftMotor.setMotorOutput(leftPower);   // Giving Power Input for Left Motor
  rightMotor.setMotorOutput(rightPower); // Giving Power Input for Right Motor
}

// --- Execute Bluetooth Commands ---
void executeCommand(String cmd)
{
  cmd.trim();

  // Handles Joystick Analog Format ("JOY:-86,23")
  if (cmd.startsWith("JOY:"))
  {
    String data = cmd.substring(4);
    int commaIndex = data.indexOf(',');

    if (commaIndex != -1)
    {
      int joyX = data.substring(0, commaIndex).toInt();
      int joyY = data.substring(commaIndex + 1).toInt();

      if (abs(joyX) < 5)
        joyX = 0;
      if (abs(joyY) < 5)
        joyY = 0;

      int steering = map(joyX, -100, 100, -255, 255);
      int throttle = map(-joyY, -100, 100, -255, 255); // Mobile Application is giving inverted value.

      processArcadeDrive(throttle, steering);
      digitalWrite(LED_PIN, HIGH);
      lastBtRecvTime = millis();
    }
  }
  // Handles Discrete Button Formats
  else if (cmd == "X:1")
  {
    processArcadeDrive(255, 0); // Move Forward
    digitalWrite(LED_PIN, HIGH);
    lastBtRecvTime = millis();
  }
  else if (cmd == "Y:1")
  {
    processArcadeDrive(-255, 0); // Move Backward
    digitalWrite(LED_PIN, HIGH);
    lastBtRecvTime = millis();
  }
  else if (cmd == "A:1")
  {
    processArcadeDrive(0, -255); // Turn Left
    digitalWrite(LED_PIN, HIGH);
    lastBtRecvTime = millis();
  }
  else if (cmd == "B:1")
  {
    processArcadeDrive(0, 255); // Turn Right
    digitalWrite(LED_PIN, HIGH);
    lastBtRecvTime = millis();
  }
  else
  {
    processArcadeDrive(0, 0); // Stop Motors
    digitalWrite(LED_PIN, LOW);
  }
}

void setup()
{
  Serial.begin(115200);

  pinMode(modeSwitchPin, INPUT_PULLDOWN);

  pinMode(ch1Pin, INPUT);
  pinMode(ch2Pin, INPUT);

  // --- Motor Pins Assignment ---
  leftMotor.assignPIN(16,17);  // Left Motor RPWM,LPWM
  rightMotor.assignPIN(25,32); // Right Motor RPWM,LPWM
  
  pinMode(LED_PIN, OUTPUT); // LED for Signal Receiving

  processArcadeDrive(0, 0); // Stop Motors by giving throttle and steering 0.

  SerialBT.begin(bt_name);
}

void loop()
{
  int modeState = digitalRead(modeSwitchPin);

  // MODE A: RC RECEIVER CONTROL (Switch HIGH)
  if (modeState == HIGH)
  {
    Serial.println("Switched to RC");
    Serial.println("Ready");
    unsigned long ch1Raw = pulseIn(ch1Pin, HIGH, 25000);
    unsigned long ch2Raw = pulseIn(ch2Pin, HIGH, 25000);

    if (ch1Raw == 0 || ch2Raw == 0)
    {
      processArcadeDrive(0, 0); // Stop Motors by giving throttle and steering 0.
      digitalWrite(LED_PIN, LOW);
      return;
    }

    int ch1 = constrain(ch1Raw, RC_MIN, RC_MAX);
    int ch2 = constrain(ch2Raw, RC_MIN, RC_MAX);

    int throttle = 0;
    int steering = 0;

    if (abs((int)ch2 - RC_CENTER) > DEADZONE)
    {
      throttle = map(ch2, RC_MIN, RC_MAX, -255, 255);
    }

    if (abs((int)ch1 - RC_CENTER) > DEADZONE)
    {
      steering = map(ch1, RC_MIN, RC_MAX, -255, 255);
    }

    processArcadeDrive(throttle, steering);
    digitalWrite(LED_PIN, HIGH);
  }

  // MODE B: BLUETOOTH CONTROL (Switch LOW)
  else
  {
    Serial.println("Switched to Bluetooth");
    Serial.println("Ready");
    bool btPacketReceived = false;

    while (SerialBT.available())
    {
      String incomingString = SerialBT.readStringUntil('\n');
      executeCommand(incomingString);
      Serial.print(" Incoming String: ");
      Serial.println(incomingString);
      btPacketReceived = true;
    }

    if (!btPacketReceived && (millis() - lastBtRecvTime > BT_TIMEOUT_MS))
    {
      processArcadeDrive(0, 0); // Find out time sensitivity. If it's high, then change to stopMotor().
      digitalWrite(LED_PIN, LOW);
    }
  }

  delay(10);
}