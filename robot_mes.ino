#define IN1 2
#define IN2 3
#define IN3 4
#define IN4 5
#define IN5 6
#define IN6 7
#define IN7 8
#define IN8 9
#define TRIG_LEFT 12
#define ECHO_LEFT 13
#define TRIG_RIGHT 11
#define ECHO_RIGHT 10
#define TRIG_BACK 15
#define ECHO_BACK 16
#define BUZZER 14
#define DIST_OBSTACLE 20   // Prag pentru obstacole
#define SAFETY_BUFFER 5    // Buffer pentru marginea chenarului
#define CRITICAL_DISTANCE 3 // Prag critic pentru rotație

// Funcții pentru mișcare
void moveForward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  digitalWrite(IN5, HIGH);
  digitalWrite(IN6, LOW);
  digitalWrite(IN7, HIGH);
  digitalWrite(IN8, LOW);
}

void moveBackward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  digitalWrite(IN5, LOW);
  digitalWrite(IN6, HIGH);
  digitalWrite(IN7, LOW);
  digitalWrite(IN8, HIGH);
}

void turnLeft() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  digitalWrite(IN5, HIGH);
  digitalWrite(IN6, LOW);
  digitalWrite(IN7, LOW);
  digitalWrite(IN8, HIGH);
}

void turnRight() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  digitalWrite(IN5, LOW);
  digitalWrite(IN6, HIGH);
  digitalWrite(IN7, HIGH);
  digitalWrite(IN8, LOW);
}

void rotateInCircle() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  digitalWrite(IN5, LOW);
  digitalWrite(IN6, HIGH);
  digitalWrite(IN7, HIGH);
  digitalWrite(IN8, LOW);
}

// Funcție pentru măsurarea distanței
long measureDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 30000); // Timeout 30ms
  if (duration == 0) return 9999; // Dacă nu detectează nimic
  return duration * 0.034 / 2; // Conversie în cm
}

// Funcție pentru verificarea obstacolelor
bool isObstacle(int trigPin, int echoPin, int threshold) {
  long distance = measureDistance(trigPin, echoPin);
  return (distance < threshold);
}

// Funcția principală de control
void handleMovement() {
  long leftDistance = measureDistance(TRIG_LEFT, ECHO_LEFT);
  long rightDistance = measureDistance(TRIG_RIGHT, ECHO_RIGHT);
  long backDistance = measureDistance(TRIG_BACK, ECHO_BACK);

  Serial.print("Stânga: ");
  Serial.println(leftDistance);
  Serial.print("Dreapta: ");
  Serial.println(rightDistance);
  Serial.print("Spate: ");
  Serial.println(backDistance);

  // Activare buzzer dacă se detectează un obstacol
  if (leftDistance < DIST_OBSTACLE || rightDistance < DIST_OBSTACLE || backDistance < DIST_OBSTACLE) {
    digitalWrite(BUZZER, HIGH);
  } else {
    digitalWrite(BUZZER, LOW);
  }

  // Caz special: dacă un senzor detectează o distanță critică, se rotește în cerc
  if (leftDistance <= CRITICAL_DISTANCE || rightDistance <= CRITICAL_DISTANCE || backDistance <= CRITICAL_DISTANCE) {
    Serial.println("Distanță critică detectată, rotesc în cerc până găsesc o cale liberă.");
    while (isObstacle(TRIG_LEFT, ECHO_LEFT, DIST_OBSTACLE) ||
           isObstacle(TRIG_RIGHT, ECHO_RIGHT, DIST_OBSTACLE) ||
           isObstacle(TRIG_BACK, ECHO_BACK, DIST_OBSTACLE)) {
      rotateInCircle();
      delay(100);
    }
    return; // Ieșire din funcție după rotație
  }

  // Cazul 1: Ambii senzori din față detectează obstacole
  if (leftDistance < DIST_OBSTACLE && rightDistance < DIST_OBSTACLE) {
    Serial.println("Obstacol frontal detectat!");
    moveBackward();
    delay(500);

    if (backDistance > DIST_OBSTACLE + SAFETY_BUFFER) {
      Serial.println("Merg în spate pentru a evita obstacolul.");
      moveBackward();
      delay(500);
    } else {
      Serial.println("Toate direcțiile blocate, aleg alternativ stânga sau dreapta.");
      turnLeft();
      delay(500);
    }
  }
  // Cazul 2: Obstacol doar pe stânga
  else if (leftDistance < DIST_OBSTACLE) {
    Serial.println("Obstacol pe stânga, virează dreapta.");
    turnRight();
    delay(500);
  }
  // Cazul 3: Obstacol doar pe dreapta
  else if (rightDistance < DIST_OBSTACLE) {
    Serial.println("Obstacol pe dreapta, virează stânga.");
    turnLeft();
    delay(500);
  }
  // Cazul 4: Liber în față
  else {
    Serial.println("Drum liber, continui înainte.");
    moveForward();
  }
}

// Bucla principală
void loop() {
  handleMovement();
  delay(50); // Pauză pentru actualizarea senzorilor
}

void setup() {
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(IN5, OUTPUT); pinMode(IN6, OUTPUT);
  pinMode(IN7, OUTPUT); pinMode(IN8, OUTPUT);
  pinMode(TRIG_LEFT, OUTPUT); pinMode(ECHO_LEFT, INPUT);
  pinMode(TRIG_RIGHT, OUTPUT); pinMode(ECHO_RIGHT, INPUT);
  pinMode(TRIG_BACK, OUTPUT); pinMode(ECHO_BACK, INPUT);
  pinMode(BUZZER, OUTPUT);
  Serial.begin(9600);
}
