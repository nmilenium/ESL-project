#include <blinky.h>
#include <stdint.h>

#include "app_timer.h"
#include "blinky.h"
#include "button.h"
#include "nrf_drv_clock.h"
#include "pwm_led.h"

int main(void) {
    nrf_drv_clock_init();
    nrf_drv_clock_lfclk_request(NULL);

    while (!nrf_drv_clock_lfclk_is_running()) {
    }
    struct BlinkyConfig config;
    blinky_init(&config);
    esl_pwm_led_start_sequence();
    app_timer_init();
    while (1) {
        if (esl_button_get_state(ESL_MAIN_BUTTON)) {
            esl_pwm_led_stop_sequence();
        } else {
            esl_pwm_led_resume_sequence();
        }
    }
}
