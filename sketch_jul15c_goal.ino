/*
 * XIAO RP2040 - Interactive Goalie Robot
 * Paddle moves to Left, Center, or Right depending on which IR sensor is blocked.
 */

// --- MOTOR PIN CONFIGURATION ---
const int STEP_PIN = D0;
const int DIR_PIN  = D1;

// --- IR SENSOR PIN CONFIGURATION ---
const int IR_LEFT   = D2; // Left Sensor
const int IR_CENTER = D3; // Center Sensor
const int IR_RIGHT  = D4; // Right Sensor

// --- STEP CALIBRATION ---
// 1. Manually slide your paddle to the dead-center before powering on.
// 2. These step counts control how far the motor spins to reach the zones.
const int POS_CENTER = 0;
const int POS_LEFT   = -150; // Negative moves Left (300 steps)
const int POS_RIGHT  = 150;  // Positive moves Right (300 steps)

// --- SPEED CONTROL ---
// Using 800us which we know is completely stable for your motor!
const int STEP_DELAY_US = 800; 

// --- STATE VARIABLES ---
int currentPosition = POS_CENTER;
int targetPosition = POS_CENTER;

void setup() {
  Serial.begin(115200);
  
  // Configure Stepper Pins
  pinMode(STEP_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);

  // Configure IR Pins with internal pull-up resistors
  pinMode(IR_LEFT, INPUT_PULLUP);
  pinMode(IR_CENTER, INPUT_PULLUP);
  pinMode(IR_RIGHT, INPUT_PULLUP);

  Serial.println("--- ROBOT GOALIE GAME ACTIVE ---");
  Serial.println("Place paddle in the center and test your sensors!");
}

// Motor driver function
void moveMotor(int stepsToMove) {
  if (stepsToMove == 0) return;

  // Set physical direction pin
  if (stepsToMove > 0) {
    digitalWrite(DIR_PIN, HIGH); // Move Right
  } else {
    digitalWrite(DIR_PIN, LOW);  // Move Left
    stepsToMove = -stepsToMove;  // Make steps positive for loop
  }

  // Rapid step pulses
  for (int i = 0; i < stepsToMove; i++) {
    digitalWrite(STEP_PIN, HIGH);
    delayMicroseconds(STEP_DELAY_US);
    digitalWrite(STEP_PIN, LOW);
    delayMicroseconds(STEP_DELAY_US);
  }
}

void loop() {
  // Read sensors (LOW means blocked/detected)
  bool leftTripped   = (digitalRead(IR_LEFT) == LOW);
  bool centerTripped = (digitalRead(IR_CENTER) == LOW);
  bool rightTripped  = (digitalRead(IR_RIGHT) == LOW);

  // Set the target destination based on which sensor is blocked
  if (leftTripped) {
    targetPosition = POS_LEFT;
    Serial.println("Target set to: LEFT");
  } 
  else if (rightTripped) {
    targetPosition = POS_RIGHT;
    Serial.println("Target set to: RIGHT");
  } 
  else if (centerTripped) {
    targetPosition = POS_CENTER;
    Serial.println("Target set to: CENTER");
  }

  // If our target position has changed, move the motor to get there!
  if (targetPosition != currentPosition) {
    int stepsToMove = targetPosition - currentPosition;
    
    Serial.print("Moving ");
    Serial.print(stepsToMove);
    Serial.println(" steps...");
    
    moveMotor(stepsToMove);
    currentPosition = targetPosition; // Keep track of where the paddle physically is
    
    Serial.println("Movement complete.");
  }
  
  delay(10); // Tiny pause to keep system responsive
}