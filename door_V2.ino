#include <Servo.h>

//commands
const String CMD_OPEN = "OPEN";

//buzzer
const int BUZZ = 5;

//button
const int BTN_PIN = 3;  // the number of the pushbutton pin
int buttonState = 0;  // variable for reading the pushbutton status
bool lastBtn = LOW;

//servo
const int SERVO_PIN = 8;
const int LOCKED_ANGLE = 0;
const int UNLOCKED_ANGLE = 150;

Servo myServo;

void setup() {
  Serial.begin(9600);

  pinMode(BTN_PIN, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(BUZZ, OUTPUT);

  myServo.attach(SERVO_PIN);
  myServo.write(LOCKED_ANGLE);

  delay(500);
}

void loop() {
  buttonState = digitalRead(BTN_PIN);

  if (buttonState == HIGH && lastBtn == LOW){
    ringDorbell();
  }

  lastBtn = buttonState;

  if (Serial.available() > 0){
    String msg = Serial.readStringUntil('\n');
    msg.trim();

    if (msg == CMD_OPEN){
      digitalWrite(LED_BUILTIN, HIGH);
      openDoor();
      delay(3000);
      closeDoor();
      digitalWrite(LED_BUILTIN, LOW);
    }
  }  
  delay(20);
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

void ringDorbell(){
  Serial.println("RING");
  tone(BUZZ, 1000, 300);
}
