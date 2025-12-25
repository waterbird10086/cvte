#ifndef __POWER_H
#define __POWER_H

#include "at32f403a_407.h"

// LED????
#define POWER_PIN         GPIO_PINS_5
#define POWER_PORT        GPIOA

// DAC2_OUT2(PA5)???
#define DAC_CHANNEL     DAC2_SELECT       // DAC2??2
#define DAC_VREF        3300U             // DAC????(mV),3.3V=3300mV
#define DAC_MAX_VALUE   4095U             // 12?DAC???


// ?????(????)
void tmr2_init_for_dac(void);
void dac2_fixed_value_with_tmr_init(void);

#endif /* __LED_H */