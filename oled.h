// OLED.h
#ifndef __OLED_H
#define __OLED_H

#include "stm32f10x.h"

#define OLED_SCL_PORT   GPIOB
#define OLED_SCL_PIN    (1 << 6)
#define OLED_SDA_PORT   GPIOB
#define OLED_SDA_PIN    (1 << 7)
#define OLED_I2C_ADDR   0x78

#define OLED_WIDTH      128
#define OLED_HEIGHT     64
#define OLED_PAGES      8

extern uint8_t oled_buffer[OLED_WIDTH * OLED_PAGES];

void OLED_GPIO_Config(void);
void OLED_Init(void);
void OLED_Clear(void);
void OLED_Update(void);
void OLED_DrawPixel(uint8_t x, uint8_t y);
void OLED_DrawChar(uint8_t x, uint8_t page, char c);
void OLED_DrawString(uint8_t x, uint8_t page, const char* str);
void OLED_DrawRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h);
void OLED_DrawCircle(uint8_t cx, uint8_t cy, uint8_t r);

void I2C_Start(void);
void I2C_Stop(void);
void I2C_Write(uint8_t data);
void SH1106_WriteCmd(uint8_t cmd);
void SH1106_WriteData(uint8_t data);

void delay_us(uint32_t us);
void delay_ms(uint32_t ms);

#endif