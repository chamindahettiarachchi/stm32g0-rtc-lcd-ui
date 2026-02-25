#ifndef RTC_UI_H
#define RTC_UI_H

#include "stm32g0xx_hal.h"
#include <stdint.h>

typedef enum
{
    MODE_NORMAL = 0,
    MODE_EDIT
} SystemMode_t;

typedef enum
{
    FIELD_HOUR = 0,
    FIELD_MIN,
    FIELD_DATE,
    FIELD_MONTH,
    FIELD_YEAR,
    FIELD_MAX
} RTC_Field_t;

void RTC_UI_Init(RTC_HandleTypeDef *hrtc);
void RTC_UI_Task(void);

// getters for display layer
SystemMode_t RTC_UI_Mode(void);
RTC_Field_t  RTC_UI_Field(void);
uint8_t      RTC_UI_BlinkVisible(void);

void RTC_UI_GetView(RTC_TimeTypeDef *t, RTC_DateTypeDef *d);

#endif
