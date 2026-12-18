#include <stdint.h>


#define lockoutTime 500

#define RCC_BASE 0x40023800U
#define RCC_AHB1ENR (*(volatile uint32_t*)(RCC_BASE + 0x30))

#define GPIOA_base 0x40020000U
#define GPIOC_base 0x40020800U

#define GPIOA_ODR (*(volatile uint32_t*)(GPIOA_base + 0x14))
#define GPIOA_MODER (*(volatile uint32_t*)(GPIOA_base + 0x00))
#define GPIOC_IDR (*(volatile uint32_t*)(GPIOC_base + 0x10)) 
#define GPIOC_MODER (*(volatile uint32_t*)(GPIOC_base + 0x00))

//functions
void clockset();
void delay(volatile uint32_t count);
void bottonclickLED();