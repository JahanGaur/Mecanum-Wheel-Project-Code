#include <SoftwareSerial.h>
#include <AFMotor.h>

// ============ BLUETOOTH SETUP ============

SoftwareSerial Bluetooth(9, 10);   // HC-05: TX -> 9, RX -> 10 (unused)
int command = -1;
int wheelSpeed = 150;

// ============ MOTOR SETUP ============

AF_DCMotor motors[4] = {
  AF_DCMotor(1, MOTOR12_64KHZ),
  AF_DCMotor(2, MOTOR12_64KHZ),
  AF_DCMotor(3, MOTOR12_64KHZ),
  AF_DCMotor(4, MOTOR12_64KHZ)
};

// Helper: Set speed for all motors
void setSpeed(int speed) {
  for (int i = 0; i < 4; i++) {
    motors[i].setSpeed(speed);
  }
}

// Helper: Run pattern for 4 motors
// Example: runMotors({FORWARD, BACKWARD, RELEASE, RELEASE});
void runMotors(uint8_t pattern[4]) {
  setSpeed(wheelSpeed);
  for (int i = 0; i < 4; i++) motors[i].run(pattern[i]);
}

// Stop all motors
void stopMotors() {
  uint8_t stopPattern[4] = {RELEASE, RELEASE, RELEASE, RELEASE};
  runMotors(stopPattern);
}

// ============ MOVEMENT PATTERNS ============

// Forward
void moveForward() {
  uint8_t p[4] = {FORWARD, FORWARD, FORWARD, FORWARD};
  runMotors(p);
}

// Backward
void moveBackward() {
  uint8_t p[4] = {BACKWARD, BACKWARD, BACKWARD, BACKWARD};
  runMotors(p);
}

// Strafe Left
void moveLeft() {
  uint8_t p[4] = {BACKWARD, FORWARD, BACKWARD, FORWARD};
  runMotors(p);
}

// Strafe Right
void moveRight() {
  uint8_t p[4] = {FORWARD, BACKWARD, FORWARD, BACKWARD};
  runMotors(p);
}

// Rotate Left
void rotateLeft() {
  uint8_t p[4] = {FORWARD, FORWARD, BACKWARD, BACKWARD};
  runMotors(p);
}

// Rotate Right
void rotateRight() {
  uint8_t p[4] = {BACKWARD, BACKWARD, FORWARD, FORWARD};
  runMotors(p);
}

// Diagonal Right Forward
void moveDiagRF() {
  uint8_t p[4] = {FORWARD, RELEASE, FORWARD, RELEASE};
  runMotors(p);
}

// Diagonal Left Forward
void moveDiagLF() {
  uint8_t p[4] = {RELEASE, FORWARD, RELEASE, FORWARD};
  runMotors(p);
}

// Diagonal Right Back
void moveDiagRB() {
  uint8_t p[4] = {RELEASE, BACKWARD, RELEASE, BACKWARD};
  runMotors(p);
}

// Diagonal Left Back
void moveDiagLB() {
  uint8_t p[4] = {BACKWARD, RELEASE, BACKWARD, RELEASE};
  runMotors(p);
}

// ============ SETUP + LOOP ============

void setup() {
  Serial.begin(9600);
  Bluetooth.begin(9600);
  delay(300);

  Serial.println("READY...");
  stopMotors();
}

void loop() {

  if (Bluetooth.available()) {
    command = Bluetooth.read();
    Serial.print("CMD: ");
    Serial.println(command);
  }

  switch (command) {
    case 0: stopMotors(); break;
    case 1: moveDiagRF(); break;
    case 2: moveForward(); break;
    case 3: moveDiagLF(); break;
    case 4: moveRight(); break;
    case 5: moveLeft(); break;
    case 6: moveDiagRB(); break;
    case 7: moveBackward(); break;
    case 8: moveDiagLB(); break;
    case 9: rotateLeft(); break;
    case 10: rotateRight(); break;
  }
}
