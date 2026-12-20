#include "../PWM-Control.h"

#ifndef GPIOA_MODER
#define GPIOA_MODER (*(volatile uint32_t*)0x40020000U)
#define GPIOA_AFRL (*(volatile uint32_t*)0x40020020U)
#endif

#ifndef RCC_AHB1ENR
#define RCC_AHB1ENR (*(volatile uint32_t*)0x40023830U)
#define RCC_APB1ENR (*(volatile uint32_t*)0x40023840U)
#endif

#ifndef SYSTICK_CTRL
#define SYSTICK_CTRL (*(volatile uint32_t*)0xE000E010U)
#define SYSTICK_LOAD (*(volatile uint32_t*)0xE000E014U)
#define SYSTICK_VAL (*(volatile uint32_t*)0xE000E018U)
#endif

static bool capture_synced = false;
void gpio_pwm_clock_init(void)
{
    RCC_AHB1ENR |= (1U << 0);
    RCC_APB1ENR |= (1U << 0);

    GPIOA_MODER &= ~(3U << 10);
    GPIOA_MODER |=  (2U << 10);

    GPIOA_AFRL &= ~ (0xFU << 20);
    GPIOA_AFRL |= (1U << 20);

} 


void timer2_pwm_init(uint32_t frequency, uint32_t duty_percent)
{
    if (frequency == 0U || frequency > 500000U ||
        duty_percent > 100U)
        return;

    TIM2_ControlReg1 &= ~(1U << 0);
    TIM2_CaptureCompareEnable &= ~(1U << 0);

    TIM2_Prescaler = 15U;
    TIM2_Autoreload = (1000000U / frequency) - 1U;

    TIM2_CaptureCompare1 =
        ((TIM2_Autoreload + 1U) * duty_percent) / 100U;

    TIM2_CaptureCompareMode1 &= ~(3U << 0);
    TIM2_CaptureCompareMode1 &= ~(7U << 4);
    TIM2_CaptureCompareMode1 |= (6U << 4);

    TIM2_CaptureCompareMode1 |= (1U << 3);
    TIM2_ControlReg1 |= (1U << 7);

    TIM2_CaptureCompareEnable &= ~(1U << 1);
    TIM2_CaptureCompareEnable |= (1U << 0);

    TIM2_EventGeneration = (1U << 0);
}

void pwm_start(void)
{
    TIM2_EventGeneration = (1U << 0);
    TIM2_ControlReg1 |= (1U << 0);
}
void pwm_stop(void)
{
    // this stops it so evil..
    TIM2_ControlReg1 &= ~(1U << 0); //stops timer

    uint32_t old_ccr = TIM2_CaptureCompare1;

    TIM2_CaptureCompare1 = 0U;
    TIM2_EventGeneration = (1U << 0);

    TIM2_CaptureCompare1 = old_ccr;
}
void set_pwm_duty(uint32_t duty_percent)
{
    // check duty percent later
    if (duty_percent >100U ) 
    return;
    uint32_t arr = TIM2_Autoreload;

    uint32_t ccr = ((arr + 1U) * duty_percent) / 100U;
    TIM2_CaptureCompare1 = ccr;
    
}

void set_pwm_frequency(uint32_t frequency)
{
    if (frequency == 0U || frequency > 500000U)
        return;

    uint32_t old_arr = TIM2_Autoreload;
    uint32_t old_ccr = TIM2_CaptureCompare1;

    if (old_arr == 0xFFFFFFFFU)
        return;

    uint32_t counts = 1000000U / frequency;
    uint32_t autoreload = counts - 1U;

    uint32_t new_ccr =
        ((uint64_t)old_ccr * counts) / (old_arr + 1U);

    TIM2_Prescaler = 15U;
    TIM2_Autoreload = autoreload;
    TIM2_CaptureCompare1 = new_ccr;

    TIM2_EventGeneration = (1U << 0);
}

void delayms(uint32_t ms)
{
    if (ms == 0U)
        return;

    SYSTICK_CTRL = 0U;
    SYSTICK_LOAD = 15999U;
    SYSTICK_VAL = 0U;

    SYSTICK_CTRL = (1U << 2) | (1U << 0);

    for (uint32_t i = 0U; i < ms; i++)
    {
        while (!(SYSTICK_CTRL & (1U << 16)))
        {
        }
    }

    SYSTICK_CTRL = 0U;
}

void input_capture_init(void)
{
    RCC_AHB1ENR |= (1U << 0);
    RCC_APB1ENR |= (1U << 1);

    TIM3_ControlReg1 &= ~(1U << 0);
    TIM3_CaptureCompareEnable &= ~((1U << 0) | (1U << 4));

    capture_synced = false;

    GPIOA_MODER &= ~(3U << 12);
    GPIOA_MODER |= (2U << 12);

    GPIOA_AFRL &= ~(0xFU << 24);
    GPIOA_AFRL |= (2U << 24);

    TIM3_Prescaler = 15U;
    TIM3_Autoreload = 65535U;

    // Channel 1 and 2 both monitor PA6
    TIM3_CaptureCompareMode1 = (1U << 0) | (2U << 8);

    // Channel 1 rising edge, channel 2 falling edge
    TIM3_CaptureCompareEnable &= ~((1U << 1) | (1U << 3));
    TIM3_CaptureCompareEnable |= (1U << 5);
    TIM3_CaptureCompareEnable &= ~(1U << 7);

    // Select TI1FP1 as trigger
    TIM3_SlaveMode &= ~(7U << 4);
    TIM3_SlaveMode |= (5U << 4);

    // Reset counter on rising edge
    TIM3_SlaveMode &= ~(7U << 0);
    TIM3_SlaveMode |= (4U << 0);

    // Only counter overflow generates an update request
    TIM3_ControlReg1 |= (1U << 2);

    TIM3_EventGeneration = (1U << 0);
    TIM3_StatusReg = 0U;

    TIM3_CaptureCompareEnable |= (1U << 0);
    TIM3_CaptureCompareEnable |= (1U << 4);

    TIM3_ControlReg1 |= (1U << 0);
}

uint8_t pwm_measure_period_and_duty(
    uint32_t* frequency,
    uint32_t* duty_percent)
{
    if (frequency == nullptr || duty_percent == nullptr)
        return 0;

    uint32_t status = TIM3_StatusReg;

    // Check overflow and overcapture
    if (status & ((1U << 0) | (1U << 9) | (1U << 10)))
    {
        TIM3_StatusReg = 0U;
        capture_synced = false;
        return 0;
    }

    // Wait for rising edge
    if (!(status & (1U << 1)))
        return 0;

    uint32_t period = TIM3_CaptureCompare1;
    uint32_t high_time = TIM3_CaptureCompare2;

    // Ignore first incomplete cycle
    if (!capture_synced)
    {
        capture_synced = true;
        return 0;
    }

    // Check falling edge occurred
    if (!(status & (1U << 2)))
        return 0;

    // Reject captures overwritten during reading
    if (TIM3_StatusReg & ((1U << 9) | (1U << 10)))
    {
        TIM3_StatusReg = 0U;
        capture_synced = false;
        return 0;
    }

    if (period == 0U || high_time > period)
        return 0;

    *frequency = 1000000U / period;
    *duty_percent = (high_time * 100U) / period;

    return 1;
}