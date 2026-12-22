// Automatic Serving Robot with Voice Controller
// Base movement: Arduino UNO + HC-05 Bluetooth + L298N
//
// Voice app sends single-character commands over Bluetooth serial:
// F = Forward, B = Backward, L = Left, R = Right, S = Stop
//
// IMPORTANT:
// This sketch controls the mobile base only. A tray-lifting, dispensing,
// or serving actuator is not included because its hardware/pins were not supplied.

#define ENA 5
#define IN1 6
#define IN2 7

#define ENB 9
#define IN3 10
#define IN4 11

int speedValue = 160; // PWM range: 0 to 255

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  Serial.begin(9600); // HC-05 default baud rate is commonly 9600
  stopCar();
}

void loop() {
  if (Serial.available() > 0) {
    char c = Serial.read();

    if (c == ' ' || c == '\n' || c == '\r') return;

    if (c >= 'a' && c <= 'z') {
      c = c - 'a' + 'A';
    }

    switch (c) {
      case 'F': forward();   break;
      case 'B': backward();  break;
      case 'L': turnLeft();  break;
      case 'R': turnRight(); break;
      case 'S': stopCar();   break;
      default:  break; // Ignore unrecognized characters
    }
  }
}

void forward() {
  analogWrite(ENA, speedValue);
  analogWrite(ENB, speedValue);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void backward() {
  analogWrite(ENA, speedValue);
  analogWrite(ENB, speedValue);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// Pivot left: left motor backward, right motor forward.
// If the robot turns the wrong way, swap the relevant motor wires or logic.
void turnLeft() {
  analogWrite(ENA, speedValue);
  analogWrite(ENB, speedValue);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

// Pivot right: left motor forward, right motor backward.
void turnRight() {
  analogWrite(ENA, speedValue);
  analogWrite(ENB, speedValue);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void stopCar() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
