/*
 * st7567.c
 *
 *  Created on: Feb 17, 2026
 *      Author: chami
 */
#include "main.h"
#include "stm32g030xx.h"
#include "st7567.h"
#include "font6x8.h"

#define FONT_WIDTH 6
#define FONT_SPACING 1
/* -------- PIN CONFIG -------- */
#define LCD_PORT GPIOB


#define LCD_RST  GPIO_PIN_0
#define LCD_RS   GPIO_PIN_1
#define LCD_CS   GPIO_PIN_2
#define LCD_SDA  GPIO_PIN_3
#define LCD_SCK  GPIO_PIN_4

/* -------- PIN MACROS -------- */
                  // HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_RESET);
#define RS_HIGH()   (HAL_GPIO_WritePin(LCD_PORT,LCD_RS,GPIO_PIN_SET))
#define RS_LOW()    (HAL_GPIO_WritePin(LCD_PORT,LCD_RS,GPIO_PIN_RESET))

#define CS_HIGH()  (HAL_GPIO_WritePin(LCD_PORT,LCD_CS,GPIO_PIN_SET))
#define CS_LOW()    (HAL_GPIO_WritePin(LCD_PORT,LCD_CS,GPIO_PIN_RESET))

#define SDA_HIGH()  (HAL_GPIO_WritePin(LCD_PORT,LCD_SDA,GPIO_PIN_SET))
#define SDA_LOW()    (HAL_GPIO_WritePin(LCD_PORT,LCD_SDA,GPIO_PIN_RESET))

#define SCK_HIGH()  (HAL_GPIO_WritePin(LCD_PORT,LCD_SCK,GPIO_PIN_SET))
#define SCK_LOW()    (HAL_GPIO_WritePin(LCD_PORT,LCD_SCK,GPIO_PIN_RESET))

#define RST_HIGH() (HAL_GPIO_WritePin(LCD_PORT,LCD_RST,GPIO_PIN_SET))
#define RST_LOW()   (HAL_GPIO_WritePin(LCD_PORT,LCD_RST,GPIO_PIN_RESET))


/* -------- LOW LEVEL -------- */
static void lcd_write(uint8_t val, uint8_t isData)
{
    if (isData) RS_HIGH(); else RS_LOW();

    CS_LOW();
    for (uint8_t i = 0; i < 8; i++)
    {
        SCK_LOW();
        if (val & 0x80) SDA_HIGH(); else SDA_LOW();
        val <<= 1;
        SCK_HIGH();
    }
    CS_HIGH();
}

static void lcd_cmd(uint8_t cmd)   { lcd_write(cmd, 0); }
static void lcd_data(uint8_t data){ lcd_write(data, 1); }

/* -------- POSITION -------- */
static void lcd_set_pos(uint8_t x, uint8_t page)
{
    lcd_cmd(0xB0 | page);
    lcd_cmd(0x10 | (x >> 4));
    lcd_cmd(x & 0x0F);
}

/* -------- INIT -------- */
void lcd_init(void)
{


    RST_HIGH(); HAL_Delay(10);
    RST_LOW();  HAL_Delay(10);
    RST_HIGH(); HAL_Delay(10);

    lcd_cmd(0xE2);
    lcd_cmd(0x2C);
    lcd_cmd(0x2E);
    lcd_cmd(0x2F);
    lcd_cmd(0xF8); lcd_cmd(0x00);
    lcd_cmd(0x25);
    lcd_cmd(0x81); lcd_cmd(0x20);
    lcd_cmd(0xA2);
    lcd_cmd(0xC8);
    lcd_cmd(0xA0);
    lcd_cmd(0xA6);
    lcd_cmd(0xAF);
}

/* -------- CLEAR -------- */
void lcd_clear(void)
{
    for (uint8_t page = 0; page < 4; page++)
    {
        lcd_set_pos(0, page);
        for (uint8_t col = 0; col < 132; col++)
            lcd_data(0x00);
    }
}

/* -------- TEST -------- */
void lcd_test_fill(void)
{
    for (uint8_t page = 0; page < 4; page++)
    {
        lcd_set_pos(0, page);
        for (uint8_t col = 0; col < 132; col++)
            lcd_data(0xFF);
    }
}

/* -------- TEXT -------- */



/* -------- DRAW LETTER A (6x8) -------- */
void lcd_char_A(uint8_t x, uint8_t page)
{
    const uint8_t A_char[6] =
    {
        0x7E, //  ######
        0x11, // #    #
        0x11, // #    #
        0x11, // #    #
        0x7E, //  ######
        0x00
    };

    lcd_set_pos(x, page);
    for (uint8_t i = 0; i < 6; i++)
        lcd_data(A_char[i]);
}
/* -------- SMALL FONT (ONLY WHAT WE NEED) -------- */

/* -------- DRAW ONE CHARACTER -------- */
void lcd_char(uint8_t x, uint8_t page, char c)
{
    if (c < 32 || c > 127) c = ' ';

    lcd_set_pos(x, page);
   for (uint8_t i = 0; i < 6; i++)
    lcd_data(Font6x8[c - 32][i]);

lcd_data(0x00);   // spacing column

}


/* -------- DRAW STRING -------- */
void lcd_string(uint8_t x, uint8_t page, const char *s)
{
    while (*s)
    {
        if (x > 125) break;
        lcd_char(x, page, *s++);
        x += 7;
    }
}



