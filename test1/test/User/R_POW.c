#include "R_POW.h"
#include "clock.h"  // Provide delay_ms/clock related functions (if needed, can be adjusted)

/**
  * @brief  Initialize GPIO pins for 74HC164 shift register
  * @note   Configure DIN(PA15), CLK(PB3), MR(PB4) pins as output mode
  * @param  None
  * @retval None
  */
void GPIO_Init_R74HC164(void)
{
    gpio_init_type gpio_init_struct;
	
	// Step 1: Disable JTAG, retain SWD (release PB4 pin)
    crm_periph_clock_enable(CRM_IOMUX_PERIPH_CLOCK, TRUE); // Enable AFIO clock
    gpio_pin_remap_config(SWJTAG_GMUX_010, TRUE); // Disable JTAG, keep SWD
    
    // 1. Enable GPIO peripheral clock (GPIOB)
    crm_periph_clock_enable(CRM_GPIOB_PERIPH_CLOCK, TRUE);
    
    // 2. Configure DIN pin (PB9): output mode, push-pull, no pull-up/down
    gpio_default_para_init(&gpio_init_struct);
    gpio_init_struct.gpio_pins = HC164R_DIN_PIN;
    gpio_init_struct.gpio_mode = GPIO_MODE_OUTPUT;
    gpio_init_struct.gpio_out_type = GPIO_OUTPUT_PUSH_PULL;
    gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
    gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
    gpio_init(HC164R_PORT_B, &gpio_init_struct);
    
    // 3. Configure CLK pin (PB8): same as DIN pin configuration
    gpio_init_struct.gpio_pins = HC164R_CLK_PIN;
    gpio_init(HC164R_PORT_B, &gpio_init_struct);
    
    // 4. Initialize pin status: CLK low, DIN low (MR pin is ignored as required)
//    gpio_bits_reset(HC164R_PORT_B, HC164R_CLK_PIN); // Set CLK pin to low
//    gpio_bits_reset(HC164R_PORT_B, HC164R_DIN_PIN); // Set DIN pin to low
	
}

void GPIO_Init_R_ADC(void)
{
    gpio_init_type gpio_init_struct;
    
    // 1. Enable GPIO peripheral clock for GPIOA and GPIOB
    crm_periph_clock_enable(CRM_GPIOA_PERIPH_CLOCK, TRUE);
    crm_periph_clock_enable(CRM_GPIOB_PERIPH_CLOCK, TRUE);
    
    // 2. Configure R_DD_PIN (PA7): output mode, push-pull, no pull-up/down
    gpio_default_para_init(&gpio_init_struct);
    gpio_init_struct.gpio_pins = R_DD_PIN;          // PA7
    gpio_init_struct.gpio_mode = GPIO_MODE_OUTPUT;  // Output mode
    gpio_init_struct.gpio_out_type = GPIO_OUTPUT_PUSH_PULL; // Push-pull output
    gpio_init_struct.gpio_pull = GPIO_PULL_NONE;    // No pull-up/down
    gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER; // Strong drive
    gpio_init(R_PORT_A, &gpio_init_struct);         // Initialize GPIOA
    
    // 3. Configure R_HOLD_PIN (PB13): same configuration as PA7
    gpio_init_struct.gpio_pins = R_HOLD_PIN;        // PB13
    gpio_init(R_PORT_B, &gpio_init_struct);         // Initialize GPIOB
    
//    // 4. Initialize pin status to low (can be adjusted as needed)
    gpio_bits_set(R_PORT_A, R_DD_PIN);            // Set PA7 to low
    gpio_bits_reset(R_PORT_B, R_HOLD_PIN);          // Set PB13 to low
}

/**
  * @brief  Reset 74HC164 shift register (clear all data)
  * @note   MR pin operation is ignored as per requirements
  * @param  None
  * @retval None
  */
void HC164R_Reset(void)
{
    // MR pin operation is ignored (no action required)
    __NOP();__NOP();__NOP(); // NOP for compatibility with original logic
	HC164R_Send_Bit(0);
	HC164R_Send_Bit(0);
	HC164R_Send_Bit(0);
	HC164R_Send_Bit(0);
	HC164R_Send_Bit(0);
	HC164R_Send_Bit(0);
	HC164R_Send_Bit(0);
	HC164R_Send_Bit(0);
}

/**
  * @brief  Send single bit data to 74HC164
  * @note   Data is latched on CLK rising edge
  * @param  bit_data: 0 = send low level, non-0 = send high level
  * @retval None
  */
void HC164R_Send_Bit(uint8_t bit_data)
{
    // 1. Set DIN pin level (data setup before clock edge)
    if(bit_data)
        gpio_bits_set(HC164R_PORT_B, HC164R_DIN_PIN);
    else
        gpio_bits_reset(HC164R_PORT_B, HC164R_DIN_PIN);
    
    // 2. Generate CLK rising edge to latch data
    __NOP();__NOP();                     // Short delay for data stabilization
    gpio_bits_set(HC164R_PORT_B, HC164R_CLK_PIN);
    __NOP();__NOP();                     // Hold clock high for stable latching
    
    // 3. Set CLK pin back to low for next bit transmission
    gpio_bits_reset(HC164R_PORT_B, HC164R_CLK_PIN);
    __NOP();
}

/**
  * @brief  Send one byte (8 bits) to 74HC164
  * @note   Data is sent from MSB (bit7) to LSB (bit0)
  * @param  data: 8-bit data to be sent to 74HC164
  * @retval None
  */
void HC164R_Send_Byte(uint8_t data)
{
    uint8_t i;
    // Send 8 bits sequentially (MSB first)
    for(i = 0; i < 8; i++)
    {
        // Extract bit from MSB to LSB (bit7 -> bit0)
        HC164R_Send_Bit((data >> (7 - i)) & 0x01);
    }
}