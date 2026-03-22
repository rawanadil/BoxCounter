#include <NewPing.h>

// دبابيس 7-Segment-
int a = 1;
int b = 2;
int c = 3;
int d = 4;
int e = 5;
int f = 6;
int g = 7;

// دبابيس حساس المسافة
const int trigPin = 9;
const int echoPin = 10;
const int ledPin = 13;
const int buzzer = 11;
const int maxDistance = 200;

NewPing sonar(trigPin, echoPin, maxDistance);

// المتغيرات
int boxPieceCount = 0;     // من 1 إلى 8
int boxCount = 1;          // يبدأ من 1 بدلاً من 0
int totalPieces = 0;
bool objectDetected = false;
unsigned long lastTime = 0;
int debounceDelay = 300;

void setup() {
  pinMode(a, OUTPUT); pinMode(b, OUTPUT); pinMode(c, OUTPUT);
  pinMode(d, OUTPUT); pinMode(e, OUTPUT); pinMode(f, OUTPUT); pinMode(g, OUTPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzer, OUTPUT);
  Serial.begin(9600);
  displayDigit(0);  // بداية العرض على 7-Segment
}

void loop() {
  int distance = sonar.ping_cm();

  if (distance > 0 && distance <= 10) {
    digitalWrite(ledPin, HIGH);
    unsigned long currentTime = millis();

    if (!objectDetected && (currentTime - lastTime > debounceDelay)) {
      objectDetected = true;
      lastTime = currentTime;

      boxPieceCount++;
      totalPieces++;

      displayDigit(boxPieceCount);  // عرض العدد الحالي على 7-Segment

      Serial.print("Current Count: ");
      Serial.print(boxPieceCount);
      Serial.print(" | Boxes: ");
      Serial.print(boxCount);
      Serial.print(" | Total Pieces: ");
      Serial.println(totalPieces);

      if (boxPieceCount == 8) {
        Serial.println("------------------------");
        Serial.print("✅ Box #");
        Serial.print(boxCount);
        Serial.println(" complete!");
        Serial.print("Total Pieces: ");
        Serial.println(totalPieces);
        Serial.println("------------------------");

        // صوت البزر متقطع لمدة 10 ثواني
        unsigned long buzzerStart = millis();
        while (millis() - buzzerStart < 10000) {
          digitalWrite(buzzer, HIGH);
          delay(1);
          digitalWrite(buzzer, LOW);
          delay(1);
        }

        boxPieceCount = 0;  // نبدأ من جديد
        displayDigit(0);    // تصفير الشاشة
        boxCount++;         // زيادة رقم الصندوق
      }
    }
  } else {
    digitalWrite(ledPin, LOW);
    objectDetected = false;
  }

  delay(80);
}

void displayDigit(int digit) {
  turnOff();
  switch (digit) {
    case 0: digitalWrite(a, HIGH); digitalWrite(b, HIGH); digitalWrite(c, HIGH);
            digitalWrite(d, HIGH); digitalWrite(e, HIGH); digitalWrite(f, HIGH); break;
    case 1: digitalWrite(b, HIGH); digitalWrite(c, HIGH); break;
    case 2: digitalWrite(a, HIGH); digitalWrite(b, HIGH); digitalWrite(g, HIGH);
            digitalWrite(e, HIGH); digitalWrite(d, HIGH); break;
    case 3: digitalWrite(a, HIGH); digitalWrite(b, HIGH); digitalWrite(c, HIGH);
            digitalWrite(d, HIGH); digitalWrite(g, HIGH); break;
    case 4: digitalWrite(b, HIGH); digitalWrite(c, HIGH); digitalWrite(f, HIGH);
            digitalWrite(g, HIGH); break;
    case 5: digitalWrite(a, HIGH); digitalWrite(c, HIGH); digitalWrite(d, HIGH);
            digitalWrite(f, HIGH); digitalWrite(g, HIGH); break;
    case 6: digitalWrite(a, HIGH); digitalWrite(c, HIGH); digitalWrite(d, HIGH);
            digitalWrite(e, HIGH); digitalWrite(f, HIGH); digitalWrite(g, HIGH); break;
    case 7: digitalWrite(a, HIGH); digitalWrite(b, HIGH); digitalWrite(c, HIGH); break;
    case 8: digitalWrite(a, HIGH); digitalWrite(b, HIGH); digitalWrite(c, HIGH);
            digitalWrite(d, HIGH); digitalWrite(e, HIGH); digitalWrite(f, HIGH); digitalWrite(g, HIGH); break;
  }
}

void turnOff() {
  digitalWrite(a, LOW); digitalWrite(b, LOW); digitalWrite(c, LOW);
  digitalWrite(d, LOW); digitalWrite(e, LOW); digitalWrite(f, LOW); digitalWrite(g, LOW);
}
