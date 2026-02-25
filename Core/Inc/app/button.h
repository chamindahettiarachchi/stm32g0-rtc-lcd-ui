/*
 * button.h
 *
 *  Created on: Feb 25, 2026
 *      Author: chami
 */

//#ifndef INC_APP_BUTTON_H_
//#define INC_APP_BUTTON_H_
//
//
//
//#endif /* INC_APP_BUTTON_H_ */

#ifndef BUTTON_H
#define BUTTON_H

#include "stm32g0xx_hal.h"
#include <stdint.h>

typedef enum
{
    BTN_LEFT = 0,   // PA7
    BTN_UP,         // PA8
    BTN_MID,        // PA9
    BTN_RIGHT,      // PA10
    BTN_DOWN,       // PA11
    BTN_COUNT
} ButtonId_t;

void Buttons_Init(void);
void Buttons_Task(void);

// "pressed once" event (debounced + edge detected)
uint8_t Button_Pressed(ButtonId_t id);

#endif
