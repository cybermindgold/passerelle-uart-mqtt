#include <SoftwareSerial.h>

// ================= UART =================
SoftwareSerial mySerial(10, 11); // RX, TX

// ================= HC-SR04 =================
const int trigPin = 9;
const int echoPin = 8;
long duree;
float distance;

// ================= MQ-2 =================
const int smokePin = A0;
int smokeValue;

void clearSerialBuffer() {
  while (mySerial.available()) { mySerial.read(); }
}

void setup() {
  Serial.begin(9600);
  mySerial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

void loop() {
  // Mesure HC-SR04
  digitalWrite(trigPin, LOW);  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH); delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duree    = pulseIn(echoPin, HIGH);
  distance = (duree * 0.0343) / 2;

  // Lecture MQ-2
  smokeValue = analogRead(smokePin);

  // Nettoyage buffer puis envoi CSV via UART
  clearSerialBuffer();
  mySerial.print(distance, 2);
  mySerial.print(',');
  mySerial.println(smokeValue);
  mySerial.flush();

  delay(2000);
}
