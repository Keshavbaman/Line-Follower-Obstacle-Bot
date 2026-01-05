/**
 * Arduino Smart Robot
 * Features: Line Follower, Obstacle Avoider, Bluetooth Control
 * * Hardware Pinout:
 * - Motor A (Left):  EnA=10, In1=9, In2=8
 * - Motor B (Right): EnB=5,  In3=7, In4=6
 * - IR Sensors:      Left=A0, Right=A1
 * - Ultrasonic:      Echo=A2, Trig=A3
 * - Servo:           A5
 * - Bluetooth:       RX=2, TX=3 (HC-05/06)
 */

#include <SoftwareSerial.h>

// --- Configuration ---
SoftwareSerial BT(2, 3); // RX, TX for Bluetooth

// Motor Pins
#define enA 10
#define in1 9
#define in2 8
#define in3 7
#define in4 6
#define enB 5

// Sensors & Servo
#define L_S A0      // Left IR
#define R_S A1      // Right IR
#define echo A2
#define trigger A3
#define servoPin A5

// Global Variables
int SetDistance = 15;
int distance_L, distance_F, distance_R;
char command;
bool autoMode = true; // Default to Auto Mode

void setup() {
  Serial.begin(9600); // USB Debugging
  BT.begin(9600);     // Bluetooth Communication

  // Input Setup
  pinMode(R_S, INPUT);
  pinMode(L_S, INPUT);
  pinMode(echo, INPUT);

  // Output Setup
  pinMode(trigger, OUTPUT);
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(enB, OUTPUT);
  pinMode(servoPin, OUTPUT);

  // Start Motors (Speed 200/255)
  analogWrite(enA, 200);
  analogWrite(enB, 200);

  // Initial Servo Sweep
  servo_sweep();
  distance_F = read_ultrasonic();
  delay(500);
}

void loop() {
  // Check for Bluetooth Command
  if (BT.available()) {
    command = BT.read();
    Serial.println(command); // Debug

    // Toggle Modes ('X' command)
    if (command == 'X' || command == 'x') {
      autoMode = !autoMode;
      Stop();
    }
  }

  if (autoMode) {
    run_auto_mode();
  } else {
    run_manual_mode();
  }
  
  delay(10);
}

// --- Mode Logic ---

void run_auto_mode() {
  distance_F = read_ultrasonic();
  int rightIR = digitalRead(R_S);
  int leftIR = digitalRead(L_S);

  // 1. Obstacle Detected?
  if (distance_F < SetDistance) {
    check_side();
  }
  // 2. Line Follower Logic
  else if (rightIR == 0 && leftIR == 0) { forward(); }     // Both White -> Forward
  else if (rightIR == 1 && leftIR == 0) { turnRight(); }   // Right Black -> Turn Right
  else if (rightIR == 0 && leftIR == 1) { turnLeft(); }    // Left Black -> Turn Left
  else if (rightIR == 1 && leftIR == 1) { Stop(); }        // Both Black -> Stop
}

void run_manual_mode() {
  switch (command) {
    case 'F': forward(); break;
    case 'B': backward(); break;
    case 'L': turnLeft(); break;
    case 'R': turnRight(); break;
    case 'S': Stop(); break;
  }
}

// --- Movement Functions ---

void forward() {
  digitalWrite(in1, LOW);  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW);
}

void backward() {
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);  digitalWrite(in4, HIGH);
}

void turnRight() {
  digitalWrite(in1, LOW);  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);  digitalWrite(in4, HIGH);
}

void turnLeft() {
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW);
}

void Stop() {
  digitalWrite(in1, LOW); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW); digitalWrite(in4, LOW);
}

// --- Sensor & Servo Functions ---

long read_ultrasonic() {
  digitalWrite(trigger, LOW); delayMicroseconds(2);
  digitalWrite(trigger, HIGH); delayMicroseconds(10);
  digitalWrite(trigger, LOW);
  long time = pulseIn(echo, HIGH);
  return time / 29 / 2; // Convert to cm
}

// Manual Servo Pulse to avoid Timer conflict with Motor PWM
void servoPulse(int angle) {
  int pwm = (angle * 11) + 500;
  digitalWrite(servoPin, HIGH);
  delayMicroseconds(pwm);
  digitalWrite(servoPin, LOW);
  delay(50); 
}

void servo_sweep() {
  for (int angle = 70; angle <= 140; angle += 5) servoPulse(angle);
  for (int angle = 140; angle >= 0; angle -= 5) servoPulse(angle);
  for (int angle = 0; angle <= 70; angle += 5) servoPulse(angle);
}

void check_side() {
  Stop(); delay(100);
  
  // Scan Right
  for (int angle = 70; angle <= 0; angle -= 5) servoPulse(angle);
  delay(300);
  distance_R = read_ultrasonic();
  
  // Scan Left
  for (int angle = 0; angle <= 140; angle += 5) servoPulse(angle);
  delay(300);
  distance_L = read_ultrasonic();
  
  // Return Center
  for (int angle = 140; angle >= 70; angle -= 5) servoPulse(angle);
  delay(300);
  
  // Decision
  if (distance_L > distance_R) {
    turnLeft(); delay(500);
    forward(); delay(600);
    turnRight(); delay(400);
  } else {
    turnRight(); delay(500);
    forward(); delay(600);
    turnLeft(); delay(400);
  }
}
