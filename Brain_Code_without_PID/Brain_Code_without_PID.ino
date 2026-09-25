// --- Input Pins from RC Receiver ---
const int ch1Pin = 18; // Channel 1 (Steering / Turning)
const int ch2Pin = 19; // Channel 2 (Throttle / Forward-Backward)

// --- Motor Pin Definitions ---
#define motorLeftFwd 14
#define motorLeftBwd 32
#define motorRightFwd 27
#define motorRightBwd 26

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

  // Set RC receiver channels as digital inputs
  pinMode(ch1Pin, INPUT);
  pinMode(ch2Pin, INPUT);

  // Initialize motor pins
  pinMode(motorLeftFwd, OUTPUT); 
  pinMode(motorLeftBwd, OUTPUT);
  pinMode(motorRightFwd, OUTPUT); 
  pinMode(motorRightBwd, OUTPUT);

  stopMotors();
  Serial.println("PWM Receiver initialized.");
}

void loop() {
  // Read pulse duration in microseconds (Timeout after 25,000 µs / 25 ms)
  unsigned long ch1 = pulseIn(ch1Pin, HIGH, 25000); 
  unsigned long ch2 = pulseIn(ch2Pin, HIGH, 25000); 

  // Fail-safe: If transmitter is off or signal lost, pulseIn returns 0
  if (ch1 == 0 || ch2 == 0) {
    stopMotors();
    return;
  }

  // Check values: Center is ~1500us. Deadzone set between 1400us and 1600us.
  if (ch2 > 1600) {
    moveForward();
  } else if (ch2 < 1400 && ch2 > 800) {
    moveBackward();
  } else if (ch1 > 1600) {
    turnRight();
  } else if (ch1 < 1400 && ch1 > 800) {
    turnLeft();
  } else {
    stopMotors();
  }

  delay(10);
}