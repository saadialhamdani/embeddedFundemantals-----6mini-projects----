//this is easier then i thought 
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
//look for base then find the offset general fomrula is (base + offset)
// so PA5 is a led blink and PA13 is a botton big blue button... i see....

void clockset()
{
    RCC_AHB1ENR |= (1<<0); //enable clock for GPIOA
    RCC_AHB1ENR |= (1<<2); //enable clock for GPIOC

}

void delay(volatile uint32_t count)
{
    while (count--){
    }
}

void bottonclickLED()
    {
    if (GPIOC_IDR & (1<<13))
    {
        GPIOA_ODR |= (1<<5); //turn on led
        delay(1000000);

        GPIOA_ODR &= ~(1<<5); //turn off led

        while (GPIOC_IDR & (1<<13)){} //wait for button release
        delay(100000); //debounce delay
        
    }
    

    }

int main() {


    clockset();
    GPIOA_MODER &= ~(3U<<10); //clear bit 10 to ensure PA5 is output
    GPIOA_MODER |= (1<<10); //set PA5 as output
    
    GPIOC_MODER &= ~(3U<<26); //set PA13 as input
    GPIOC_MODER &= ~(3U<<27); //clear bit 27 to ensure PA13 is input

    while (1) {
        bottonclickLED();  
    }
    





}


