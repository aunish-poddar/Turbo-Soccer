// Define ESP32 Pin Connections
const int right_RPWM_PIN = 17;
const int right_LPWM_PIN = 26;
const int left_RPWM_PIN = 19;
const int left_LPWM_PIN = 21;
// const int R_EN_PIN = 22;
// const int L_EN_PIN = 23;
const int INT_LED = 2;

void setup()
{
  Serial.begin(115200);
  delay(2000);
  // Set pins as outputs
  pinMode(right_RPWM_PIN, OUTPUT);
  pinMode(right_LPWM_PIN, OUTPUT);
  pinMode(left_RPWM_PIN, OUTPUT);
  pinMode(left_LPWM_PIN, OUTPUT);
  //pinMode(R_EN_PIN, OUTPUT);
  //pinMode(L_EN_PIN, OUTPUT);

  pinMode(INT_LED, OUTPUT);

  // Enable the motor driver (Active HIGH)
  // digitalWrite(R_EN_PIN, HIGH);
  // digitalWrite(L_EN_PIN, HIGH);
  Serial.println("BTS7960 Motor Driver Test Started.");
  Serial.println(ESP_ARDUINO_VERSION_MAJOR);
}

void loop()
{
  Serial.println("Motor Forward (Half Speed)...");
  // Right Motor Forward Run
  analogWrite(right_LPWM_PIN, 0);   // Ensure opposite side is off
  analogWrite(right_RPWM_PIN, 128); // 50% duty cycle (0-255)
  
  // Left Motor Forward Run
  analogWrite(left_LPWM_PIN, 0);    // Ensure opposite side is off
  analogWrite(left_RPWM_PIN, 128);  // 50% duty cycle (0-255)
  digitalWrite(INT_LED, HIGH);
  delay(3000);

  Serial.println("Motor Stop...");
  // Right Motor Stop
  analogWrite(right_RPWM_PIN, 0);
  analogWrite(right_LPWM_PIN, 0);

  // Left Motor Stop
  analogWrite(left_LPWM_PIN, 0);
  analogWrite(left_RPWM_PIN, 0);
  
  digitalWrite(INT_LED, LOW);
  delay(2000);

  Serial.println("Motor Backward (Half Speed)...");
  // Right Motor Backward Run
  analogWrite(right_RPWM_PIN, 0);   // Ensure opposite side is off
  analogWrite(right_LPWM_PIN, 128); // 50% duty cycle (0-255)
  
  // Left Motor Backward Run
  analogWrite(left_RPWM_PIN, 0);    // Ensure opposite side is off
  analogWrite(left_LPWM_PIN, 128);  // 50% duty cycle (0-255)

  digitalWrite(INT_LED, HIGH);
  delay(3000);

  Serial.println("Motor Stop...");
  // Right Motor Stop
  analogWrite(right_RPWM_PIN, 0);
  analogWrite(right_LPWM_PIN, 0);

  // Left Motor Stop
  analogWrite(left_LPWM_PIN, 0);
  analogWrite(left_RPWM_PIN, 0);

  digitalWrite(INT_LED, LOW);
  delay(2000);
}