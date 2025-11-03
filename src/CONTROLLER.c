#include "CONTROLLER.h"

uint8_t CONTROLLER_STATE = 0x00;
uint16_t CONTROLLER_SHIFT_REGISTER = 0x0000;

void ControllerStatusUpdate(){
    CONTROLLER_STATE = 0x00;
    if (IsKeyDown(KEY_A)){
        CONTROLLER_STATE |= BUTTON_LEFT;
    }
    if (IsKeyDown(KEY_S)){
        CONTROLLER_STATE |= BUTTON_DOWN;
    }
    if (IsKeyDown(KEY_D)){
        CONTROLLER_STATE |= BUTTON_RIGHT;
    }
    if (IsKeyDown(KEY_W)){
        CONTROLLER_STATE |= BUTTON_UP;
    }
    if (IsKeyDown(KEY_P)){
        CONTROLLER_STATE |= BUTTON_START;
    }
    if (IsKeyDown(KEY_O)){
        CONTROLLER_STATE |= BUTTON_SELECT;
    }
    if (IsKeyDown(KEY_H)){
        CONTROLLER_STATE |= BUTTON_A;
    }
    if (IsKeyDown(KEY_J)){
        CONTROLLER_STATE |= BUTTON_B;
    }
}

uint8_t ControllerStatusGet(){
    uint8_t tmp = CONTROLLER_SHIFT_REGISTER & 0x01;
    CONTROLLER_SHIFT_REGISTER = CONTROLLER_SHIFT_REGISTER >> 1;
    return tmp;
}
