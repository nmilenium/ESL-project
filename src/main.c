#include <blinky.h>
#include <stdint.h>

#include "blinky.h"
#include "button.h"
#include "pwm_led.h"

int main(void) {
    struct BlinkyConfig config;
    blinky_init(&config);
    esl_pwm_led_start_sequence();
    while (1) {
        if (esl_button_get_state(ESL_MAIN_BUTTON)) {
            esl_pwm_led_stop_sequence();
        } else {
            esl_pwm_led_resume_sequence();
        }
    }
}
