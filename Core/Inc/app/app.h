/*
 * app.h
 *
 *  Created on: Feb 25, 2026
 *      Author: chami
 */

//#ifndef INC_APP_APP_H_
//#define INC_APP_APP_H_
//
//
//
//#endif /* INC_APP_APP_H_ */

#ifndef APP_H
#define APP_H

#include "stm32g0xx_hal.h"   // or just "main.h" if you prefer

void App_Init(RTC_HandleTypeDef *hrtc);
void App_Task(void);

#endif
