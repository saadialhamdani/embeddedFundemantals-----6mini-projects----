#include <stdint.h>

#define RCC_BASE 0x40023800U
#define RCC_AHB1ENR (*(volatile uint32_t*)(RCC_BASE + 0x30))
#define RCC_APB1ENR (*(volatile uint32_t*)(RCC_BASE + 0x40))

#define GPIOA_BASE 0x40020000U
#define GPIOA_MODER (*(volatile uint32_t*)(GPIOA_BASE + 0x30))
#define GPIOA_AFRL (*(volatile uint32_t*)(GPIOA_BASE + 0x20))
#define GPIOA_OTYPER (*(volatile uint32_t*)(GPIOA_BASE + 0x04))
#define GPIOA_PUPDR (*(volatile uint32_t*)(GPIOA_BASE + 0x0C))

#define USART2_BASE 0x40004400U
#define USART2_SR (*(volatile uint32_t*)(USART_BASE + 0x00))
#define USART2_DR (*(volatile uint32_t*)(USART_BASE + 0x04))
#define USART2_BRR (*(volatile uint32_t*)(USART_BASE + 0x08))
#define USART2_CR1 (*(volatile uint32_t*)(USART_BASE + 0x0C))
#define USART2_CR2 (*(volatile uint32_t*)(USART_BASE + 0x10))
#define USART2_C(*(volatile uint32_t*)(USART_BASE + 0x14))

void uart_gpio_init(void);
void uart_init(uint32_t baud_rate);
void uart_send_char(char character);
void uart_send_string(const char* message);
bool uart_data_available(void);
char uart_receive_char(void); 
void uart_send_number(uint32_t number);

