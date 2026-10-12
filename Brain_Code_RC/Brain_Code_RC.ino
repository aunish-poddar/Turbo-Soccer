// --- Input Pins from RC Receiver ---
const int ch1Pin = 18; // Channel 1 (Steering / Turning)
const int ch2Pin = 19; // Channel 2 (Throttle / Forward-Backward)

// --- Motor Pin Definitions (BTS7960 R_PWM / L_PWM) ---
#define motorLeftFwd 14
#define motorLeftBwd 32
#define motorRightFwd 27
#define motorRightBwd 26

// --- RC Receiver Calibration Constants ---
const int RC_MIN = 1000;      // Full reverse / left pulse width (µs)
const int RC_MAX = 2000;      // Full forward / right pulse width (µs)
const int RC_CENTER = 1500;   // Neutral stick center pulse width (µs)
const int DEADZONE = 40;      // Deadzone threshold (+/- 40µs around center)

void stopMotors() {
  analogWrite(motorLeftFwd, 0);
  analogWrite(motorLeftBwd, 0);
  analogWrite(motorRightFwd, 0);
  analogWrite(motorRightBwd, 0);
}

// Drives individual motor drivers using PWM signal values ranging from -255 to 255
void setMotorOutputs(int leftSpeed, int rightSpeed) {
  // Constrain outputs to safe 8-bit PWM resolution limits
  leftSpeed = constrain(leftSpeed, -255, 255);
  rightSpeed = constrain(rightSpeed, -255, 255);

  // --- Left BTS7960 Output ---
  if (leftSpeed > 0) {
    analogWrite(motorLeftFwd, leftSpeed);
    analogWrite(motorLeftBwd, 0);
  } else if (leftSpeed < 0) {
    analogWrite(motorLeftFwd, 0);
    analogWrite(motorLeftBwd, abs(leftSpeed));
  } else {
    analogWrite(motorLeftFwd, 0);
    analogWrite(motorLeftBwd, 0);
  }

  // --- Right BTS7960 Output ---
  if (rightSpeed > 0) {
    analogWrite(motorRightFwd, rightSpeed);
    analogWrite(motorRightBwd, 0);
  } else if (rightSpeed < 0) {
    analogWrite(motorRightFwd, 0);
    analogWrite(motorRightBwd, abs(rightSpeed));
  } else {
    analogWrite(motorRightFwd, 0);
    analogWrite(motorRightBwd, 0);
  }
}

void setup() {
  Serial.begin(115200);

  // Set RC receiver channels as digital inputs
  pinMode(ch1Pin, INPUT);
  pinMode(ch2Pin, INPUT);

  // Initialize motor PWM pins
  pinMode(motorLeftFwd, OUTPUT);
  pinMode(motorLeftBwd, OUTPUT);
  pinMode(motorRightFwd, OUTPUT);
  pinMode(motorRightBwd, OUTPUT);

  stopMotors();
  Serial.println("BTS7960 Proportional RC Drive Initialized.");
}

void loop() {
  // Read raw pulse duration in microseconds (Timeout after 25,000 µs / 25 ms)
  unsigned long ch1Raw = pulseIn(ch1Pin, HIGH, 25000); // Steering
  unsigned long ch2Raw = pulseIn(ch2Pin, HIGH, 25000); // Throttle

  // Fail-safe: If transmitter drops connection or loses signal, stop motors
  if (ch1Raw == 0 || ch2Raw == 0) {
    stopMotors();
    return;
  }

  // Clamp pulse values to defined limits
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

  // Arcade Drive Mixing Logic
  int leftPower = throttle + steering;
  int rightPower = throttle - steering;
  Serial.print("Left PWM: ");
  Serial.print(leftPower);
  Serial.print("   Right PWM: ");
  Serial.println(rightPower);

  // Dispatch calculated PWM signals to BTS7960 drivers
  setMotorOutputs(leftPower, rightPower);

  delay(10);
}