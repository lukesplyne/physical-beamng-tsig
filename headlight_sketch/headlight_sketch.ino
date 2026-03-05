//tsig
/*
[1][2]
[x][3]
*/

//1 to gnd
//2 grounded = left
//3 grounded = right

//headlights

/*
[1] [2] [3] [4]
[ 5 ][ 6 ][ x ]
*/

//1, 6 to gnd
//2 grounded = really low
//3 and 4 grounded = low
//only 4 grounded = high

//#include <Keyboard.h>
#include <Joystick.h> //https://github.com/MHeironimus/ArduinoJoystickLibrary

Joystick_ Joystick(0x03,0x04,
  5, 0,                  // Button Count, Hat Switch Count
  false, false, false,     // No X, Y, or Z Axis
  false, false, false,   // No Rx, Ry, or Rz
  false, false,          // No rudder or throttle
  false, false, false);  // No accelerator, brake, or steering

void setup() {
  Serial.begin(9600);
  for (int i = 1; i < 8; i++) {
    pinMode(i, INPUT_PULLUP);
  }

  Joystick.begin();
}

void loop() {
  if (digitalRead(4) == LOW && digitalRead(3) == LOW) {
    Serial.println("low beam");
    Joystick.setButton(3, 0);
    Joystick.setButton(4, 0);
    Joystick.setButton(2, 1);
  } else if (digitalRead(4) == LOW) {
    Serial.println("high beam");
    Joystick.setButton(2, 0);
    Joystick.setButton(4, 0);
    Joystick.setButton(3, 1);
  } else if (digitalRead(2) == LOW) {
    Serial.println("really low beam");
    Joystick.setButton(2, 0);
    Joystick.setButton(3, 0);
    Joystick.setButton(4, 1);
  } else {
    Serial.println("nothing");
    Joystick.setButton(2, 0);
    Joystick.setButton(3, 0);
    Joystick.setButton(4, 0);
  }

  if (digitalRead(7) == LOW) {
    Serial.print(" right");
    Joystick.setButton(1, 0);
    Joystick.setButton(0, 1);
  } else if (digitalRead(6) == LOW) {
    Serial.print(" left");
    Joystick.setButton(0, 0);
    Joystick.setButton(1, 1);
  } else {
    Serial.print(" nothing");
    Joystick.setButton(0, 0);
    Joystick.setButton(1, 0);
  }
}
