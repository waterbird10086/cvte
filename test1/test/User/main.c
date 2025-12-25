#include "at32f403a_407.h"              // Device header
#include "at32f403a_407_clock.h"
#include <stdio.h>
#include "clock.h"
#include "LED.h"
#include "USART.h"
#include "POWER.h"
#include "74138.h"
#include "74164.h"
#include "ADC.h"
#include "R_POW.h"

__IO uint32_t time_cnt = 0;

uint32_t get_system_clock_mhz(void)
{
    uint32_t sysclk_freq = 0;
    crm_clocks_freq_type crm_clocks;
    
    // 读取当前CRM时钟配置（AT32官方库函数）
    crm_clocks_freq_get(&crm_clocks);
    
    // 获取系统时钟频率（转换为MHz）
    sysclk_freq = crm_clocks.sclk_freq / 1000000;
    
    return sysclk_freq;
}



int main(void)
{
	uint16_t adc_raw_value,sysclk_mhz;
    float adc_voltage;
	
	system_clock_config();
	// 先初始化定时器2
    tmr2_init_for_dac();
    // 再初始化DAC2（关联定时器2但关闭触发）
    dac2_fixed_value_with_tmr_init();
	uart_print_init(115200);
	
	sysclk_mhz = get_system_clock_mhz();
	printf("usart printf counter: %u\r\n", sysclk_mhz);
	
    // 初始化LED引脚
    GPIO_Init_LED();
	GPIO_Init_74HC138();
	// 初始化74HC164
    GPIO_Init_74HC164();
    
    // 复位寄存器（清空初始数据）
//    HC164_Reset();
	gpio_bits_reset(HC164_PORT_B, HC164_MR_PIN);
	
//	/* output a message on hyperterminal using printf function */
	printf("usart printf example: retarget the c library printf function to the usart\r\n");
//	gpio_bits_set(POWER_PORT, POWER_PIN);
//	
	gpio_bits_set(HC138_PORT_A, HC138_T_EA_PIN);
	HC138_Set_Address(0);
	
	// 自定义CLK跳变次数：仅发送1位数据
	HC164_Send_Bit(1);
	
	nvic_priority_group_config(NVIC_PRIORITY_GROUP_4);
	uart_print_init(115200);
	gpio_config();
	dma_config();
	adc_config();
	/* enable DMA after ADC activation */
	dma_channel_enable(DMA1_CHANNEL1, TRUE);
	
	GPIO_Init_R74HC164();
	GPIO_Init_R_ADC();
	HC164R_Reset();
	HC164R_Send_Bit(1);
	HC164R_Send_Bit(0);

	uint32_t m = 0;
    // 主循环：LED闪烁
	while(1)
	{
//		HC164R_Reset();
//		HC164R_Send_Bit(1);
		
		// 核心改动：每轮循环翻转LED电平（替代原有的先亮后灭）
		gpio_bits_toggle(LED_PORT, LED_PIN);
		
		
		
//		gpio_bits_set(R_PORT_A, R_DD_PIN);            
//		gpio_bits_reset(R_PORT_B, R_HOLD_PIN);   
		
		// 原有HC138操作逻辑（保持不变）
		for(uint32_t i = 0; i < 7; i++)
		{
			
			HC164_Reset();
			gpio_bits_reset(HC164_PORT_B, HC164_MR_PIN);
			HC164_Send_Bit(1);
			for(uint32_t k = 0; k < 1; k++)
			{
				for(uint32_t j = 4; j < 5; j++)
				{
					gpio_bits_reset(R_PORT_A, R_DD_PIN);            
					gpio_bits_set(R_PORT_B, R_HOLD_PIN);
					
					gpio_bits_reset(HC138_PORT_A, HC138_T_EA_PIN);
					delay_us(1);
					
					gpio_bits_set(R_PORT_A, R_DD_PIN);            
					gpio_bits_reset(R_PORT_B, R_HOLD_PIN);

					/* ordinary software start conversion */
					adc_ordinary_software_trigger_enable(ADC1, TRUE);					
					
					gpio_bits_set(HC138_PORT_A, HC138_T_EA_PIN);
					
					/* wait conversion end */
					
//					while(conversion_times_index == dma1_trans_complete_flag)
//					{
//					}
					if(m>50000)
					{
						m = 0;
						conversion_times_index = dma1_trans_complete_flag;
//						// 简化版打印逻辑（无需定义多个float变量）
//						printf("conversion_times_index = %d\r\n", conversion_times_index);
//						printf("PA0 voltage: %u  ", (adc1_ordinary_valuetab[0] & 0xFFFF));
//						printf("PA1 voltage: %u  ", (adc1_ordinary_valuetab[1] & 0xFFFF));
//						printf("PA2 voltage: %u \r\n", (adc1_ordinary_valuetab[2] & 0xFFFF));
//						printf("PA3 voltage: %u  ", (adc1_ordinary_valuetab[3] & 0xFFFF));
//						printf("PA4 voltage: %u  ", (adc1_ordinary_valuetab[5] & 0xFFFF));
//						printf("PA6 voltage: %u \r\n", (adc1_ordinary_valuetab[4] & 0xFFFF));
//						printf("TX:%d  * %d\r\n",k,j);
//						printf("\r\n");
						printf("ADC0:%u,%u,%u,%u,%u,%u\r\n",
					   adc1_ordinary_valuetab[0] & 0xFFFF,  // PA0 (ADC0)
					   adc1_ordinary_valuetab[1] & 0xFFFF,  // PA1 (ADC1)
					   adc1_ordinary_valuetab[2] & 0xFFFF,  // PA2 (ADC2)
					   adc1_ordinary_valuetab[3] & 0xFFFF,  // PA3 (ADC3)
					   adc1_ordinary_valuetab[5] & 0xFFFF,  // PA4 (ADC4)
					   adc1_ordinary_valuetab[4] & 0xFFFF); // PA6 (ADC6)
					}
					m++;
					delay_1_5_us(1);
					HC138_Set_Address(j);
					
					
				}
				HC164_Send_Bit(0);
				
			}
//			HC164R_Send_Bit(0);
//			printf("RX:%d \r\n",i);
			
		}
		
//		gpio_bits_reset(R_PORT_A, R_DD_PIN);            
//		gpio_bits_set(R_PORT_B, R_HOLD_PIN); 
		
//		gpio_bits_set(R_PORT_A, R_DD_PIN);            
//		gpio_bits_set(R_PORT_B, R_HOLD_PIN);
		// 打印计数信息
//		printf("usart printf counter: %u\r\n", time_cnt++);
		

        
	}
}

