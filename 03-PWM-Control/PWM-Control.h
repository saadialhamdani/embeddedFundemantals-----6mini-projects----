#pragma once

#include <stdint.h>

#define RCC_BASE 0x40023800U
#define RCC_AHB1ENR (*(volatile uint32_t*)(RCC_BASE + 0x30))
#define RCC_APB1ENR (*(volatile uint32_t*)(RCC_BASE + 0x40))

#define GPIOA_base 0x40020000U
#define GPIOC_base 0x40020800U

#define GPIOA_MODEREG (*(volatile uint32_t*)(GPIOA_base + 0x00))
#define GPIOA_AFRL (*(volatile uint32_t*)(GPIOA_base + 0x20)) // afrl is the alternate function low register for pins 0-7

#define GPIOC_InputDataReg (*(volatile uint32_t*)(GPIOC_base + 0x10))
#define GPIOC_MODER (*(volatile uint32_t*)(GPIOC_base + 0x00))

#define SYSTICK_BASE 0xE000E010U

#define SYSTICK_CTRL (*(volatile uint32_t*)(SYSTICK_BASE + 0x00))
#define SYSTICK_LOAD (*(volatile uint32_t*)(SYSTICK_BASE + 0x04))
#define SYSTICK_VAL  (*(volatile uint32_t*)(SYSTICK_BASE + 0x08))

#define TIM2_BASE 0x40000000U
#define TIM2_Prescaler (*(volatile uint32_t*)(TIM2_BASE + 0x28)) // prescaler
#define TIM2_Autoreload (*(volatile uint32_t*)(TIM2_BASE + 0x2C)) // auto-reload
#define TIM2_CaptureCompare1 (*(volatile uint32_t*)(TIM2_BASE + 0x34)) // capture/compare register 1
#define TIM2_CaptureCompareMode1 (*(volatile uint32_t*)(TIM2_BASE + 0x18)) // capture/compare mode register 1
#define TIM2_CaptureCompareEnable (*(volatile uint32_t*)(TIM2_BASE + 0x20)) // capture/compare enable register
#define TIM2_EventGeneration (*(volatile uint32_t*)(TIM2_BASE + 0x14)) // event generation register
#define TIM2_ControlReg1 (*(volatile uint32_t*)(TIM2_BASE + 0x00)) // control register 1

#define TIM3_BASE 0x40000400U
#define TIM3_ControlReg1 (*(volatile uint32_t*)(TIM3_BASE + 0x00))
#define TIM3_SlaveMode (*(volatile uint32_t*)(TIM3_BASE + 0x08))
#define TIM3_StatusReg (*(volatile uint32_t*)(TIM3_BASE + 0x10))
#define TIM3_EventGeneration (*(volatile uint32_t*)(TIM3_BASE + 0x14))
#define TIM3_CaptureCompareMode1 (*(volatile uint32_t*)(TIM3_BASE + 0x18))
#define TIM3_CaptureCompareEnable (*(volatile uint32_t*)(TIM3_BASE + 0x20))
#define TIM3_Prescaler (*(volatile uint32_t*)(TIM3_BASE + 0x28))
#define TIM3_Autoreload (*(volatile uint32_t*)(TIM3_BASE + 0x2C))
#define TIM3_CaptureCompare1 (*(volatile uint32_t*)(TIM3_BASE + 0x34))
#define TIM3_CaptureCompare2 (*(volatile uint32_t*)(TIM3_BASE + 0x38))

void gpio_pwm_clock_init(void); //this function  
void timer2_pwm_init(uint32_t frequency, uint32_t duty_percent);
void pwm_start(void);
void pwm_stop(void);
void set_pwm_duty(uint32_t duty_percent);
void set_pwm_frequency(uint32_t frequency);
void delayms(uint32_t ms);
void input_capture_init(void);
uint8_t pwm_measure_period_and_duty(uint32_t*frequency, uint32_t* duty_percent);

