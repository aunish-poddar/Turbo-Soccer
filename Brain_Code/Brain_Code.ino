#include "BTS7960.h"
#include <IBusBM.h>

// --- Motor Drive Object & Pins Assignment ---
const int left_RPWM = 19;
const int left_LPWM = 21;
const int right_RPWM = 17;
const int right_LPWM = 26;

motorDrive leftMotor(left_RPWM, left_LPWM); // Left Motor RPWM, LPWM
motorDrive rightMotor(right_RPWM, right_LPWM); // Right Motor RPWM, LPWM

// --- i-BUS Object & Pin ---
IBusBM IBus;
const int IBUS_RX_PIN = 16; // Connect i-BUS signal wire from receiver here (GPIO 17 is saved for motor!)

// --- RC Calibration Constants ---
const int RC_MIN = 1000;    // Full reverse / left (µs)
const int RC_MAX = 2000;    // Full forward / right (µs)
const int RC_CENTER = 1500; // Neutral center (µs)
const int DEADZONE = 40;    // Deadzone (+/- 40µs around center)

// --- LED for Receiving Signal ---
const int LED_PIN = 2; // GPIO 2 for built-in LED

// --- Watchdog Variables ---
unsigned long lastDebugPrint = 0;

// Arcade Drive Mixing Helper
void processArcadeDrive(int throttle, int steering)
{
  int leftPower = throttle + steering;
  int rightPower = throttle - steering;

  leftMotor.setMotorOutput(leftPower);
  rightMotor.setMotorOutput(rightPower);
}

void setup()
{
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  leftMotor.begin();  
  rightMotor.begin(); 

  processArcadeDrive(0, 0);

  // Initialize Serial2 for i-BUS (RX on 18, TX disabled with -1)
  // Serial2.begin(115200, SERIAL_8N1, IBUS_RX_PIN, -1);
  IBus.begin(Serial2, IBUSBM_NOTIMER, IBUS_RX_PIN, 22);

  Serial.println("SoccerBot Initialized with i-BUS & Bluetooth!");
}

void loop()
{
  // You MUST call IBus.loop() frequently so it can parse incoming serial bytes
  IBus.loop();
  // Read channel 0 (Steering), channel 1 (Throttle) and channel 5 (Multiplier Switch) from i-BUS stream
  int ch1 = IBus.readChannel(0);        // Steering
  int ch2 = IBus.readChannel(1);        // Throttle
  int multiplier = IBus.readChannel(2); // Multiplier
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

  delay(5); // Fast loop time for i-BUS
}