//this is easier then i thought 
#include <stdint.h>
#include "gpiominiproj1.h"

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
