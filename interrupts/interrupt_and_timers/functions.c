#include "functions.h"
#include <stdio.h>

// Initialize stopwatch variables
void stopwatch_init(Stopwatch *sw) {
    // Start in idle state
    sw->system_state  = STATE_IDLE;

    // Button is not pressed initially
    sw->btn_depressed = false;

    // Debounce process not started
    sw->debounce_start = false;

    // Stopwatch starts at 0 seconds
    sw->second_count = 0;
}

// Update button state after debounce check
void stopwatch_alarm_update(Stopwatch *sw, bool button_pressed) {
    // If button is released, mark as depressed (valid press detected)
    if (!button_pressed) {

    } else {

    }
    // Reset debounce flag

}

// Called once per tick (e.g., every second) to update stopwatch counter
void stopwatch_tick(Stopwatch *sw) {
    // Increment seconds
}

void stopwatch_update_state(Stopwatch *sw, bool button_pressed) {
    switch(sw->system_state) {
        case STATE_IDLE:
	    // Wait for button press
            if (!button_pressed) {
                // Button pressed -> start debounce process
                
            }
            break;

        case STATE_WAIT_DEBOUNCE:
	    // Wait until debounce period is cleared
            if (!sw->debounce_start) {
		// If button is confirmed pressed -> move to depressed state
                if (sw->btn_depressed) {
                    
                } else {
                    // If false trigger, return to idle

                }
            }
            break;

        case STATE_BTN_DEPRESSED:
	    // Wait for button release
            if (button_pressed) {
                
            }
            break;

        case STATE_BTN_WAIT_RELEASE:
            // Reset stopwatch when button is released
	    // Reset stopwatch counter
		
            // Go back to idle state

            break;

        default:
            sw->system_state = STATE_IDLE;
            break;
    }
}
