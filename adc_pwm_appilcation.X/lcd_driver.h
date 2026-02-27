#ifndef _LCD_DRIVER_H
#define _LCD_DRIVER_H

void lcd_init();
void lcd_command(unsigned char i);
void lcd_data(unsigned char i);
void lcd_number_convert(unsigned int i);

#endif