#ifndef __ADC_H
#define __ADC_H

#include "at32f403a_407.h"
#include <stdio.h>

// ??????6,??6?ADC1??
extern  uint32_t adc1_ordinary_valuetab[];
extern  uint32_t dma1_trans_complete_flag;
extern  uint32_t conversion_times_index;

void gpio_config(void);
void dma_config(void);
void adc_config(void);
void DMA1_Channel1_IRQHandler(void);

#endif /* __ADC_H */