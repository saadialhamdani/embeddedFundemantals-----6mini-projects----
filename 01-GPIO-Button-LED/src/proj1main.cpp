#include "gpiominiproj1.h"

int main() {
    
    clockset();
    GPIOA_MODER &= ~(3U<<10); //clear bit 10 to ensure PA5 is output
    GPIOA_MODER |= (1<<10); //set PA5 as output
    
    GPIOC_MODER &= ~(3U<<26); //set PA13 as input
    GPIOC_MODER |= (0<<26); //set PA13 as input

    while (1) {
        bottonclickLED();  
    }

}