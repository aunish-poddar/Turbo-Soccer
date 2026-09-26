#include "BluetoothSerial.h"
#include "functions.h"

// Check if Bluetooth Classic is enabled on the ESP32
#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please enable it in tools/menuconfig.
#endif

BluetoothSerial SerialBT;

// --- Motor Pin Definitions (BTS7960 R_PWM / L_PWM) ---
const int LRPWM = 14;
const int LLPWM = 32;
const int RRPWM = 27;
const int RLPWM = 26;

// --- Safety Fail-safe Variables ---
unsigned long lastRecvTime = 0;
const unsigned long BT_TIMEOUT_MS = 500; // Stop motors if no data received for 500ms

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