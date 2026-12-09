const int trigPin = 9;
const int echoPin = 10;
const int ledPin = 6;
const int buzzerPin = 5;

long duration;
float distance;

unsigned long previousMillis = 0;
bool buzzerState = false;

void setup() {
pinMode(trigPin, OUTPUT);
pinMode(echoPin, INPUT);
pinMode(ledPin, OUTPUT);
pinMode(buzzerPin, OUTPUT);

Serial.begin(9600);
}

void loop() {

digitalWrite(trigPin, LOW);
delayMicroseconds(2);

digitalWrite(trigPin, HIGH);
delayMicroseconds(10);
digitalWrite(trigPin, LOW);

duration = pulseIn(echoPin, HIGH, 30000);

if (duration == 0) {
distance = 999;
} else {
distance = duration * 0.0343 / 2;
}

Serial.print("Distance: ");
Serial.println(distance);

unsigned long currentMillis = millis();

if (distance > 30) {
digitalWrite(ledPin, LOW);
digitalWrite(buzzerPin, LOW);
buzzerState = false;
}

else if (distance <= 5) {
digitalWrite(ledPin, HIGH);
digitalWrite(buzzerPin, HIGH);
buzzerState = true;
}

else {
digitalWrite(ledPin, HIGH);

int interval;
int soundTime;

if (distance > 20) {
  interval = 800;
  soundTime = 100;
}
else if (distance > 10) {
  interval = 400;
  soundTime = 150;
}
else {
  interval = 200;
  soundTime = 100;
}

if (currentMillis - previousMillis >= interval) {
  previousMillis = currentMillis;
  buzzerState = true;
}

if (buzzerState &&
    currentMillis - previousMillis >= soundTime) {
  buzzerState = false;
}

digitalWrite(buzzerPin, buzzerState);

}

delay(30);
}