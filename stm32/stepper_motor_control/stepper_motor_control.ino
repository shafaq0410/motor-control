/*
 * Stepper Motor Control with STM32
 * 
 * Hardware Setup:
 * - Stepper Motor (28BYJ-48) with ULN2003 driver
 * - STM32 Blue Pill Board
 * - Motor Driver Pins: IN1=PA0, IN2=PA1, IN3=PA2, IN4=PA3
 * - Push buttons: PB0 (CW), PB1 (CCW), PB2 (Stop)
 * 
 * Features:
 * - Full-step and half-step control modes
 * - Variable speed control
 * - Position tracking
 * - Serial communication for monitoring
 */

// Motor Driver Pins
#define IN1 PA0
#define IN2 PA1
#define IN3 PA2
#define IN4 PA3

// Button Pins
#define BTN_CW PB0
#define BTN_CCW PB1
#define BTN_STOP PB2

// Stepper Motor Parameters
const int STEPS_PER_REV = 2048;  // For 28BYJ-48
const int stepsPerMode = 8;      // Full step sequence

// Full-step sequence for 28BYJ-48
const int fullStepSeq[8][4] = {
  {1, 0, 0, 0},
  {1, 1, 0, 0},
  {0, 1, 0, 0},
  {0, 1, 1, 0},
  {0, 0, 1, 0},
  {0, 0, 1, 1},
  {0, 0, 0, 1},
  {1, 0, 0, 1}
};

// Motor Control Variables
int stepDelay = 2;          // Delay between steps (ms)
int currentStep = 0;
long currentPosition = 0;
bool motorRunning = false;
int direction = 1;          // 1 = CW, -1 = CCW

void setup() {
  // Initialize serial communication
  Serial.begin(115200);
  
  // Configure motor pins as outputs
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  
  // Configure button pins as inputs with pullup
  pinMode(BTN_CW, INPUT_PULLUP);
  pinMode(BTN_CCW, INPUT_PULLUP);
  pinMode(BTN_STOP, INPUT_PULLUP);
  
  // Initialize motor in off state
  setMotorPins(0, 0, 0, 0);
  
  Serial.println("STM32 Stepper Motor Control Initialized");
  Serial.println("Commands: C=CW, A=CCW, S=Stop, +=Faster, -=Slower");
}

void loop() {
  // Check button inputs
  if (digitalRead(BTN_CW) == LOW) {
    motorRunning = true;
    direction = 1;
    delay(200);  // Debounce
  }
  
  if (digitalRead(BTN_CCW) == LOW) {
    motorRunning = true;
    direction = -1;
    delay(200);  // Debounce
  }
  
  if (digitalRead(BTN_STOP) == LOW) {
    motorRunning = false;
    setMotorPins(0, 0, 0, 0);
    delay(200);  // Debounce
  }
  
  // Check serial commands
  if (Serial.available() > 0) {
    char command = Serial.read();
    handleCommand(command);
  }
  
  // Step motor if running
  if (motorRunning) {
    stepMotor(direction);
    delay(stepDelay);
  }
  
  // Display status every 500 steps
  if (currentPosition % 500 == 0 && motorRunning) {
    displayStatus();
  }
}

void stepMotor(int dir) {
  currentStep += dir;
  
  // Wrap around step sequence
  if (currentStep >= stepsPerMode) currentStep = 0;
  if (currentStep < 0) currentStep = stepsPerMode - 1;
  
  // Update position
  currentPosition += dir;
  
  // Apply step sequence
  setMotorPins(
    fullStepSeq[currentStep][0],
    fullStepSeq[currentStep][1],
    fullStepSeq[currentStep][2],
    fullStepSeq[currentStep][3]
  );
}

void setMotorPins(int p1, int p2, int p3, int p4) {
  digitalWrite(IN1, p1);
  digitalWrite(IN2, p2);
  digitalWrite(IN3, p3);
  digitalWrite(IN4, p4);
}

void moveSteps(int steps, int dir) {
  for (int i = 0; i < steps; i++) {
    stepMotor(dir);
    delay(stepDelay);
  }
  setMotorPins(0, 0, 0, 0);  // Turn off after movement
}

void handleCommand(char cmd) {
  switch(cmd) {
    case 'C':
    case 'c':
      motorRunning = true;
      direction = 1;
      Serial.println("Rotating Clockwise");
      break;
      
    case 'A':
    case 'a':
      motorRunning = true;
      direction = -1;
      Serial.println("Rotating Counter-Clockwise");
      break;
      
    case 'S':
    case 's':
      motorRunning = false;
      setMotorPins(0, 0, 0, 0);
      Serial.println("Motor Stopped");
      break;
      
    case '+':
      if (stepDelay > 1) stepDelay--;
      Serial.print("Speed increased. Delay: ");
      Serial.println(stepDelay);
      break;
      
    case '-':
      if (stepDelay < 20) stepDelay++;
      Serial.print("Speed decreased. Delay: ");
      Serial.println(stepDelay);
      break;
      
    case 'R':
    case 'r':
      currentPosition = 0;
      Serial.println("Position Reset");
      break;
  }
}

void displayStatus() {
  float revolutions = (float)currentPosition / STEPS_PER_REV;
  
  Serial.print("Position: ");
  Serial.print(currentPosition);
  Serial.print(" steps | ");
  Serial.print(revolutions, 2);
  Serial.print(" rev | Direction: ");
  Serial.print(direction == 1 ? "CW" : "CCW");
  Serial.print(" | Speed Delay: ");
  Serial.print(stepDelay);
  Serial.println(" ms");
}