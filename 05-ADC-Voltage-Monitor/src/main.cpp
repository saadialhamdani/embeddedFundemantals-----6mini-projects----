#include "../ADC-Voltage-Monitor.h"
#include <05-ADC-Voltage-Monitor/ADC-Voltage-Monitor.h>


int main() 
{



void adc_gpio_init(void);              
void adc_init(void);    

while(1) {
    uint16_t raw = adc_read_raw();            
    uint32_t mv =  adc_to_mv(raw); 
    void(mv);
}





}