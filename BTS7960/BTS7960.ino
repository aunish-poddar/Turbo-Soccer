// Define ESP32 Pin Connections
const int RPWM_PIN = 18; 
const int LPWM_PIN = 19; 
const int R_EN_PIN = 22; 
const int L_EN_PIN = 23; 
const int INT_LED = 2;

void setup() {
  Serial.begin(115200);
  
  // Set pins as outputs
  pinMode(RPWM_PIN, OUTPUT);
  pinMode(LPWM_PIN, OUTPUT);
  pinMode(R_EN_PIN, OUTPUT);
  pinMode(L_EN_PIN, OUTPUT);
  pinMode(INT_LED, OUTPUT);
  
  // Enable the motor driver (Active HIGH)
  digitalWrite(R_EN_PIN, HIGH);
  digitalWrite(L_EN_PIN, HIGH);
  
  Serial.println("BTS7960 Motor Driver Test Started.");
}

void loop() {
  Serial.println("Motor Forward (Half Speed)...");
  analogWrite(LPWM_PIN, 0);    // Ensure opposite side is off
  analogWrite(RPWM_PIN, 128);  // 50% duty cycle (0-255)
  digitalWrite(INT_LED,HIGH);
  delay(3000);
  
  Serial.println("Motor Stop...");
  analogWrite(RPWM_PIN, 0);
  analogWrite(LPWM_PIN, 0);
  digitalWrite(INT_LED,LOW);
  delay(2000);
  
  Serial.println("Motor Backward (Half Speed)...");
  analogWrite(RPWM_PIN, 0);    // Ensure opposite side is off
  analogWrite(LPWM_PIN, 128);  // 50% duty cycle (0-255)
  digitalWrite(INT_LED,HIGH);
  delay(3000);
  
  Serial.println("Motor Stop...");
  analogWrite(RPWM_PIN, 0);
  analogWrite(LPWM_PIN, 0);
  digitalWrite(INT_LED,LOW);
  delay(2000);
}