/*
 * display.c
 *
 *  Created on: Feb 25, 2026
 *      Author: chami
 */


#include "App/display.h"
#include "App/rtc_ui.h"
#include "st7567.h"
#include <stdio.h>
#include <string.h>

void Display_Init(void)
{
    lcd_init();
    lcd_clear();
}

static void make_time_line(char *out, RTC_TimeTypeDef *t, SystemMode_t mode, RTC_Field_t field, uint8_t visible)
{
    // default full time
    sprintf(out, "%02d:%02d:%02d", t->Hours, t->Minutes, t->Seconds);

    if(mode == MODE_EDIT && !visible)
    {
        // hide selected part
        switch(field)
        {
            case FIELD_HOUR:
                sprintf(out, "  :%02d:%02d", t->Minutes, t->Seconds);
                break;
            case FIELD_MIN:
                sprintf(out, "%02d:  :%02d", t->Hours, t->Seconds);
                break;
            default:
                // seconds not editable in our list, keep normal
                break;
        }
    }
}

static void make_date_line(char *out, RTC_DateTypeDef *d, SystemMode_t mode, RTC_Field_t field, uint8_t visible)
{
    sprintf(out, "%02d/%02d/20%02d", d->Date, d->Month, d->Year);

    if(mode == MODE_EDIT && !visible)
    {
        switch(field)
        {
            case FIELD_DATE:
                sprintf(out, "  /%02d/20%02d", d->Month, d->Year);
                break;
            case FIELD_MONTH:
                sprintf(out, "%02d/  /20%02d", d->Date, d->Year);
                break;
            case FIELD_YEAR:
                sprintf(out, "%02d/%02d/20  ", d->Date, d->Month);
                break;
            default:
                break;
        }
    }
}

void Display_Task(void)
{
    RTC_TimeTypeDef t;
    RTC_DateTypeDef d;

    RTC_UI_GetView(&t, &d);

    SystemMode_t mode = RTC_UI_Mode();
    RTC_Field_t  field = RTC_UI_Field();
    uint8_t      visible = RTC_UI_BlinkVisible();

    char line1[20];
    char line2[20];
    char line3[20];

    make_time_line(line1, &t, mode, field, visible);
    make_date_line(line2, &d, mode, field, visible);

    if(mode == MODE_NORMAL) strcpy(line3, "MODE: NORMAL");
    else                   strcpy(line3, "MODE: EDIT  ");

    lcd_string(0, 0, line1);
    lcd_string(0, 2, line2);
    lcd_string(0, 4, line3);
}
