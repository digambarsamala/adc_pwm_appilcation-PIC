#include <xc.h>

#include "lcd_driver.h"

#define _XTAL_FREQ 6000000

void lcd_init()
{
    TRISB = TRISB& ~0X09;       // Set RC3 and RC0 as output
    TRISD = 0x00;       // Set PORTD as output (used for LCD data)
    PORTD = 0x00;
    PORTB = 0x00;
    lcd_command(0x30);
    __delay_ms(100);
    lcd_command(0x30);
    __delay_ms(100);
    lcd_command(0x30); 
    __delay_ms(100);
    lcd_command(0x38);   // Function set: 8-bit, 2-line display
    __delay_ms(100);  
    lcd_command(0x06); 
    __delay_ms(100);  
    lcd_command(0x0C);   // Display ON, cursor OFF
    __delay_ms(100);  
    lcd_command(0x01);   // Clear display
    __delay_ms(100);  
}

void lcd_command(unsigned char i)
{
    PORTB &= ~0x08;     // RS = 0 clear RB3 without affecting others
    PORTD = i;          
    PORTB |= 0x01;      // EN = 1  Enable high
    PORTB &= ~0x01;     // EN = 0  Enable low
    __delay_ms(10);     
}

void lcd_data(unsigned char i)
{
    PORTB |= 0x08;      // RS = 1   set RC3 without affecting other bits
    PORTD = i;          
    PORTB |= 0x01;      // EN = 1  Enable high
    PORTB &= ~0x01;     // EN = 0  Enable low
    __delay_ms(10);     
}

void lcd_number_convert(unsigned int i)
{
  
    int j = 1, s;
    unsigned int m;
    unsigned char k[5];
    m = i;

 

    // number conversion into characters
    while(m != 0)
    {
        s = m % 10;    // Get last digit
        k[j] = s;      // Store digit
        j++;
        m = m / 10;    // Remove last digit
    }
    k[j] = '\0';       
    j--;
    
    if(j == 3)       // If number has two digits
    {
         lcd_data(0x30 + k[3]);
        lcd_data(0x30 + k[2]);           //numbers converted into characters
        lcd_data(0x30 + k[1]);            
    }
    
    // Display two digits 
    else if(j == 2)       // If number has two digits
    {
        lcd_data(0x20);  
        lcd_data(0x30 + k[2]);           //numbers converted into characters
        lcd_data(0x30 + k[1]);            
    }
    else if(j == 1)              // If number has only one digit
    {
        lcd_data(0x20);  
        lcd_data(0x20);                   // Display space for tens digit
        lcd_data(0x30 + k[1]);            
    }
    
    lcd_command(0x83);
    lcd_data(0x76);     // Display 'v' character 
}