#include "lcd.h"

/* DDRAM row start addresses for a 16-column, 4-row HD44780-family display.
 * The controller only understands 2 physical lines internally; rows 3 and 4
 * are really a continuation of rows 1 and 2's memory, offset by the column
 * width. This is standard behavior for 16x4 modules (LM041L included). */
static const uint8_t row_offsets[4] = {0x00, 0x40, 0x10, 0x50};

/* Rough, uncalibrated busy-wait delay in microseconds.
 * HD44780 timing has generous margins (most commands need >=37us,
 * clear/home need >=1.52ms), so precision here isn't critical -
 * this loop is deliberately generous rather than tightly tuned. */
static void delay_us(uint32_t us)
{
    volatile uint32_t count = us * 8;
    while (count--) { }
}

/* Pulses EN high then low, latching whatever is currently on D4-D7 */
static void LCD_PulseEnable(void)
{
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11, GPIO_PIN_SET);
    delay_us(1);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11, GPIO_PIN_RESET);
    delay_us(100);
}

/* Writes a single 4-bit nibble to D4-D7 (PB12-PB15) and latches it */
static void LCD_Write4Bits(uint8_t nibble)
{
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, (nibble & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, (nibble & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, (nibble & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, (nibble & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET);

    LCD_PulseEnable();
}

/* Sends a full byte as two 4-bit nibbles (high nibble first), with RS
 * already set by the caller (LCD_SendCommand / LCD_SendData) */
static void LCD_Write8Bits(uint8_t value)
{
    LCD_Write4Bits(value >> 4);
    LCD_Write4Bits(value & 0x0F);
}

void LCD_SendCommand(uint8_t cmd)
{
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, GPIO_PIN_RESET); /* RS=0 -> command */
    LCD_Write8Bits(cmd);
    delay_us(50);
}

void LCD_SendData(uint8_t data)
{
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, GPIO_PIN_SET);   /* RS=1 -> data */
    LCD_Write8Bits(data);
    delay_us(50);
}

void LCD_Clear(void)
{
    LCD_SendCommand(0x01);
    delay_us(2000); /* clear/home need extra settling time */
}

void LCD_SetCursor(uint8_t row, uint8_t col)
{
    if (row > 3) row = 3;
    LCD_SendCommand(0x80 | (row_offsets[row] + col));
}

void LCD_Print(char *str)
{
    while (*str)
    {
        LCD_SendData((uint8_t)*str);
        str++;
    }
}

void LCD_Init(void)
{
    /* RW (PB10) stays LOW for the entire driver lifetime - set once at
     * GPIO init time (MX_GPIO_Init already resets it low), never touched
     * here since this driver only ever writes to the LCD. */

    delay_us(40000); /* wait >40ms after power-up before talking to the LCD */

    /* HD44780 4-bit init sequence: force the controller into a known
     * state regardless of what it powered up in, then switch to 4-bit */
    LCD_Write4Bits(0x03);
    delay_us(4500);
    LCD_Write4Bits(0x03);
    delay_us(4500);
    LCD_Write4Bits(0x03);
    delay_us(150);
    LCD_Write4Bits(0x02); /* now actually select 4-bit mode */

    LCD_SendCommand(0x28); /* function set: 4-bit, 2-line, 5x8 font */
    LCD_SendCommand(0x08); /* display off */
    LCD_SendCommand(0x01); /* clear display */
    delay_us(2000);
    LCD_SendCommand(0x06); /* entry mode: increment cursor, no shift */
    LCD_SendCommand(0x0C); /* display on, cursor off, blink off */
}
