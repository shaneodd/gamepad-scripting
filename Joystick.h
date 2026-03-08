#ifndef JOYSTICK_H
#define JOYSTICK_H

// Minimal stub for Joystick library to allow compilation on boards without native USB HID support.
// Functions are no-ops; replace with actual library if available.

// Define uint8_t if not already defined
#ifndef __UINT8_T_DEFINED
typedef unsigned char uint8_t;
#define __UINT8_T_DEFINED
#endif


class Joystick {
public:
    static void begin() {}
    static void setXAxisRange(int min, int max) {}
    static void setYAxisRange(int min, int max) {}
    static void setButton(uint8_t button, uint8_t value) {}
    static void setXAxis(int val) {}
    static void setYAxis(int val) {}
};

#endif // JOYSTICK_H