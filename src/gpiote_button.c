#include "gpiote_button.h"

#include <stdbool.h>
#include <stdint.h>

#include "app_error.h"
#include "app_timer.h"
#include "button.h"
#include "nrf_drv_gpiote.h"
#include "nrf_gpio.h"
#include "project_config.h"
#include "pwm_led.h"

#include "nrf_log.h"

APP_TIMER_DEF(esl_button_timer);

static volatile bool raw_pressed;
static bool stable_pressed;

static uint8_t debounce_ticks;
static uint8_t click_window;

static void esl_gpiote_button_handler(nrf_drv_gpiote_pin_t pin,
                                      nrf_gpiote_polarity_t action) {
    (void)action;

    raw_pressed = !nrf_gpio_pin_read(pin);
}


static void esl_gpiote_button_timer_handler(
    void* p_context)
{
    (void)p_context;

    if (click_window > 0) {
        click_window--;
    }

    bool pressed = raw_pressed;

    if (pressed == stable_pressed) {
        debounce_ticks = 0;
        return;
    }

    debounce_ticks++;

    if (debounce_ticks < ESL_BUTTON_DEBOUCE_TICKS) {
        return;
    }

    debounce_ticks = 0;
    stable_pressed = pressed;

    if (!stable_pressed) {
        NRF_LOG_INFO("Button released");
        return;
    }

    NRF_LOG_INFO("Button pressed");

    if (click_window > 0) {
        click_window = 0;

        NRF_LOG_INFO("Double click detected");

        esl_pwm_led_toggle_sequence();
    } else {
        click_window = ESL_BUTTON_DOUBLE_CLIK_TICKS;

        NRF_LOG_INFO("First click detected");
    }
}


void esl_gpiote_button_init(void) {
    nrf_drv_gpiote_init();

    nrf_drv_gpiote_in_config_t config = GPIOTE_CONFIG_IN_SENSE_TOGGLE(true);

    config.pull = NRF_GPIO_PIN_PULLUP;

    nrf_drv_gpiote_in_init(ESL_MAIN_BUTTON, &config, esl_gpiote_button_handler);

    raw_pressed = !nrf_gpio_pin_read(ESL_MAIN_BUTTON);
    stable_pressed = raw_pressed;

    app_timer_create(&esl_button_timer, APP_TIMER_MODE_REPEATED,
                     esl_gpiote_button_timer_handler);

    nrf_drv_gpiote_in_event_enable(ESL_MAIN_BUTTON, true);

    app_timer_start(esl_button_timer, APP_TIMER_TICKS(ESL_BUTTON_TIMER_MS),
                    NULL);
}
