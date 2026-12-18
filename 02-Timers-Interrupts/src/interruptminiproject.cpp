#include "interruptminiproject.h"

void clockset(){
    RCC_AHB1ENR |= (1<<0); //enable GPIOA clock
    RCC_AHB1ENR |= (1<<2); //enable GPIOC clock
    RCC_APB1ENR |= (1<<0); //enable TIM2 clock
}




void delay(volatile uint32_t count);
{
    
    while(count--);
}

void gpio_setup(){
    
    GPIOA_MODER &= ~(3U<<10); //clear bit 10 to ensure PA5 is output
    GPIOA_MODER |= (1<<10); //set PA5 as output
    
    GPIOC_MODER &= ~(3U<<26); 


}
void TIM2_setup(){
  //how do i setup a 16mhz timer ? 
    TIM2_CR1 |= (1<<0); //enable timer
    TIM2_PSC = 16000 - 1; //set prescaler to 16000
    TIM2_ARR = 1000 - 1; //set auto-reload value to 1000

}
void TIM2_IRQHandler();