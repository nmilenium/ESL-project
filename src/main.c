
#include "blinky.h"

#include "app_error.h"
#include "app_timer.h"
#include "nrf_drv_clock.h"

#include "nrf_log.h"
#include "nrf_log_ctrl.h"
#include "nrf_log_default_backends.h"
#include "nrf_log_backend_usb.h"

#include "pwm_led.h"

#include "hsv.h"
#include "pwm_led.h"
#include "project_config.h"

#include "color_picker.h"

#include "gpiote_button.h"
#include "color_picker.h"
#include "pwm_led.h"
#include "project_config.h"

static void clock_init(void)
{
    APP_ERROR_CHECK(nrf_drv_clock_init());

    nrf_drv_clock_lfclk_request(NULL);

    while (!nrf_drv_clock_lfclk_is_running()) {
    }
}

static void logs_init(void)
{
    APP_ERROR_CHECK(NRF_LOG_INIT(NULL));

    NRF_LOG_DEFAULT_BACKENDS_INIT();
}

static void log_hsv(void)
{
    esl_hsv_t hsv = esl_color_picker_get_hsv();

    NRF_LOG_INFO("HSV: H=%u S=%u V=%u",
                 hsv.h, hsv.s, hsv.v);
}


static void button_event_handler(
    esl_button_event_t event)
{
    // Previous Blinky application
    if (!ESL_APP_COLOR_PICKER) {

        if (event == ESL_BUTTON_EVT_DOUBLE_CLICK) {
            esl_pwm_led_toggle_sequence();
        }

        return;
    }

    // HSV Color Picker application
    switch (event) {

        case ESL_BUTTON_EVT_DOUBLE_CLICK:
            esl_color_picker_next_mode();

            NRF_LOG_INFO(
                "Input mode: %u",
                esl_color_picker_get_mode()
            );

            log_hsv();
            break;

        case ESL_BUTTON_EVT_HOLD_STEP:
            if (esl_color_picker_adjust()) {
                esl_color_picker_show();
            }
            break;

        case ESL_BUTTON_EVT_HOLD_END:
            NRF_LOG_INFO("Hold finished");
            log_hsv();
            break;
    }
}

int main(void)
{
    clock_init();

    APP_ERROR_CHECK(app_timer_init());

    logs_init();

    NRF_LOG_INFO("Application started");
    NRF_LOG_INFO("Device ID: %u", ESL_DEVICE_ID);
    NRF_LOG_INFO("PWM frequency: 1000 Hz");

    esl_color_picker_init();

    esl_gpiote_button_set_handler(
        button_event_handler
    );

    struct BlinkyConfig config;

    blinky_init(&config);

    if (ESL_APP_COLOR_PICKER) {
        esl_color_picker_show();

        NRF_LOG_INFO("Color Picker application");
        log_hsv();
    } else {
        esl_pwm_led_use_blinky();

        NRF_LOG_INFO("Blinky application");
    }

    while (1) {
        LOG_BACKEND_USB_PROCESS();
        NRF_LOG_PROCESS();
    }
}
