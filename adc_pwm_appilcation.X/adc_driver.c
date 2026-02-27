#include <xc.h>

#include "adc_driver.h"

#define _XTAL_FREQ 6000000



void adc_init()
{
    ADCON1 = 0x8E;     // Configure AN0 (RA0) as analog, rest digital
    ADCON0 = 0x81;     // Select channel AN0, enable ADC module
    __delay_ms(10);    

}

unsigned int  adc_read(unsigned int long adc_volt) {

    unsigned int adc_high, adc_low;
 ADCON0 |= 0x04;           // Start ADC conversion by setting GO/DONE bit
        while(ADCON0 & 0x04);     // Wait until conversion is complete (GO/DONE becomes 0)

        adc_high = ADRESH;        // high byte of ADC result
        adc_low = ADRESL;         // low byte of ADC result

       return adc_volt = ((adc_high << 8) | adc_low); 

}
    
    


        
