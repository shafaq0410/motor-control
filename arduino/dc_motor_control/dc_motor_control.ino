/*
 * DC Motor PWM Speed Control with Arduino
 * 
 * Hardware Setup:
 * - DC Motor connected via L298N motor driver
 * - Motor Driver Pins: IN1=7, IN2=8, ENA=9 (PWM)
 * - Potentiometer on A0 for speed control
 * - IR sensor on pin 2 for speed feedback
 * 
 * Features:
 * - PWM-based speed control (0-255)
 * - Direction control
 * - Speed feedback using interrupt-based RPM calculation
 * - Serial monitoring of motor parameters
 */

// Motor Driver Pins
const int IN1 = 7;
const int IN2 = 8;
const int ENA = 9;  // PWM pin

// Sensor Pins
const int POT_PIN = A0;
const int SPEED_SENSOR = 2;

// Motor Control Variables
int motorSpeed = 0;
bool motorDirection = true;  // true = forward, false = reverse

// Speed Measurement Variables
volatile unsigned long pulseCount = 0;
unsigned long lastTime = 0;
float rpm = 0;
const int PULSES_PER_REV = 20;  // Adjust based on your encoder

void setup() {
  // Initialize serial communication
  Serial.begin(9600);
  
  // Configure motor pins
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);
  
  // Configure sensor pins
  pinMode(POT_PIN, INPUT);
  pinMode(SPEED_SENSOR, INPUT_PULLUP);
  
  // Attach interrupt for speed sensor
  attachInterrupt(digitalPinToInterrupt(SPEED_SENSOR), countPulse, RISING);
  
  Serial.println("DC Motor Control System Initialized");
  Serial.println("Commands: F=Forward, R=Reverse, S=Stop");
}

void loop() {
  // Read potentiometer for speed control
  int potValue = analogRead(POT_PIN);
  motorSpeed = map(potValue, 0, 1023, 0, 255);
  
  // Check for serial commands
  if (Serial.available() > 0) {
    char command = Serial.read();
    handleCommand(command);
  }
  
  // Update motor speed
  setMotorSpeed(motorSpeed, motorDirection);
  
  // Calculate and display RPM every second
  if (millis() - lastTime >= 1000) {
    calculateRPM();
    displayStatus();
    lastTime = millis();
  }
  
  delay(50);
}

void countPulse() {
  pulseCount++;
}

void calculateRPM() {
  // Calculate RPM based on pulse count
  rpm = (pulseCount * 60.0) / PULSES_PER_REV;
  pulseCount = 0;
}

void setMotorSpeed(int speed, bool forward) {
  if (forward) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
  }
  analogWrite(ENA, speed);
}

void handleCommand(char cmd) {
  switch(cmd) {
    case 'F':
    case 'f':
      motorDirection = true;
      Serial.println("Direction: Forward");
      break;
    case 'R':
    case 'r':
      motorDirection = false;
      Serial.println("Direction: Reverse");
      break;
    case 'S':
    case 's':
      motorSpeed = 0;
      Serial.println("Motor Stopped");
      break;
  }
}

void displayStatus() {
  Serial.print("Speed: ");
  Serial.print(motorSpeed);
  Serial.print(" | RPM: ");
  Serial.print(rpm, 1);
  Serial.print(" | Direction: ");
  Serial.println(motorDirection ? "Forward" : "Reverse");
}