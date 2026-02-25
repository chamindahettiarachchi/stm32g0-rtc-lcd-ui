/*
 * app.c
 *
 *  Created on: Feb 25, 2026
 *      Author: chami
 */

#include "App/app.h"
#include "App/button.h"
#include "App/rtc_ui.h"
#include "App/display.h"

static RTC_HandleTypeDef *s_hrtc = NULL;

void App_Init(RTC_HandleTypeDef *hrtc)
{
    s_hrtc = hrtc;

    Buttons_Init();
    Display_Init();
    RTC_UI_Init(s_hrtc);
}

void App_Task(void)
{
    Buttons_Task();

    RTC_UI_Task();

    // One place where we draw everything
    Display_Task();
}
