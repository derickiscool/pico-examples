#include "functions.h"

char get_transmit_char(bool button_pressed, uint8_t *current_char)
{
    if (button_pressed)
    {
        
        return '1';
    }
    else
    {
        char char_to_send = *current_char;
        (*current_char)++;
        if (*current_char > 'Z')
        {
            *current_char = 'A';
        }
        return char_to_send;
    }
}

char process_received_char(char received)
{
    if (received == '1')
    {
        printf("2");
        return 2;
    }
    else
    {
        printf("%c", tolower(received));
        return tolower(received);
    }
}
