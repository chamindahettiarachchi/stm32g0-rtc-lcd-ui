/*
 * button.c
 *
 *  Created on: Feb 25, 2026
 *      Author: chami
 */


#include "App/button.h"

// Your board buttons: active-low with pull-ups
static GPIO_TypeDef *BTN_PORT[BTN_COUNT] = {GPIOA, GPIOA, GPIOA, GPIOA, GPIOA};
static const uint16_t BTN_PIN[BTN_COUNT] =
{
    GPIO_PIN_7, GPIO_PIN_8, GPIO_PIN_9, GPIO_PIN_10, GPIO_PIN_11
};

static uint8_t  stableState[BTN_COUNT];      // 1=released, 0=pressed (active-low read inverted later)
static uint8_t  lastStableState[BTN_COUNT];
static uint32_t lastChangeTime[BTN_COUNT];
static uint8_t  pressedEvent[BTN_COUNT];

#define DEBOUNCE_MS  30

void Buttons_Init(void)
{
    for(int i=0;i<BTN_COUNT;i++)
    {
        // assume released at start
        stableState[i] = 1;
        lastStableState[i] = 1;
        lastChangeTime[i] = HAL_GetTick();
        pressedEvent[i] = 0;
    }
}

void Buttons_Task(void)
{
    uint32_t now = HAL_GetTick();

    for(int i=0;i<BTN_COUNT;i++)
    {
        // raw: pressed = 1 when pin reads 0 (active low)
        uint8_t rawPressed = (HAL_GPIO_ReadPin(BTN_PORT[i], BTN_PIN[i]) == GPIO_PIN_RESET) ? 1 : 0;
        uint8_t rawState = rawPressed ? 0 : 1; // 0 pressed, 1 released

        // if raw differs from stable, start debounce timer
        if(rawState != stableState[i])
        {
            if(now - lastChangeTime[i] >= DEBOUNCE_MS)
            {
                // accept change
                lastStableState[i] = stableState[i];
                stableState[i] = rawState;
                lastChangeTime[i] = now;

                // generate event on transition released->pressed
                if(lastStableState[i] == 1 && stableState[i] == 0)
                    pressedEvent[i] = 1;
            }
        }
        else
        {
            lastChangeTime[i] = now; // keep “armed”
        }
    }
}

uint8_t Button_Pressed(ButtonId_t id)
{
    if(id >= BTN_COUNT) return 0;

    if(pressedEvent[id])
    {
        pressedEvent[id] = 0;
        return 1;
    }
    return 0;
}
