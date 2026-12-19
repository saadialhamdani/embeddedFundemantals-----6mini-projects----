#include <stdint.h>
#include <stdbool.h>

#define lockoutTime 500

#define RCC_BASE 0x40023800U
#define RCC_AHB1ENR (*(volatile uint32_t*)(RCC_BASE + 0x30))
#define RCC_APB1ENR (*(volatile uint32_t*)(RCC_BASE + 0x40))

#define GPIOA_base 0x40020000U
#define GPIOC_base 0x40020800U

#define GPIOA_ODR (*(volatile uint32_t*)(GPIOA_base + 0x14))
#define GPIOA_MODER (*(volatile uint32_t*)(GPIOA_base + 0x00))
#define GPIOC_IDR (*(volatile uint32_t*)(GPIOC_base + 0x10)) 
#define GPIOC_MODER (*(volatile uint32_t*)(GPIOC_base + 0x00))

#define TIM2_BASE 0x40000000U
#define TIM2_CR1 (*(volatile uint32_t*)(TIM2_BASE + 0x00)) //enables the timer
#define TIM2_DIER (*(volatile uint32_t*)(TIM2_BASE + 0x0C)) //this register enables the interrupt
#define TIM2_SR (*(volatile uint32_t*)(TIM2_BASE + 0x10)) // this register contains the interrupt flag
#define TIM2_CNT (*(volatile uint32_t*)(TIM2_BASE + 0x24)) // this register contains the current count value of the timer
#define TIM2_PSC (*(volatile uint32_t*)(TIM2_BASE + 0x28)) // this register contains the prescaler value of the timer
#define TIM2_ARR (*(volatile uint32_t*)(TIM2_BASE + 0x2C)) // this register contains the auto-reload value of the timer
#define TIM2_EGR (*(volatile uint32_t*)(TIM2_BASE + 0x14)) // this register contains the event generation register of the timer

#define NVIC_BASE 0xE000E100U
#define NVIC_ISER0 (*(volatile uint32_t*)(NVIC_BASE + 0x00)) //this register enables the interrupt in the NVIC
//functions and variables

static inline void timer2_config();
extern volatile bool timer2_flag;
extern volatile uint32_t timer2_count;


void clockset();
void bottonclickLED();
void gpio_init();
void TIM2_init();
void NVIC_init();
void TIM2_start();
extern "C" void TIM2_IRQHandler();
