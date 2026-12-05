#include <Servo.h>

Servo servos[6];
const int servoPins[6] = {3, 5, 6, 9, 10, 11};
const int potPins[6] = {A0, A1, A2, A3, A4, A5};
int currentAngles[6] = {90, 90, 90, 90, 90, 90};

void setup() {
  Serial.begin(9600);
  
  for (int i = 0; i < 6; i++) {
    servos[i].attach(servoPins[i]);
    servos[i].write(currentAngles[i]);
  }
}

void loop() {
  for (int i = 0; i < 6; i++) {
    int potValue = analogRead(potPins[i]);
    int targetAngle = map(potValue, 0, 1023, 0, 180);

    if (currentAngles[i] < targetAngle) {
      currentAngles[i]++;
      servos[i].write(currentAngles[i]);
    } else if (currentAngles[i] > targetAngle) {
      currentAngles[i]--;
      servos[i].write(currentAngles[i]);
    }
  }
  
  delay(10);
}