#include <Servo.h>

const int PIN_TRIG = 2, PIN_ECHO = 3, PIN_SERVO = 5;
const int PIN_LDR = A0;
const int PIN_IN1 = 9;     // masinuta
const int PIN_IN2 = 4;     // masinuta
const int PIN_ENA = 11;    // viteza masinutei
const int PIN_LUMINA = 6;  // lumina Hisense (prin L298N IN3)
const int PIN_BUZZER = A3;

// ---- PUNETI AICI VALORILE VOASTRE (cele care au mers) ----
const int BARIERA_INCHIS  = 0;
const int BARIERA_DESCHIS = 90;
const int DISTANTA_MANA_CM = 10;
const int PROCENT_INTUNERIC = 50;
const int VITEZA = 75;
const unsigned long DRUM_MS = 600;

Servo bariera;
int luminaNormala;

int citesteLumina() {
  long suma = 0;
  for (int i = 0; i < 10; i++) {
    suma += analogRead(PIN_LDR);
    delay(2);
  }
  return suma / 10;
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_IN1, OUTPUT);
  pinMode(PIN_IN2, OUTPUT);
  pinMode(PIN_ENA, OUTPUT);
  pinMode(PIN_LUMINA, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_LUMINA, LOW);
  masinaStop();
  bariera.attach(PIN_SERVO);
  bariera.write(BARIERA_INCHIS);
  delay(2000);
  luminaNormala = citesteLumina();
  Serial.print("Lumina normala: ");
  Serial.println(luminaNormala);
  Serial.println("=== Puneti bila sus si mana la senzor ===");
}

void loop() {
  // 1. Mana deschide bariera
  while (citesteDistanta() > DISTANTA_MANA_CM) delay(50);
  Serial.println("1. MANA -> deschid bariera");
  bariera.write(BARIERA_DESCHIS);
  delay(1500);
  bariera.write(BARIERA_INCHIS);

  // 2. Domino-ul pe fotorezistor
  Serial.println("2. Astept domino-ul...");
  int prag = (long)luminaNormala * PROCENT_INTUNERIC / 100;
  unsigned long acoperitDeLa = 0;
  while (true) {
    if (citesteLumina() < prag) {
      if (acoperitDeLa == 0) acoperitDeLa = millis();
      if (millis() - acoperitDeLa >= 300) break;
    } else {
      acoperitDeLa = 0;
    }
    delay(50);
  }
  Serial.println("3. DOMINO CAZUT");

  // 3. Masinuta darama turnul
  Serial.println("4. Masinuta pleaca");
  masinaInainte();
  delay(DRUM_MS);
  masinaStop();

  // 4. FINAL: lumina Hisense clipeste, apoi ramane aprinsa
  delay(500);
  Serial.println("5. SNAP! Lumina Hisense");
  for (int i = 0; i < 4; i++) {
    digitalWrite(PIN_LUMINA, HIGH); delay(150);
    digitalWrite(PIN_LUMINA, LOW);  delay(150);
  }
  // sunet de "explozie" (o secunda, de la ascutit la grav)
  for (int f = 2000; f > 200; f -= 20) {
    for (int k = 0; k < 10; k++) {
      digitalWrite(PIN_BUZZER, HIGH); delayMicroseconds(500000L / f);
      digitalWrite(PIN_BUZZER, LOW);  delayMicroseconds(500000L / f);
    }
  }
  digitalWrite(PIN_LUMINA, HIGH);

  Serial.println("=== Gata! Apasati RESET pentru inca o rulare ===");
  while (true) { }
}

void masinaInainte() {
  digitalWrite(PIN_IN1, LOW);     // lasati LOW/HIGH ca in codul care a mers
  digitalWrite(PIN_IN2, HIGH);
  analogWrite(PIN_ENA, 150);
  delay(30);
  analogWrite(PIN_ENA, VITEZA);
}

void masinaStop() {
  analogWrite(PIN_ENA, 0);
  digitalWrite(PIN_IN1, LOW);
  digitalWrite(PIN_IN2, LOW);
}

long citesteDistanta() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);
  long durata = pulseIn(PIN_ECHO, HIGH, 30000);
  if (durata == 0) return 999;
  return durata / 58;
}