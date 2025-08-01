/*
* MarkerBasedGridLocalizationRobot.ino
* An autonomous robot that navigates a grid using IR sensor-based markers for localization and correction.
*/

// Sensor & LED Pins
int IRSensor = 12;
int LED = 13;

// Motor Driver Pins (PWM for motor speed control)
const int EN_A = 10;  // Right motor enable pin (Grey)
const int EN_B = 11;  // Left motor enable pin (Orange)

// Motors from each side are connected to the same output pins of Motor Driver
const int MOTOR_RIGHT_1 = 8;  // INPUT 1 - Blue
const int MOTOR_RIGHT_2 = 9;  // INPUT 2 - Purple
const int MOTOR_LEFT_1 = 6;   // INPUT 3 - Green
const int MOTOR_LEFT_2 = 7;   // INPUT 4 - Yellow

// Time constants (in ms) for x-degree turns
enum RotationTime {
  TURN_TIME_180 = 1250,  // Time for 180-degree turn
  TURN_TIME_90 = 670,    // Time for 90-degree turn
};

// Time to traverse one grid cell (ms)
const int CELL_TRAVERSE_TIME = 900;

// Grid Destination Coordinates (manually defined for this setup)
int originX = 0;
int originY = 0;
int destX = 2;
int destY = 0;

int has_reached_destination = 0;  // Flag to track completion

void setup() {
  // Set motor driver front pins as OUTPUT pins
  pinMode(EN_A, OUTPUT);
  pinMode(EN_B, OUTPUT);
  pinMode(MOTOR_RIGHT_1, OUTPUT);
  pinMode(MOTOR_RIGHT_2, OUTPUT);
  pinMode(MOTOR_LEFT_1, OUTPUT);
  pinMode(MOTOR_LEFT_2, OUTPUT);

  // Set sensor and LED pins
  pinMode(IRSensor, INPUT);
  pinMode(LED, OUTPUT);
}

void loop() {
  if (has_reached_destination == 0) {
    gotoDestination(destX, destY);
    has_reached_destination = 1;
  } else {
    stop();  // Final stop after reaching destination
  }
}

// Read IR sensor for marker detection
int readIR() {
  int sensorStatus = digitalRead(IRSensor);  // Set the GPIO as Input
  if (sensorStatus == 1) {
    return 1;  // Marker detected
  } else {
    return 0;  // No marker
  }
}

// Set speed for motors
void setSpeed(unsigned int speed) {
  analogWrite(EN_A, speed);
  analogWrite(EN_B, speed);
}

// Move forward for a fixed time and speed
void moveForward(unsigned int speed = 70, unsigned int time = 1000) {
  setSpeed(speed);
  digitalWrite(MOTOR_RIGHT_1, HIGH);
  digitalWrite(MOTOR_RIGHT_2, LOW);
  digitalWrite(MOTOR_LEFT_1, HIGH);
  digitalWrite(MOTOR_LEFT_2, LOW);
  delay(time);
}

// Short forward movement to adjust position
void calibrateError(unsigned int time = 200) {
  moveForward(70, time);
}

// Forward motion with IR interruption
void forward() {
  unsigned long startTime;
  startTime = millis();

  do {
    digitalWrite(MOTOR_RIGHT_1, HIGH);
    digitalWrite(MOTOR_RIGHT_2, LOW);
    digitalWrite(MOTOR_LEFT_1, HIGH);
    digitalWrite(MOTOR_LEFT_2, LOW);

    int IR = readIR();
    if (IR == 1) {
      stop();
      break;
    }
  } while (startTime + CELL_TRAVERSE_TIME > millis());
}

// Move backward for given time
void reverse(unsigned int time) {
  digitalWrite(MOTOR_RIGHT_1, LOW);
  digitalWrite(MOTOR_RIGHT_2, HIGH);
  digitalWrite(MOTOR_LEFT_1, LOW);
  digitalWrite(MOTOR_LEFT_2, HIGH);
  delay(time);
}

// Stop all motors for specified duration
void stop() {
  digitalWrite(MOTOR_RIGHT_1, LOW);
  digitalWrite(MOTOR_RIGHT_2, LOW);
  digitalWrite(MOTOR_LEFT_1, LOW);
  digitalWrite(MOTOR_LEFT_2, LOW);
  delay(2000);
}

// Turn robot left
void turnLeft(unsigned int time) {
  digitalWrite(MOTOR_RIGHT_1, HIGH);
  digitalWrite(MOTOR_RIGHT_2, LOW);
  digitalWrite(MOTOR_LEFT_1, LOW);
  digitalWrite(MOTOR_LEFT_2, HIGH);
  delay(time);
}

// Turn robot right
void turnRight(unsigned int time) {
  digitalWrite(MOTOR_RIGHT_1, LOW);
  digitalWrite(MOTOR_RIGHT_2, HIGH);
  digitalWrite(MOTOR_LEFT_1, HIGH);
  digitalWrite(MOTOR_LEFT_2, LOW);
  delay(time);
}


// Navigate to destination coordinates using IR markers
void gotoDestination(int destX, int destY) {
  setSpeed(70);

  // Move along Y-axis
  for (int i = 0; i < destY; i++) {
    forward();
    if (i < destY - 1) {
      calibrateError(400);
    }
  }

  calibrateError(150);

  // Turn right to align with X-axis movement
  setSpeed(60);
  turnRight(TURN_TIME_90);
  stop();

  calibrateError(150);
  setSpeed(70);

  // Move along X-axis
  for (int i = 0; i < destX; i++) {
    forward();
    if (i < destX - 1) {
      calibrateError(400);
    }
  }
  calibrateError(150);
}
