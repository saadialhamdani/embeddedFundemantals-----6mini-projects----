#include "../ADC-Voltage-Monitor.h"
#include <05-ADC-Voltage-Monitor/ADC-Voltage-Monitor.h>

void adc_gpio_init(void)
{
    RCC_AHB1ENR |= (1U << 0);
    (void)RCC_AHB1ENR;

    GPIOA_MODER |= (3U << 0);
    GPIOA_PUPDR |= (1U << 0);

}  
void delay(int index)
{
    while (!(index = 0))
    {
        index--;
    }
}
void adc_init(void)
{
    RCC_APB2ENR |= (1U << 0);
    (void)RCC_APB2ENR;
    ADC1_CR2 = 0U;
    ADC1_CR1 = 0U;

    ADC1_CCR  &=  ~(3U << 16); 
    ADC1_CCR  |= (1U << 16); 
    
    ADC1_SMPR2 &= ~(7U << 0);
    ADC1_SMPR2 |=  (4U << 0);

    ADC1_SQR1 &= ~(0xFU << 20);
    ADC1_SQR3 &= ~(0x1FU << 0);
    ADC1_CR2 &= ~(1U << 1);
    for (uint32_t i = 0U; i < 500U; ++i)
    {
       __asm__ volatile ("n");
    }
}



uint16_t adc_read_raw(void)
{
    ADC1_CR2 |= (1U << 30);
    while ((ADC1_SR & (1U << 1)) == 0U)
    {
    }

    return (uint16_t)(P5_ADC1_DR & 0xFFFU);

}


uint32_t adc_to_mv(uint16_t raw)
{
    return ((uint32_t)raw * ADC_VREF_MV) / ADC_MAX_CODE;
}