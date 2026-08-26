//#include <WiFi.h>
//#include <WiFiUdp.h>
#include "BluetoothSerial.h"


// --- Safety Check for Bluetooth ---
#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please update your ESP32 Arduino Core.
#endif

// --- Network & Bluetooth Credentials ---
//const char* ssid = "SoccerBot_UDP";
//const char* password = "password123";
const String bt_name = "SoccerBot_BT";

// --- Motor Pin Definitions ---
#define motorLeftFwd 14
#define motorLeftBwd 32
#define motorRightFwd 27
#define motorRightBwd 26

// --- UDP & Bluetooth Objects ---
//WiFiUDP udp;
//const unsigned int localPort = 4210; // Port to listen on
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
void executeCommand(String cmd) {
  if (cmd=="X:1"){
    moveForward();
    digitalWrite(2,HIGH);
  }

  else if (cmd=="Y:1"){
    moveBackward();
    digitalWrite(2,HIGH);
  }
  
  else if (cmd=="A:1"){
    turnLeft();
    digitalWrite(2,HIGH);
  }

  else if (cmd=="B:1"){
    turnRight();
    digitalWrite(2,HIGH);
  }

  else {
    stopMotors();
    digitalWrite(2,LOW);
  }

  /*
  switch (cmd) {
    case "X:1":  break;
    case "Y:1": ; break;
    case "A:1": turnLeft(); break;
    case "B:1": turnRight(); break;
    case "X:0" && "Y:0" && "A:0" && "B:0": stopMotors(); break;
  }
  */
}

// --- Setup ---
void setup() {
  Serial.begin(115200);

  // Initialize motor pins
  pinMode(motorLeftFwd, OUTPUT); pinMode(motorLeftBwd, OUTPUT);
  pinMode(motorRightFwd, OUTPUT); pinMode(motorRightBwd, OUTPUT);
  pinMode(2,OUTPUT);
  stopMotors();
  /*
  // 1. Start Wi-Fi Access Point
  WiFi.softAP(ssid, password);
  Serial.print("Wi-Fi UDP Ready. IP Address: ");
  Serial.println(WiFi.softAPIP()); // Default: 192.168.4.1

  // 2. Start UDP Server
  udp.begin(localPort);
  Serial.printf("Now listening on UDP port %d\n", localPort);
  */
  // 3. Start Bluetooth
  SerialBT.begin(bt_name);
  Serial.println("Bluetooth Ready. Pair with 'SoccerBot_BT'.");
}

// --- Main Loop ---
void loop() {
  // 1. Check for incoming UDP packets (Wi-Fi)
  /*int packetSize = udp.parsePacket();
  if (packetSize) {
    // Read the packet into the buffer
    int len = udp.read(incomingPacket, 255);
    if (len > 0) {
      executeCommand(incomingPacket[0]); // Execute the first character
    }
  }
  */
  // 2. Check for incoming Bluetooth characters
  if (SerialBT.available()) {
    // Read the whole string until the app sends a newline character
    String incomingString = SerialBT.readStringUntil('\n'); 
    incomingString.trim(); // Removes the invisible \r or \n characters

    Serial.print("Received full command: ");
    Serial.println(incomingString);
    executeCommand(incomingString);
  }
}