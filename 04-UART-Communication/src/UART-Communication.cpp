#include "../UART-Communication.h"

void uart_gpio_init(void)
{
//ENABLE CLOCKS
 RCC_AHB1ENR |= (1U << 0);
 RCC_APB1ENR |= (1U << 17);
 GPIOA_MODER &= ~(3U << 4);
 GPIOA_MODER |= (2U << 4);
 GPIOA_AFRL &= ~(0xFU << 8);
 GPIOA_AFRL |= (7U << 8);
 GPIOA_MODER &= ~(3U << 6);
 GPIOA_MODER |= (2U << 6);
 GPIOA_AFRL &= ~(0xFU << 12);
 GPIOA_AFRL |= (7U << 12);


  

}
void uart_init(uint32_t baud_rate)
{
    if (baud_rate == 0) return;

   USART2->BRR = 16000000U / baud_rate;
   USART2->CR1 |= (1U << 13) | (1U << 3) | (1U << 2);

}
void uart_send_char(char s)
{
    while ((USART2->SR & (1U << 7)) == 0U)
    {
    }
    USART2->DR = (uint8_t)s;
}
void uart_send_string(const char* message)
{
    uint32_t index = 0;
    while (message[index] != 0)
    {
        uart_send_char(message[index]);
        index = index + 1U;
    }
}
bool uart_data_available(void)
{
    return (USART2->SR & (1U << 5)) != 0U;
}
char uart_receive_char(void)
{
    while (!uart_data_available())
    {
    }
    return (char)USART2->DR;
}
void uart_send_number(uint32_t number)
{
}