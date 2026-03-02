#include "tm4c123gh6pm.h"
#include "clock.h"
#include <stdint.h>

#define IN *((volatile uint32_t*) (0x42000000 + (0x63fc * 32) + (4 * 4)))

int main(void)
{
    initSystemClockTo40Mhz();
    SYSCTL_RCGCGPIO_R |= 0x04;  // 0b00000100 for port c
    _delay_cycles(3);

    GPIO_PORTC_DIR_R &= ~0x10;  // 0b11101111, 0s are inputs, 1s are outputs. We only care that pin 4 is an input
    GPIO_PORTC_DEN_R |= 0x10;   // 0b00010000 set digital I/O's

    NVIC_ST_RELOAD_R = 0xFFFFFF;
    NVIC_ST_CTRL_R |= NVIC_ST_CTRL_ENABLE;

    volatile uint32_t t0;
    volatile uint32_t t1;
    volatile uint32_t t2;

    while(!IN);
    t0 = NVIC_ST_CURRENT_R;

    while(IN);
    t1 = NVIC_ST_CURRENT_R;

    while(!IN);
    t2 = NVIC_ST_CURRENT_R;

    volatile float duty = ((float)(t0-t1)/(float)(t0-t2)) * 100;
    volatile float period = ((float)t0 - t2) * 1/4000000;

    while(1);

	return 0;
}
