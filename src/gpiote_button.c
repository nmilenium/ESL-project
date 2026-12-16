#include "gpiote_button.h"

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#include "app_error.h"
#include "app_timer.h"
#include "button.h"
#include "nrf_drv_gpiote.h"
#include "nrf_gpio.h"
#include "project_config.h"

#include "nrf_log.h"

APP_TIMER_DEF(esl_button_timer);

static volatile bool raw_pressed;
static bool stable_pressed;

static uint8_t debounce_ticks;
static uint8_t click_window;

static bool press_active;
static bool second_click;
static bool hold_started;

static uint16_t hold_ticks;
static uint16_t repeat_ticks;

static esl_button_event_handler_t event_handler;

void esl_gpiote_button_set_handler(esl_button_event_handler_t handler)
{
    event_handler = handler;
}

static void esl_gpiote_button_handler(nrf_drv_gpiote_pin_t pin, nrf_gpiote_polarity_t action) 
{
    (void)action;

    raw_pressed = !nrf_gpio_pin_read(pin);
}

static void notify(esl_button_event_t event)
{
    if (event_handler != NULL) {
        event_handler(event);
    }
}

static void esl_gpiote_button_timer_handler(
    void *p_context)
{
    (void)p_context;

    if (click_window > 0) {
        click_window--;
    }

    bool pressed = raw_pressed;

    if (pressed != stable_pressed) {

        if (++debounce_ticks <
            ESL_BUTTON_DEBOUCE_TICKS) {
            return;
        }

        debounce_ticks = 0;
        stable_pressed = pressed;

        if (stable_pressed) {
            press_active = true;

            second_click = (click_window > 0);
            click_window = 0;

            hold_started = false;
            hold_ticks = 0;
            repeat_ticks = 0;

            NRF_LOG_INFO("Button pressed");
        }

        else {
            NRF_LOG_INFO("Button released");

            if (press_active) {
                press_active = false;

                if (hold_started) {
                    notify(ESL_BUTTON_EVT_HOLD_END);
                }
                else if (second_click) {
                    NRF_LOG_INFO("Double click detected");

                    notify(
                        ESL_BUTTON_EVT_DOUBLE_CLICK
                    );
                }
                else {
                    click_window =
                        ESL_BUTTON_DOUBLE_CLIK_TICKS;

                    NRF_LOG_INFO("First click detected");
                }
            }
        }

        return;
    }

    debounce_ticks = 0;

    if (!stable_pressed || !press_active) {
        return;
    }

    if (!hold_started) {

        if (++hold_ticks >= ESL_BUTTON_HOLD_TICKS) {
            hold_started = true;
            second_click = false;
            repeat_ticks = 0;

            notify(ESL_BUTTON_EVT_HOLD_STEP);
        }
    }

    else if (++repeat_ticks >= ESL_BUTTON_REPEAT_TICKS) {
        repeat_ticks = 0;

        notify(ESL_BUTTON_EVT_HOLD_STEP);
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

    app_timer_start(esl_button_timer, APP_TIMER_TICKS(ESL_BUTTON_TIMER_MS), NULL);
}
