#ifndef I2C_LCD_H
#define I2C_LCD_H

#include "stm32f4xx_hal.h"

// Change this to 0x27<<1 if your screen doesn't work right away
#define SLAVE_ADDRESS_LCD 0x4E 

void lcd_init (void);
void lcd_send_cmd (char cmd);
void lcd_send_data (char data);
void lcd_send_string (char *str);
void lcd_clear (void);

#endif