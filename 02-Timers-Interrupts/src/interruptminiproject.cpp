#include "interruptminiproject.h"

void clockset(){
    RCC_AHB1ENR |= (1<<0); //enable GPIOA clock
    RCC_AHB1ENR |= (1<<2); //enable GPIOC clock
    RCC_APB1ENR |= (1<<0); //enable TIM2 clock
}


void gpio_init(){
    GPIOA_MODER &= ~(3U<<10); //clear bit 10 to ensure PA5 is output
    GPIOA_MODER |= (1<<10); //set PA5 as output
    GPIOC_MODER &= ~(3U<<26); 


}
void TIM2_init(){
    
    TIM2_PSC = 16000 - 1; //set prescaler to 16000
    TIM2_ARR = 500 - 1; //set auto-reload value to 500
   // setup interrupt 
   TIM2_EGR |= (1<<0); //generate an update event to load the prescaler value
   TIM2_SR &~(1<<0); //clear update interrupt flag
   TIM2_DIER |= (1<<0); //enable update interrupt

}
void NVIC_init(){
    //enable TIM2 interrupt in NVIC
    NVIC_ISER0 |= (1<<28); //enable TIM2 interrupt

}
void TIM2_start(){
    TIM2_EGR |= (1<<0); //generate an update event to load the prescaler value
    TIM2_CR1 &= ~(1<<0); //enable timer
    TIM2_CR1 |= (1<<0); //enable timer
}
extern "C" void TIM2_IRQHandler(){
    if (TIM2_SR & (1<<0)) { //check if update interrupt flag is set
        TIM2_SR &= ~(1<<0); //clear update interrupt flag
        timer2_flag = true; //set timer2_flag to true
    }
}

volatile uint32_t timer2_count = 0;
volatile bool timer2_flag = false;
