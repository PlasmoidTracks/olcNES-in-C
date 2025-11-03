#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <stdint.h>
#include "raylib.h"

extern uint8_t CONTROLLER_STATE;
extern uint16_t CONTROLLER_SHIFT_REGISTER;

enum BUTTONS {BUTTON_A=1<<0, BUTTON_B=1<<1, BUTTON_SELECT=1<<2, BUTTON_START=1<<3, BUTTON_UP=1<<4, BUTTON_DOWN=1<<5, BUTTON_LEFT=1<<6, BUTTON_RIGHT=1<<7};

void ControllerStatusUpdate();

uint8_t ControllerStatusGet();

#endif
