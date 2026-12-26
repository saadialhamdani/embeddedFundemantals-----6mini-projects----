#include "../UART-Communication.h"


void uart_gpio_init(void);
void uart_init(uint32_t baud_rate);
void uart_send_char(char character);
void uart_send_string(const char* message);
bool uart_data_available(void);
char uart_receive_char(void); 
void uart_send_number(uint32_t number);

int main() {
    uint32_t baud_rate = 115200;
    

    uart_gpio_init();  
    uart_init(baud_rate);
    uart_send_string("hello\r\n");
    uart_send_number(1234U);
    uart_send_string("\r\n");


    
    while(1){

     if(uart_data_available())
     {
        char recieved = uart_receive_char();
        uart_send_char(recieved);
     }

    }



}