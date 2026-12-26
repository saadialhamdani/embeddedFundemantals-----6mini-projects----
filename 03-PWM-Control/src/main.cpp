#include "../PWM-Control.h"




int main() {
    uint32_t frequency = 0;
    uint32_t duty_cycle = 0;

    gpio_pwm_clock_init();  
    timer2_pwm_init(100,50);
    pwm_start();
    input_capture_init();
    while(1){

        if (pwm_measure_period_and_duty(&frequency, &duty_cycle))
        {
            
        }
     

    }



}