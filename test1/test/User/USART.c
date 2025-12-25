#include "USART.h"

void uart_print_init(uint32_t baudrate)
{
  gpio_init_type gpio_init_struct;

  /* enable the uart and gpio clock */
  crm_periph_clock_enable(PRINT_UART_CRM_CLK, TRUE);
  crm_periph_clock_enable(PRINT_UART_TX_GPIO_CRM_CLK, TRUE);

  gpio_default_para_init(&gpio_init_struct);

  /* configure the uart tx pin */
  gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
  gpio_init_struct.gpio_out_type  = GPIO_OUTPUT_PUSH_PULL;
  gpio_init_struct.gpio_mode = GPIO_MODE_MUX;
  gpio_init_struct.gpio_pins = PRINT_UART_TX_PIN;
  gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
  gpio_init(PRINT_UART_TX_GPIO, &gpio_init_struct);

  /* configure uart param */
  usart_init(PRINT_UART, baudrate, USART_DATA_8BITS, USART_STOP_1_BIT);
  usart_transmitter_enable(PRINT_UART, TRUE);
  usart_enable(PRINT_UART, TRUE);
}

// ???fputc?USART1,printf?????
int fputc(int ch, FILE *f)
{
    // ???????????
    while(usart_flag_get(USART1, USART_TDBE_FLAG) == RESET);
    // ????(?????uint8_t)
    usart_data_transmit(USART1, (uint8_t)ch);
    return ch;
}

// (??)???fgetc,??scanf?????
int fgetc(FILE *f)
{
    // ????????
    while(usart_flag_get(USART1, USART_RDBF_FLAG) == RESET);
    // ???????
    return (int)usart_data_receive(USART1);
}