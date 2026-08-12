#ifndef LCD_H
#define LCD_H

#include "main.h"

/*
 * 16x4 HD44780-compatible LCD driver (4-bit mode)
 * Pinout (fixed to GPIOB on this project):
 *   RS -> PB9
 *   RW -> PB10   (kept permanently LOW, write-only usage)
 *   EN -> PB11
 *   D4 -> PB12
 *   D5 -> PB13
 *   D6 -> PB14
 *   D7 -> PB15
 */

void LCD_Init(void);
void LCD_Clear(void);
void LCD_SetCursor(uint8_t row, uint8_t col);
void LCD_Print(char *str);
void LCD_SendCommand(uint8_t cmd);
void LCD_SendData(uint8_t data);

#endif /* LCD_H */
