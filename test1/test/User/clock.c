#include "clock.h"

// ???delay_ms??
void delay_ms(uint32_t ms)
{
    volatile uint32_t i, j;
    for(i = 0; i < ms; i++)
        for(j = 0; j < DELAY_1MS_COUNT; j++)
            __NOP();
}

// ???delay_us??
void delay_us(uint32_t us)
{
    volatile uint32_t i, j;
    for(i = 0; i < us; i++)
        for(j = 0; j < DELAY_1US_COUNT; j++)
            __NOP();
}

void delay_1_5_us(uint32_t us)
{
    volatile uint32_t i, j;
    for(i = 0; i < us; i++)
        for(j = 0; j < DELAY_1_5US_COUNT; j++)
            __NOP();
}