#include <Servo.h>

Servo horizontalServo1;  // Servo for horizontal movement
Servo horizontalServo2;  // Servo for horizontal movement
Servo verticalServo1;    // Servo for vertical movement
Servo verticalServo2;    // Servo for vertical movement

const int switchPin = 3;
const int ledPin = 13;

unsigned long previousMillis = 0;      // will store last time the variable was updated
unsigned long previousStopMillis = 0;  // will store last time the variable was updated
long interval = 10000;                 // interval at which to update the variable (in milliseconds)
const long verticalInterval = 3000;    // interval at which to update the variable (in milliseconds)
const long horizontalInterval = 5000;  // interval at which to update the variable (in milliseconds)
const long stopInterval = 10000;       // interval at which to update the variable (in milliseconds)
int state = 1;                         // the variable to be updated
int lastSwitchState = LOW;             // variable to keep track of the last switch state

int runOnlyOnceFlag = 0;

void setup() {
  pinMode(switchPin, INPUT);
  pinMode(ledPin, OUTPUT);

  horizontalServo1.attach(5);   // Attach servo to pin 5
  horizontalServo2.attach(10);  // Attach servo to pin 10
  verticalServo1.attach(9);     // Attach servo to pin 9
  verticalServo2.attach(11);    // Attach servo to pin 11

  // Serial.begin(115200);
}

void loop() {

  if (runOnlyOnceFlag == 0) {

    unsigned long currentMillis = millis();

    int switchState = digitalRead(switchPin);

    if (switchState != lastSwitchState) {
      // Switch state changed, reset millis and state
      previousMillis = currentMillis;
      state = 1;
      lastSwitchState = switchState;
    }

    // check if one second has passed
    if (currentMillis - previousMillis >= interval) {
      // save the last time the variable was updated
      previousMillis = currentMillis;

      // update the variable
      state = (state % 8) + 1;
    }

    if (digitalRead(switchPin) == HIGH) {
      switch (state) {
        case 1:  // code to be executed if n = 1;
          interval = stopInterval;
          stopMotor();
          break;
        case 2:  // code to be executed if n = 2;
          interval = verticalInterval;
          verticalThrust();
          break;
        case 3:
          interval = horizontalInterval;
          horizontalThrust();
          break;
        case 4:
          interval = stopInterval;
          stopMotor();
          break;
        case 5:  // code to be executed if n = 2;
          interval = verticalInterval;
          verticalThrust();
          break;
        case 6:  // code to be executed if n = 2;
          interval = 1000;
          stopMotor();
          break;
        case 7:  // code to be executed if n = 2;
          interval = verticalInterval;
          invertedVerticalThrust();
          break;
        case 8:
          interval = stopInterval;
          stopMotor();
          runOnlyOnceFlag = 1;
          break;
        default:  // code to be executed if n doesn't match any cases
          stopMotor();
      }
    } else if (digitalRead(switchPin) == LOW) {
      runOnlyOnceFlag = 0;
      stopMotor();
    }
  } else {
    stopMotor();
  }
  if (digitalRead(switchPin) == LOW) {
    runOnlyOnceFlag = 0;
  }
}

void verticalThrust() {
  verticalServo1.writeMicroseconds(1250);    // 20% throttle
  verticalServo2.writeMicroseconds(1750);    // 20% throttle
  horizontalServo1.writeMicroseconds(1500);  // Stop
  horizontalServo2.writeMicroseconds(1500);  // Stop
}

void invertedVerticalThrust() {
  verticalServo1.writeMicroseconds(1250);    // 20% throttle
  verticalServo2.writeMicroseconds(1750);    // 20% throttle
  horizontalServo1.writeMicroseconds(1500);  // Stop
  horizontalServo2.writeMicroseconds(1500);  // Stop
}

void horizontalThrust() {
  horizontalServo1.writeMicroseconds(1250);  // 20% throttle
  horizontalServo2.writeMicroseconds(1750);  // 20% throttle
  verticalServo1.writeMicroseconds(1500);    // Stop
  verticalServo2.writeMicroseconds(1500);    // Stop
}

void stopMotor() {
  static unsigned long blinkMillis = 0;
  static boolean ledState = LOW;

  unsigned long currentMillis = millis();

  if (currentMillis - blinkMillis >= 200) {  // Blink every 500 milliseconds
    blinkMillis = currentMillis;
    ledState = !ledState;
    digitalWrite(ledPin, ledState);
  }

  verticalServo1.writeMicroseconds(1500);    // Stop
  verticalServo2.writeMicroseconds(1500);    // Stop
  horizontalServo1.writeMicroseconds(1500);  // Stop
  horizontalServo2.writeMicroseconds(1500);  // Stop
}
