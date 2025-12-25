#ifndef __LED_H
#define __LED_H

#include "at32f403a_407.h"

// LED????
#define LED_PIN         GPIO_PINS_12
#define LED_PORT        GPIOB

// ?????(????)
void GPIO_Init_LED(void);

#endif /* __LED_H */