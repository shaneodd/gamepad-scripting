// Simple example application that shows how to read four Arduino
// digital pins and map them to the USB Joystick library's hat switch.
//
// The digital pins 4, 5, 6, 7, 8, 9, 10, and 11 are grounded when
// they are pressed.
//
// Pin Mappings:
//   4 - Hat Switch #0 UP
//   5 - Hat Switch #0 RIGHT
//   6 - Hat Switch #0 DOWN
//   7 - Hat Switch #0 LEFT
//   8 - Hat Switch #1 UP
//   9 - Hat Switch #1 RIGHT
//  10 - Hat Switch #1 DOWN
//  11 - Hat Switch #1 LEFT
//
// NOTE: This sketch file is for use with Arduino Leonardo and
//       Arduino Micro only.
//
// by Matthew Heironimus
// 2016-05-30
//--------------------------------------------------------------------

#include <Joystick.h>

Joystick_ Joystick(JOYSTICK_DEFAULT_REPORT_ID, JOYSTICK_TYPE_GAMEPAD,
                   4, 1,                  // Button Count, Hat Switch Count
                   false, false, false,   // X and Y, but no Z Axis
                   false, false, false,   // No Rx, Ry, or Rz
                   false, false,          // No rudder or throttle
                   false, false, false);  // No accelerator, brake, or steering

int buttonPressTime = 100;
int buttonRelaxTime = 250;  //10 was in testing

int buttonState = 0;
int auxAButtonState = 0;
int aButton = 0;
int bButton = 1;
int xButton = 2;
int yButton = 3;
int upHat = 0;
int downHat = 180;
int rightHat = 90;
int leftHat = 270;
void setup() {

  pinMode(9, INPUT_PULLUP);
  pinMode(7, INPUT_PULLUP);


  // Initialize Joystick Library
  Joystick.begin();
  Joystick.setXAxisRange(-1, 1);
  Joystick.setYAxisRange(-1, 1);
}

// Last state of the buttons
int lastButtonState[5] = { 0, 0, 0, 0, 0 };
void loop() {
  auxAButtonState = digitalRead(9);
  if (auxAButtonState == LOW) {

    pressButton(0);
  }
  buttonState = digitalRead(7);
  if (buttonState == LOW) {

    // this is for setting up the controller in steam
    // pressButton(aButton);
    // pressButton(bButton);
    // pressButton(xButton);
    // pressButton(yButton);
    // pressHat(leftHat);
    // pressHat(rightHat);
    // pressHat(upHat);
    // pressHat(downHat);
    // delay(1000);

    // 
    pressButton(aButton);
    delay(5000);
    pressButton(aButton);
    pressButton(aButton);
    pressButton(aButton);
    pressHat(rightHat);
    pressButton(aButton);
    pressHat(leftHat);
    pressButton(aButton);
    pressHat(downHat);
    pressButton(aButton);
    pressHat(downHat);
    pressHat(downHat);
    pressButton(aButton);
    pressHat(downHat);
    pressHat(downHat);
    pressHat(downHat);
    pressHat(downHat);
    pressHat(downHat);
    pressHat(downHat);
    pressHat(downHat);
    pressButton(aButton);
    pressHat(rightHat);
    pressButton(aButton);
    pressHat(rightHat);
    pressButton(aButton);
    pressHat(downHat);
    pressHat(downHat);
    pressButton(aButton);
    pressHat(downHat);
    pressHat(downHat);
    pressHat(downHat);
    pressButton(aButton);
    pressHat(rightHat);
    pressButton(aButton);
    pressButton(yButton);
    pressButton(aButton);
    delay(5000);
    pressButton(aButton);
    pressButton(aButton);

    delay(5000);

  }
}

void pressButton(int button) {
  Joystick.setButton(button, 1);
  delay(buttonPressTime);
  Joystick.setButton(button, 0);
  delay(buttonRelaxTime);
}

void pressHat(int dir) {
  Joystick.setHatSwitch(0, dir);
  delay(buttonPressTime);
  Joystick.setHatSwitch(0, -1);
  delay(buttonRelaxTime);
}
