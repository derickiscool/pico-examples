#include <stdio.h>
#include "pico/stdlib.h"
#include "functions.h"

// GPIO pin number for the button
#define BTN_PIN 21

// Global stopwatch instance
Stopwatch sw;

// Alarm callback: called once after a delay (for debounce handling)
int64_t alarm_callback(alarm_id_t id, void *user_data) {
    bool button_pressed = gpio_get(BTN_PIN);	// Read button state
    stopwatch_alarm_update(&sw, button_pressed);// Update stopwatch with debounced button
    return 0; // don't repeat
}

// Timer callback: called repeatedly at a fixed interval (1 second here)
bool repeating_timer_callback(struct repeating_timer *t) {
    stopwatch_tick(&sw);	// Increment stopwatch seconds
    return true;		// Keep repeating
}

int main() {
    stdio_init_all();				// Initialize standard I/O
    gpio_set_dir(BTN_PIN, GPIO_IN);		// Configure button pin as input
    gpio_set_pulls(BTN_PIN, true, false);	// Enable internal pull-up resistor

    stopwatch_init(&sw);			// Initialize stopwatch state

    struct repeating_timer timer;		// Declare repeating timer object

    while (true) {
        bool button_pressed = gpio_get(BTN_PIN);// Read current button state

        // State machine logic
        stopwatch_update_state(&sw, button_pressed);

	// Handle different states:
        if (sw.system_state == STATE_WAIT_DEBOUNCE && sw.debounce_start) {
	    // Start debounce: schedule a one-time alarm after 1000 ms
            add_alarm_in_ms(1000, alarm_callback, NULL, false);
        } else if (sw.system_state == STATE_BTN_DEPRESSED) {
	    // Button confirmed pressed: start repeating timer every 1000 ms
            add_repeating_timer_ms(1000, repeating_timer_callback, NULL, &timer);
        } else if (sw.system_state == STATE_BTN_WAIT_RELEASE) {
	    // Button released: stop the timer and reset stopwatch
            cancel_repeating_timer(&timer);
            sw.second_count = 0;
        }
	// Small delay to prevent busy looping
        sleep_ms(100);
    }

    return 0;
}
