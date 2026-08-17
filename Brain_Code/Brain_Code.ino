#include <WiFi.h>
#include <WiFiUdp.h>

// --- Wi-Fi Credentials ---
#define ssid "SoccerBot_UDP"
#define password "password123"

// --- Motor Pin Definitions ---
#define motorLeftFwd 26
#define motorLeftBwd 27
#define motorRightFwd 14
#define motorRightBwd 12

// --- UDP Setup ---
WiFiUDP udp;
const unsigned int localPort = 4210; // Port to listen on
char incomingPacket[255];            // Buffer for incoming packets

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

void setup() {
  Serial.begin(115200);

  pinMode(motorLeftFwd, OUTPUT); pinMode(motorLeftBwd, OUTPUT);
  pinMode(motorRightFwd, OUTPUT); pinMode(motorRightBwd, OUTPUT);
  stopMotors();

  // 1. Start Wi-Fi Access Point
  Serial.println("Starting AP...");
  WiFi.softAP(ssid, password);
  Serial.print("AP IP address: ");
  Serial.println(WiFi.softAPIP()); // Default is 192.168.4.1

  // 2. Start listening on UDP port
  udp.begin(localPort);
  Serial.printf("Now listening on UDP port %d\n", localPort);
}

void loop() {
  // Check if a UDP packet has been received
  int packetSize = udp.parsePacket();
  
  if (packetSize) {
    // Read the packet into the buffer
    int len = udp.read(incomingPacket, 255);
    if (len > 0) {
      incomingPacket[len] = 0; // Null-terminate the string
    }
    
    // Grab the first character of the packet
    char cmd = incomingPacket[0];
    
    // Execute command based on the character received
    switch (cmd) {
      case 'F': moveForward(); break;
      case 'B': moveBackward(); break;
      case 'L': turnLeft(); break;
      case 'R': turnRight(); break;
      case 'S': stopMotors(); break;
    }
  }
}