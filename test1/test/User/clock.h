#ifndef __CLOCK_H
#define __CLOCK_H

#include "at32f403a_407.h"

// 72MHz???1ms???????
#define DELAY_1MS_COUNT 24000
#define DELAY_1US_COUNT 20
#define DELAY_1_5US_COUNT 30

// ?????(????)
void delay_ms(uint32_t ms);
void delay_us(uint32_t us);
void delay_1_5_us(uint32_t us);


#endif /* __CLOCK_H */