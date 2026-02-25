#include "App/rtc_ui.h"
#include "App/button.h"

static RTC_HandleTypeDef *s_hrtc = NULL;

static SystemMode_t sysMode = MODE_NORMAL;
static RTC_Field_t  editField = FIELD_HOUR;

static RTC_TimeTypeDef gTime;
static RTC_DateTypeDef gDate;

static RTC_TimeTypeDef editTime;
static RTC_DateTypeDef editDate;

static uint32_t blinkPrev = 0;
static uint8_t  blinkVisible = 1;

void RTC_UI_Init(RTC_HandleTypeDef *hrtc)
{
    s_hrtc = hrtc;
}

void RTC_UI_Task(void)
{
    uint32_t now = HAL_GetTick();

    /* -------- Blink engine -------- */
    if(now - blinkPrev >= 500)
    {
        blinkVisible ^= 1;
        blinkPrev = now;
    }

    /* -------- MODE BUTTON -------- */
    if(Button_Pressed(BTN_MID))
    {
        if(sysMode == MODE_NORMAL)
        {
            HAL_RTC_GetTime(s_hrtc, &editTime, RTC_FORMAT_BIN);
            HAL_RTC_GetDate(s_hrtc, &editDate, RTC_FORMAT_BIN);

            sysMode = MODE_EDIT;
            editField = FIELD_HOUR;
        }
        else
        {
            HAL_RTC_SetTime(s_hrtc, &editTime, RTC_FORMAT_BIN);
            HAL_RTC_SetDate(s_hrtc, &editDate, RTC_FORMAT_BIN);

            sysMode = MODE_NORMAL;
        }
    }

    /* -------- FIELD SELECT -------- */
    if(sysMode == MODE_EDIT)
    {
        if(Button_Pressed(BTN_RIGHT))
        {
            editField++;
            if(editField >= FIELD_MAX)
                editField = 0;
        }

        if(Button_Pressed(BTN_LEFT))
        {
            if(editField == 0)
                editField = FIELD_MAX - 1;
            else
                editField--;
        }

        /* -------- VALUE CHANGE -------- */
        if(Button_Pressed(BTN_UP))
        {
            switch(editField)
            {
                case FIELD_HOUR:
                    editTime.Hours = (editTime.Hours + 1) % 24;
                    break;

                case FIELD_MIN:
                    editTime.Minutes = (editTime.Minutes + 1) % 60;
                    break;

                case FIELD_DATE:
                    editDate.Date = (editDate.Date % 31) + 1;
                    break;

                case FIELD_MONTH:
                    editDate.Month = (editDate.Month % 12) + 1;
                    break;

                case FIELD_YEAR:
                    editDate.Year = (editDate.Year + 1) % 100;
                    break;

                default:
                    break;
            }
        }

        if(Button_Pressed(BTN_DOWN))
        {
            switch(editField)
            {
                case FIELD_HOUR:
                    editTime.Hours = (editTime.Hours == 0) ? 23 : editTime.Hours - 1;
                    break;

                case FIELD_MIN:
                    editTime.Minutes = (editTime.Minutes == 0) ? 59 : editTime.Minutes - 1;
                    break;

                case FIELD_DATE:
                    editDate.Date = (editDate.Date == 1) ? 31 : editDate.Date - 1;
                    break;

                case FIELD_MONTH:
                    editDate.Month = (editDate.Month == 1) ? 12 : editDate.Month - 1;
                    break;

                case FIELD_YEAR:
                    editDate.Year = (editDate.Year == 0) ? 99 : editDate.Year - 1;
                    break;

                default:
                    break;
            }
        }
    }

    /* -------- NORMAL MODE READ -------- */
    if(sysMode == MODE_NORMAL)
    {
        HAL_RTC_GetTime(s_hrtc, &gTime, RTC_FORMAT_BIN);
        HAL_RTC_GetDate(s_hrtc, &gDate, RTC_FORMAT_BIN);
    }
}

SystemMode_t RTC_UI_Mode(void)
{
    return sysMode;
}

RTC_Field_t RTC_UI_Field(void)
{
    return editField;
}

uint8_t RTC_UI_BlinkVisible(void)
{
    return blinkVisible;
}

void RTC_UI_GetView(RTC_TimeTypeDef *t, RTC_DateTypeDef *d)
{
    if(sysMode == MODE_NORMAL)
    {
        *t = gTime;
        *d = gDate;
    }
    else
    {
        *t = editTime;
        *d = editDate;
    }
}
