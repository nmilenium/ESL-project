#include "blinky.h"

#include "gpiote_button.h"
#include "pwm_led.h"

void blinky_init(struct BlinkyConfig* config) {
    *config = (struct BlinkyConfig){
        .blinks = {Y_BLINKS, R_BLINKS, G_BLINKS, B_BLINKS},
        .leds = {ESL_LED_YELLOW, ESL_LED_RED, ESL_LED_GREEN, ESL_LED_BLUE}};
    esl_pwm_led_init((config->blinks));
    esl_gpiote_button_init();
}

void blink_led_n_times(esl_led_t led, uint8_t n) {
    for (uint8_t i = 0; i < n; i++) {
        esl_led_on(led);
        nrf_delay_ms(LED_BLINK_DELAY);
        esl_led_off(led);
        nrf_delay_ms(LED_BLINK_DELAY);
    }
}

void serial_blinking(struct BlinkyConfig* config) {
    for (uint32_t led = 0; led < LED_NUM; led++) {
        blink_led_n_times(config->leds[led], config->blinks[led]);
        if (led < LED_NUM - 1) {
            nrf_delay_ms(LED_IN_CYCLE_DELAY);
        } else {
            nrf_delay_ms(LED_CYCLE_END_DELAY);
        }
    }
}
