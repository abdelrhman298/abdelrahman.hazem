const int trigPin = 9;
const int echoPin = 10;
const int buzzerPin = 5;

long duration;
float distance;

void setup() {
pinMode(trigPin, OUTPUT);
pinMode(echoPin, INPUT);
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

Serial.println(distance);

if (distance > 30) {
noTone(buzzerPin);
}
else if (distance > 20) {
tone(buzzerPin, 1000);
delay(100);
noTone(buzzerPin);
delay(700);
}
else if (distance > 10) {
tone(buzzerPin, 1500);
delay(150);
noTone(buzzerPin);
delay(250);
}
else if (distance > 5) {
tone(buzzerPin, 2000);
delay(100);
noTone(buzzerPin);
delay(100);
}
else {
tone(buzzerPin, 2000);
}
}