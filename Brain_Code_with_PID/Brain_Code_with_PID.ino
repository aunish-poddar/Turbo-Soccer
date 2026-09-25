// #include <Arduino.h>

// --- Motor Pins (BTS7960 / L298N) ---
#define motorLeftFwd 14
#define motorLeftBwd 32
#define motorRightFwd 27
#define motorRightBwd 26

// --- Encoder Pins ---
#define encoderLeftPin 34
#define encoderRightPin 35

// --- Encoder Pulse Counters ---
volatile long leftEncoderTicks = 0;
volatile long rightEncoderTicks = 0;

// Interrupt Service Routines (ISRs) for pulse counting
void IRAM_ATTR leftEncoderISR() { leftEncoderTicks++; }
void IRAM_ATTR rightEncoderISR() { rightEncoderTicks++; }

// --- PID Tuning Parameters ---
// Adjust these constants during physical testing
float Kp = 1.5;
float Ki = 0.2;
float Kd = 0.05;

// --- PID State Variables ---
float leftError = 0, leftPrevError = 0, leftIntegral = 0;
float rightError = 0, rightPrevError = 0, rightIntegral = 0;

// Timing Control
unsigned long lastPIDTime = 0;
const int SAMPLE_TIME_MS = 50; // Run PID loop every 50ms (20Hz)

// Target Speeds in Ticks per 50ms interval
int targetLeftSpeed = 0;  
int targetRightSpeed = 0; 

// --- Low-Level Motor Driver Control ---
void setMotorOutputs(int leftPWM, int rightPWM) {
  // Left Motor Direction & Speed
  if (leftPWM > 0) {
    analogWrite(motorLeftFwd, constrain(leftPWM, 0, 255));
    analogWrite(motorLeftBwd, 0);
  } else if (leftPWM < 0) {
    analogWrite(motorLeftFwd, 0);
    analogWrite(motorLeftBwd, constrain(abs(leftPWM), 0, 255));
  } else {
    analogWrite(motorLeftFwd, 0);
    analogWrite(motorLeftBwd, 0);
  }

  // Right Motor Direction & Speed
  if (rightPWM > 0) {
    analogWrite(motorRightFwd, constrain(rightPWM, 0, 255));
    analogWrite(motorRightBwd, 0);
  } else if (rightPWM < 0) {
    analogWrite(motorRightFwd, 0);
    analogWrite(motorRightBwd, constrain(abs(rightPWM), 0, 255));
  } else {
    analogWrite(motorRightFwd, 0);
    analogWrite(motorRightBwd, 0);
  }
}

// --- Compute PID Calculation ---
void computePID() {
  unsigned long now = millis();
  float dt = (now - lastPIDTime) / 1000.0; // Delta time in seconds

  if (now - lastPIDTime >= SAMPLE_TIME_MS) {
    // 1. Read current speeds (Ticks measured in the last interval)
    noInterrupts();
    long currentLeftTicks = leftEncoderTicks;
    long currentRightTicks = rightEncoderTicks;
    leftEncoderTicks = 0;  // Reset counters for next sample
    rightEncoderTicks = 0;
    interrupts();

    // 2. Compute Errors
    leftError = targetLeftSpeed - currentLeftTicks;
    rightError = targetRightSpeed - currentRightTicks;

    // 3. Proportional, Integral, Derivative Terms
    leftIntegral += leftError * dt;
    float leftDerivative = (leftError - leftPrevError) / dt;

    rightIntegral += rightError * dt;
    float rightDerivative = (rightError - rightPrevError) / dt;

    // Anti-windup clamping for Integral term
    leftIntegral = constrain(leftIntegral, -100, 100);
    rightIntegral = constrain(rightIntegral, -100, 100);

    // 4. Calculate PID Output Signal
    int leftOutput = (Kp * leftError) + (Ki * leftIntegral) + (Kd * leftDerivative);
    int rightOutput = (Kp * rightError) + (Ki * rightIntegral) + (Kd * rightDerivative);

    // 5. Update Motor Drivers
    setMotorOutputs(leftOutput, rightOutput);

    // Save previous error states
    leftPrevError = leftError;
    rightPrevError = rightError;
    lastPIDTime = now;
  }
}

void setup() {
  Serial.begin(115200);

  // Setup motor output pins
  pinMode(motorLeftFwd, OUTPUT);
  pinMode(motorLeftBwd, OUTPUT);
  pinMode(motorRightFwd, OUTPUT);
  pinMode(motorRightBwd, OUTPUT);

  // Setup encoder interrupts
  pinMode(encoderLeftPin, INPUT_PULLUP);
  pinMode(encoderRightPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(encoderLeftPin), leftEncoderISR, RISING);
  attachInterrupt(digitalPinToInterrupt(encoderRightPin), rightEncoderISR, RISING);

  // Example Command: Set both motors to a target speed of 40 ticks/interval (~straight line)
  targetLeftSpeed = 40;
  targetRightSpeed = 40;
}

void loop() {
  // Continuously execute closed-loop PID control
  computePID();
}