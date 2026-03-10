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
#include <SPI.h>
#include <SD.h>

Joystick_ Joystick(JOYSTICK_DEFAULT_REPORT_ID, JOYSTICK_TYPE_GAMEPAD,
                   4, 1,                  // Button Count, Hat Switch Count
                   false, false, false,   // X and Y, but no Z Axis
                   false, false, false,   // No Rx, Ry, or Rz
                   false, false,          // No rudder or throttle
                   false, false, false);  // No accelerator, brake, or steering

int buttonPressTime = 100;
int buttonRelaxTime = 250;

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

const int chipSelect = 4;

void setup() {
  pinMode(9, INPUT_PULLUP);
  pinMode(7, INPUT_PULLUP);

  Serial.begin(9600);
  while (!Serial) {
    ;
  }

  Serial.print("Initializing SD card...");

  if (!SD.begin(chipSelect)) {
    Serial.println("Card failed, or not present");
    while (1) {
      delay(100);
    }
  }
  Serial.println("card initialized.");

  Joystick.begin();
  Joystick.setXAxisRange(-1, 1);
  Joystick.setYAxisRange(-1, 1);
}

void loop() {
  auxAButtonState = digitalRead(9);
  if (auxAButtonState == LOW) {
    pressButton(0);
  }
  buttonState = digitalRead(7);
  if (buttonState == LOW) {
    runScript();
  }
}

void runScript() {
  File scriptFile = SD.open("script.txt");
  if (!scriptFile) {
    Serial.println("Failed to open script.txt");
    return;
  }

  while (scriptFile.available()) {
    String line = scriptFile.readStringUntil('\n');
    line.trim();
    
    if (line.length() > 0) {
      if (line.startsWith("BUTTON_A")) {
        pressButton(aButton);
      } else if (line.startsWith("BUTTON_B")) {
        pressButton(bButton);
      } else if (line.startsWith("BUTTON_X")) {
        pressButton(xButton);
      } else if (line.startsWith("BUTTON_Y")) {
        pressButton(yButton);
      } else if (line.startsWith("HAT_UP")) {
        pressHat(upHat);
      } else if (line.startsWith("HAT_DOWN")) {
        pressHat(downHat);
      } else if (line.startsWith("HAT_LEFT")) {
        pressHat(leftHat);
      } else if (line.startsWith("HAT_RIGHT")) {
        pressHat(rightHat);
      } else if (line.startsWith("PAUSE")) {
        int pauseTime = line.substring(6).toInt();
        delay(pauseTime);
      }
    }
    delay(10);
  }

  scriptFile.close();
  Serial.println("Script complete");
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
