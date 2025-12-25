#include "74138.h"

// 74HC138 ???????(??LED?????)
void GPIO_Init_74HC138(void)
{
    gpio_init_type gpio_init_struct;
    
    // 1. ??GPIO??(PA8+PB5/6/7)
    crm_periph_clock_enable(CRM_GPIOA_PERIPH_CLOCK, TRUE);
    crm_periph_clock_enable(CRM_GPIOB_PERIPH_CLOCK, TRUE);
    
    // 2. ?????? PA8(????,????,???)
    gpio_default_para_init(&gpio_init_struct);
    gpio_init_struct.gpio_pins = HC138_T_EA_PIN;
    gpio_init_struct.gpio_mode = GPIO_MODE_OUTPUT;
    gpio_init_struct.gpio_out_type = GPIO_OUTPUT_PUSH_PULL;
    gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
    gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
    gpio_init(HC138_PORT_A, &gpio_init_struct);
    
    // 3. ?????? PB5/PB6/PB7(???????)
    gpio_init_struct.gpio_pins = HC138_A0_PIN | HC138_A1_PIN | HC138_A2_PIN;
    gpio_init(HC138_PORT_B, &gpio_init_struct);
    
    // 4. ????:??????(?????),??????(????0)
    gpio_bits_set(HC138_PORT_A, HC138_T_EA_PIN);  // ????(???)
    gpio_bits_reset(HC138_PORT_B, HC138_A0_PIN | HC138_A1_PIN | HC138_A2_PIN);
}

// 74HC138 ??????(??/????????)
// addr:0~7(?????000~111)
void HC138_Set_Address(uint8_t addr)
{
    // ????:????0~7???
    if(addr > 7) return;
    
    // ????A0/A1/A2??(0=??,1=??)
    // A0:addr?0?
    if(addr & 0x01)
        gpio_bits_set(HC138_PORT_B, HC138_A0_PIN);
    else
        gpio_bits_reset(HC138_PORT_B, HC138_A0_PIN);
    
    // A1:addr?1?
    if(addr & 0x02)
        gpio_bits_set(HC138_PORT_B, HC138_A1_PIN);
    else
        gpio_bits_reset(HC138_PORT_B, HC138_A1_PIN);
    
    // A2:addr?2?
    if(addr & 0x04)
        gpio_bits_set(HC138_PORT_B, HC138_A2_PIN);
    else
        gpio_bits_reset(HC138_PORT_B, HC138_A2_PIN);
}
