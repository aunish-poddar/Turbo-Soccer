#include "BluetoothSerial.h"
#include "BTS7960.h"
#include <IBusBM.h>

// --- Safety Check for Bluetooth ---
#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please update your ESP32 Arduino Core.
#endif

BluetoothSerial SerialBT;

// --- Mode Switch Pin ---
const int modeSwitchPin = 32; // HIGH = RC Receiver Mode (i-BUS) | LOW = Bluetooth Mode

// --- Motor Pins Assignment ---
motorDrive leftMotor(19, 21);  // Left Motor RPWM, LPWM
motorDrive rightMotor(16, 17); // Right Motor RPWM, LPWM

// --- i-BUS Object & Pin ---
IBusBM IBus;
const int IBUS_RX_PIN = 26; // Connect i-BUS signal wire from receiver here (GPIO 17 is saved for motor!)

// --- RC Calibration Constants ---
const int RC_MIN = 1000;    // Full reverse / left (µs)
const int RC_MAX = 2000;    // Full forward / right (µs)
const int RC_CENTER = 1500; // Neutral center (µs)
const int DEADZONE = 40;    // Deadzone (+/- 40µs around center)

// --- Bluetooth Name ---
const String bt_name = "SoccerBot_BT";

// --- LED for Receiving Signal ---
const int LED_PIN = 2; // GPIO 2 for built-in LED

// --- Watchdog Variables ---
unsigned long lastBtRecvTime = 0;
const unsigned long BT_TIMEOUT_MS = 10000; // Stop motors if no BT command for 10000ms
unsigned long lastDebugPrint = 0;

// Arcade Drive Mixing Helper
void processArcadeDrive(int throttle, int steering)
{
  int leftPower = throttle + steering;
  int rightPower = throttle - steering;

  leftMotor.setMotorOutput(leftPower);
  rightMotor.setMotorOutput(rightPower);
}

// --- Execute Bluetooth Commands ---
void executeCommand(String cmd)
{
  cmd.trim();

  if (cmd.startsWith("JOY:"))
  {
    String data = cmd.substring(4);
    int commaIndex = data.indexOf(',');

    if (commaIndex != -1)
    {
      int joyX = data.substring(0, commaIndex).toInt();
      int joyY = data.substring(commaIndex + 1).toInt();

      // if (abs(joyX) < 5) joyX = 0;
      if (joyX > 5 || joyX < -5)
        joyX = 0;
      // if (abs(joyY) < 5) joyY = 0;
      if (joyY > 5 || joyY < -5)
        joyY = 0;

      int steering = map(joyX, -100, 100, -255, 255);
      int throttle = map(-joyY, -100, 100, -255, 255);

      processArcadeDrive(throttle, steering);
      digitalWrite(LED_PIN, (steering == 0 && throttle == 0) ? LOW : HIGH);
      lastBtRecvTime = millis();
    }
  }
  else if (cmd == "X:1")
  {
    processArcadeDrive(255, 0);
    digitalWrite(LED_PIN, HIGH);
    lastBtRecvTime = millis();
  }
  else if (cmd == "Y:1")
  {
    processArcadeDrive(-255, 0);
    digitalWrite(LED_PIN, HIGH);
    lastBtRecvTime = millis();
  }
  else if (cmd == "A:1")
  {
    processArcadeDrive(0, -255);
    digitalWrite(LED_PIN, HIGH);
    lastBtRecvTime = millis();
  }
  else if (cmd == "B:1")
  {
    processArcadeDrive(0, 255);
    digitalWrite(LED_PIN, HIGH);
    lastBtRecvTime = millis();
  }
  else
  {
    processArcadeDrive(0, 0);
    digitalWrite(LED_PIN, LOW);
  }
}

void setup()
{
  Serial.begin(115200);

  pinMode(modeSwitchPin, INPUT_PULLDOWN);

  // --- Motor Pins Assignment ---
  // leftMotor.assignPIN(16, 17);  // Left Motor RPWM, LPWM (GPIO 17 is safe now!)
  // rightMotor.assignPIN(25, 32); // Right Motor RPWM, LPWM

  pinMode(LED_PIN, OUTPUT);

  processArcadeDrive(0, 0);

  // Initialize Serial2 for i-BUS (RX on 18, TX disabled with -1)
  Serial2.begin(115200, SERIAL_8N1, IBUS_RX_PIN, -1);
  IBus.begin(Serial2, IBUSBM_NOTIMER);

  SerialBT.begin(bt_name);
  Serial.println("SoccerBot Initialized with i-BUS & Bluetooth!");
}

void loop()
{
  int modeState = digitalRead(modeSwitchPin);

  // MODE A: RC RECEIVER CONTROL VIA i-BUS (Switch HIGH)
  if (modeState == HIGH)
  {
    // You MUST call IBus.loop() frequently so it can parse incoming serial bytes
    IBus.loop();
    // Read channel 0 (Steering), channel 1 (Throttle) and channel 5 (Multiplier Switch) from i-BUS stream
    int ch1 = IBus.readChannel(0);        // Steering
    int ch2 = IBus.readChannel(1);        // Throttle
    int multiplier = IBus.readChannel(6); // Multiplier
    multiplier = map(multiplier, RC_MIN, RC_MAX, 50, 150);

    // Failsafe: if signal drops or receiver powers off, values drop below 900
    if (ch1 < 900 || ch2 < 900)
    {
      processArcadeDrive(0, 0);
      digitalWrite(LED_PIN, LOW);
      if (millis() - lastDebugPrint > 500)
      {
        lastDebugPrint = millis();
        Serial.printf("No i-BUS signal (ch1=%d ch2=%d)\n", ch1, ch2);
      }
      delay(5);
      return;
    }

    int throttle = 0;
    int steering = 0;

    if (abs(ch2 - RC_CENTER) > DEADZONE)
    {
      throttle = map(ch2, RC_MIN, RC_MAX, -255, 255);
    }

    if (abs(ch1 - RC_CENTER) > DEADZONE)
    {
      steering = map(ch1, RC_MIN, RC_MAX, -255, 255);
    }

    steering = constrain(steering * multiplier / 100, -255, 255);
    throttle = constrain(throttle * multiplier / 100, -255, 255);

    if (millis() - lastDebugPrint > 200)
    {
      lastDebugPrint = millis();
      Serial.printf("Throttle: %d  Steering: %d  Multiplier: %d\n", throttle, steering, multiplier);
    }

    processArcadeDrive(throttle, steering);
    digitalWrite(LED_PIN, HIGH);
  }

  // MODE B: BLUETOOTH CONTROL (Switch LOW)
  else
  {
    if (!btStarted)
    {
      SerialBT.begin(bt_name);
      SerialBT.setTimeout(20);
      btStarted = true;
      Serial.println("Bluetooth started");
    }
    
    bool btPacketReceived = false;

    while (SerialBT.available())
    {
      String incomingString = SerialBT.readStringUntil('\n');
      executeCommand(incomingString);
      Serial.println(incomingString);
      btPacketReceived = true;
    }

    if (!btPacketReceived && (millis() - lastBtRecvTime > BT_TIMEOUT_MS))
    {
      processArcadeDrive(0, 0);
      digitalWrite(LED_PIN, LOW);
    }
  }

  delay(5); // Fast loop time for i-BUS
}