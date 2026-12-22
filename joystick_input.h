#pragma once
#include <stdint.h>

#define AXIS_VER 0
#define AXIS_HOR 1
#define DEADZONE_PERCENT 0.25
#define JOYSTICK_MAX 1024

void joystick_init(void);
uint16_t read_ADC(int channel);
float get_stick_input(int axis, float deadzone);