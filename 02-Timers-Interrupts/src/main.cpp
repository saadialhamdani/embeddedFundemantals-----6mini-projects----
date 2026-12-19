#include "interruptminiproject.h"



int main() {
    clockset();
    timer2_config();
    tim2_start();
    while (1) {
        if (timer2_flag) {
            timer2_flag = false;
            GPIOA_ODR ^= (1<<5); //toggle PA5
        }
    }
}
