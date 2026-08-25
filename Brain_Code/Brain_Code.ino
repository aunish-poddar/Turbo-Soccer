#include <WiFi.h>
#include <WiFiUdp.h>
#include "BluetoothSerial.h"

// --- Safety Check for Bluetooth ---
#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please update your ESP32 Arduino Core.
#endif

// --- Network & Bluetooth Credentials ---
const char* ssid = "SoccerBot_UDP";
const char* password = "password123";
const String bt_name = "SoccerBot_BT";

// --- Motor Pin Definitions ---
#define motorLeftFwd 26
#define motorLeftBwd 27
#define motorRightFwd 14
#define motorRightBwd 12

// --- UDP & Bluetooth Objects ---
WiFiUDP udp;
const unsigned int localPort = 4210; // Port to listen on
char incomingPacket[255];            // Buffer for UDP packets

BluetoothSerial SerialBT;

// --- Motor Control Functions ---
void stopMotors() {
  digitalWrite(motorLeftFwd, LOW); digitalWrite(motorLeftBwd, LOW);
  digitalWrite(motorRightFwd, LOW); digitalWrite(motorRightBwd, LOW);
}
void moveForward() {
  digitalWrite(motorLeftFwd, HIGH); digitalWrite(motorLeftBwd, LOW);
  digitalWrite(motorRightFwd, HIGH); digitalWrite(motorRightBwd, LOW);
}
void moveBackward() {
  digitalWrite(motorLeftFwd, LOW); digitalWrite(motorLeftBwd, HIGH);
  digitalWrite(motorRightFwd, LOW); digitalWrite(motorRightBwd, HIGH);
}
void turnLeft() {
  digitalWrite(motorLeftFwd, LOW); digitalWrite(motorLeftBwd, HIGH);
  digitalWrite(motorRightFwd, HIGH); digitalWrite(motorRightBwd, LOW);
}
void turnRight() {
  digitalWrite(motorLeftFwd, HIGH); digitalWrite(motorLeftBwd, LOW);
  digitalWrite(motorRightFwd, LOW); digitalWrite(motorRightBwd, HIGH);
}

// --- Unified Command Execution ---
void executeCommand(char cmd) {
  switch (cmd) {
    case 'F': moveForward(); break;
    case 'B': moveBackward(); break;
    case 'L': turnLeft(); break;
    case 'R': turnRight(); break;
    case 'S': stopMotors(); break;
  }
}

// --- Setup ---
void setup() {
  Serial.begin(115200);

  // Initialize motor pins
  pinMode(motorLeftFwd, OUTPUT); pinMode(motorLeftBwd, OUTPUT);
  pinMode(motorRightFwd, OUTPUT); pinMode(motorRightBwd, OUTPUT);
  stopMotors();

  // 1. Start Wi-Fi Access Point
  WiFi.softAP(ssid, password);
  Serial.print("Wi-Fi UDP Ready. IP Address: ");
  Serial.println(WiFi.softAPIP()); // Default: 192.168.4.1

  // 2. Start UDP Server
  udp.begin(localPort);
  Serial.printf("Now listening on UDP port %d\n", localPort);

  // 3. Start Bluetooth
  SerialBT.begin(bt_name);
  Serial.println("Bluetooth Ready. Pair with 'SoccerBot_BT'.");
}

// --- Main Loop ---
void loop() {
  // 1. Check for incoming UDP packets (Wi-Fi)
  int packetSize = udp.parsePacket();
  if (packetSize) {
    // Read the packet into the buffer
    int len = udp.read(incomingPacket, 255);
    if (len > 0) {
      executeCommand(incomingPacket[0]); // Execute the first character
    }
  }

  // 2. Check for incoming Bluetooth characters
  if (SerialBT.available()) {
    char incomingChar = SerialBT.read();
    executeCommand(incomingChar);
  }
}