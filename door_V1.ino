#include <Servo.h>

//button
const int BTN_PIN = 3;
int buttonState = 0;

//servo
const int SERVO_PIN = 8;
const int LOCKED_ANGLE = 0;
const int UNLOCKED_ANGLE = 150;

Servo myServo;

void setup() {

  Serial.begin(9600);
  pinMode(BTN_PIN, INPUT);
  myServo.attach(SERVO_PIN);
  myServo.write(0); 
  delay(500);
}

void loop() {
  buttonState = digitalRead(BTN_PIN);

  if (buttonState == HIGH){
    openDoor();
    delay(3000);
    closeDoor();
  }
  
}

void openDoor(){
  for (int pos = LOCKED_ANGLE; pos <= UNLOCKED_ANGLE; pos +=1){
    myServo.write(pos);
    delay(10);
  }
}

void closeDoor(){
  for (int pos = UNLOCKED_ANGLE; pos >= LOCKED_ANGLE; pos -=1){
    myServo.write(pos);
    delay(10);
  }
}
