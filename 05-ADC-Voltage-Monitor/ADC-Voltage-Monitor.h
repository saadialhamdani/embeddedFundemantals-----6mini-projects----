#pragma once

#include <stdint.h>

#define REG32(addr) (*(volatile uint32_t *)(uintptr_t)(addr))

// Clock gates: GPIOA on AHB1, ADC1 on APB2.
#define RCC_AHB1ENR   REG32(0x40023800U + 0x30U)
#define RCC_APB2ENR   REG32(0x40023800U + 0x44U)

// PA0: analog mode, no pull-up or pull-down. No alternate function needed.
#define GPIOA_MODER   REG32(0x40020000U + 0x00U)
#define GPIOA_PUPDR   REG32(0x40020000U + 0x0CU)

// ADC1 registers. Use the same base + offset pattern as Project 3.
#define ADC1_BASE     0x40012000U
#define ADC1_SR       REG32(P5_ADC1_BASE + 0x00U) // Conversion status
#define ADC1_CR1      REG32(P5_ADC1_BASE + 0x04U) // Resolution
#define ADC1_CR2      REG32(P5_ADC1_BASE + 0x08U) // Power, mode, start
#define ADC1_SMPR2    REG32(P5_ADC1_BASE + 0x10U) // Channel 0 sample time
#define ADC1_SQR1     REG32(P5_ADC1_BASE + 0x2CU) // Sequence length
#define ADC1_SQR3     REG32(P5_ADC1_BASE + 0x34U) // First channel
#define ADC1_DR       REG32(P5_ADC1_BASE + 0x4CU) // Conversion result
#define ADC_CCR       REG32(P5_ADC1_BASE + 0x304U) // Common prescaler


#define ADC_MAX_CODE     4095U
#define ADC_VREF_MV      3300U


void adc_gpio_init(void);              
void adc_init(void);                    
uint16_t adc_read_raw(void);            
uint32_t adc_to_mv(uint16_t raw);       
