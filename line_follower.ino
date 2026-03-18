// Pin definitions
#define LEFT_SENSOR A1
#define RIGHT_SENSOR 10

#define IN1 2
#define IN2 3
#define IN3 4
#define IN4 7
#define ENA 5
#define ENB 6
#define buz A2
int speedLeft = 180;   // Adjust speed (0–255)
int speedRight = 180;

void setup() {
  pinMode(LEFT_SENSOR, INPUT);
  pinMode(RIGHT_SENSOR, INPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(buz, OUTPUT);
  digitalWrite(buz, LOW);

  Serial.begin(9600);
}

void loop() {
  int leftIR = digitalRead(LEFT_SENSOR);
  int rightIR = digitalRead(RIGHT_SENSOR);

  Serial.print("Left: ");
  Serial.print(leftIR);
  Serial.print("  Right: ");
  Serial.println(rightIR);

  // Both sensors on black line → forward
  if (leftIR == LOW && rightIR == LOW) {
    forward();
  }
  // Left on black, right on white → turn right
  else if (leftIR == LOW && rightIR == HIGH) {
    turnLeft();
  }
  // Left on white, right on black → turn left
  else if (leftIR == HIGH && rightIR == LOW) {
    turnRight();
  }
  // Both on white → stop
  else {
    stopMotors();
  }
}

// -------- Motor Functions --------

void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, speedLeft);
  analogWrite(ENB, speedRight);
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 90);
  analogWrite(ENB, speedRight);
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, speedLeft);
  analogWrite(ENB, 90);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
