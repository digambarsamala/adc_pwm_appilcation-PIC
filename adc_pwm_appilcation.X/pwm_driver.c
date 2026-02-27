#include <xc.h>

#include "pwm_driver.h"

void pwm_init(void) {
    TRISC = 0x00;        // CCP1 (RC2) as output
    CCP1CON = 0x0C;    // PWM mode
    T2CON = 0x06;      // Timer2 ON, prescaler 16
    PR2 = 0x5E;        // Set period
}

void pwm_set_duty(unsigned int duty) {
    unsigned int pwm_value = duty;   // already scaled externally (0?338)
    CCPR1L = pwm_value >> 2;
    CCP1CON = (CCP1CON & 0xCF) | ((pwm_value & 0x03) << 4);
}