#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/uart.h"
#include "functions.h"

#define UART_ID uart1
#define BAUD_RATE 115200

#define UART_TX_PIN 8
#define UART_RX_PIN 9

const uint BTN_PIN = 22;
int main()
{
    uint8_t currentChar = 'A';
    char charData;
    stdio_usb_init();


    uart_init(UART_ID, BAUD_RATE);
    gpio_set_dir(BTN_PIN, GPIO_IN);
    gpio_set_pulls(BTN_PIN, true, false);
    gpio_set_function(UART_TX_PIN, GPIO_FUNC_UART);
    gpio_set_function(UART_RX_PIN, GPIO_FUNC_UART);

    while (true)
    {
        char char_to_send = get_transmit_char(gpio_get(BTN_PIN), &currentChar);
        uart_putc_raw(UART_ID, char_to_send);   
        if (uart_is_readable(UART_ID))
        {

            charData = uart_getc(UART_ID);
            process_received_char(charData);
        }

        sleep_ms(1000);
    }
    return 0;
}