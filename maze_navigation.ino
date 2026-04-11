#include <AFMotor.h>

// --- Motors ---
// Left wheel on M1, Right wheel on M2

AF_DCMotor leftWheel(1);
AF_DCMotor rightWheel(2);

// --- Ultrasonic Sensor ---
#define TRIG_PIN A4
#define ECHO_PIN A5

// +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

// --- Tuning ---
const int LEFT_OFFSET  = 0;   
const int RIGHT_OFFSET = 20; 

const int DRIVE_SPEED   = 100;
const int TURN_SPEED    = 90;
const int OBSTACLE_CM   = 30;
const int TURN_90_MS    = 420;   
const int TURN_180_MS   = 840;  
const int PAUSE_MS      = 500;   


// +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Method to drive car forward
void forward() {
  // Apply individual speeds to correct the drift
  leftWheel.setSpeed(DRIVE_SPEED + LEFT_OFFSET);
  rightWheel.setSpeed(DRIVE_SPEED + RIGHT_OFFSET);
  
  leftWheel.run(FORWARD);
  rightWheel.run(FORWARD);
}
// Method to stop all motors
void stopAll() {
  leftWheel.run(RELEASE);
  rightWheel.run(RELEASE);
  delay(PAUSE_MS);
}
// Method to drive car towards the right by having back right wheel slow down relative to left
void turnRight(int ms) {
  leftWheel.setSpeed(TURN_SPEED);
  rightWheel.setSpeed(TURN_SPEED);
  leftWheel.run(FORWARD);
  rightWheel.run(BACKWARD);
  delay(ms);
  stopAll();
}
// Method to drive car towards the left by having back left wheel slow down relative to right
void turnLeft(int ms) {
  leftWheel.setSpeed(TURN_SPEED);
  rightWheel.setSpeed(TURN_SPEED);
  leftWheel.run(BACKWARD);
  rightWheel.run(FORWARD);
  delay(ms);
  stopAll();
}

// --- Ultrasonic distance ---
// Method to get distance from Ultrasonic sensor
long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // 30ms timeout ~ 5 meters max
  if (duration == 0) return 999; // no echo = open space, treat as far
  return duration * 0.034 / 2;
}

// +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

// --- States ---
enum State {
  DRIVING,
  TRY_RIGHT,
  TRY_LEFT,
  DEAD_END,
  DONE
};

State state = DRIVING;






void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.println("Maze navigation ready. Starting in 3 seconds...");
  delay(3000);
}

void loop() {
  long dist = getDistance();
  Serial.print("Distance: ");
  Serial.print(dist);
  Serial.print(" cm  |  State: ");

  switch (state) {
// The car is moving STRAIGHT
    case DRIVING:
      Serial.println("DRIVING");
      if (dist > OBSTACLE_CM) {
        forward();
      } else {
        stopAll();
        Serial.println("Obstacle detected! Trying right...");
        turnRight(TURN_90_MS);
        state = TRY_RIGHT;
      }
      break;
// When front is blocked see if right is not blocked
    case TRY_RIGHT:
      Serial.println("TRY_RIGHT");
      if (dist > OBSTACLE_CM) {
        Serial.println("Right is clear, going forward.");
        state = DRIVING;
      } else {
        Serial.println("Right blocked. Turning left 180...");
        turnLeft(TURN_180_MS);
        state = TRY_LEFT;
      }
      break;
// When front is blocked see if left is not blocked
    case TRY_LEFT:
      Serial.println("TRY_LEFT");
      if (dist > OBSTACLE_CM) {
        Serial.println("Left is clear, going forward.");
        state = DRIVING;
      } else {
        Serial.println("Both sides blocked. Dead end!");
        stopAll();
        state = DEAD_END;
      }
      break;
// There is a dead end in the maze; change state to DONE
    case DEAD_END:
      Serial.println("DEAD END - aligning forward and stopping.");
      // Turn right to re-align forward (undo the left 180 + original right 90)
      // Net rotation from DRIVING: right 90, then left 180 = facing left 90 from original
      // Turn right 90 to face original forward direction
      turnRight(TURN_90_MS);
      stopAll();
      state = DONE;
      break;
// End driving.
    case DONE:
      Serial.println("DONE - maze complete or no exit found.");
      stopAll();
      delay(5000); // just sit here
      break;
  }

  delay(100); // small loop delay for stable readings
}
// +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
