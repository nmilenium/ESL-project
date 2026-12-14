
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

int main(void)
{
    clock_init();

    APP_ERROR_CHECK(app_timer_init());

    logs_init();

    NRF_LOG_INFO("Application started");
    NRF_LOG_INFO("Device ID: 6586");
    NRF_LOG_INFO("PWM frequency: 1000 Hz");

    struct BlinkyConfig config;

    blinky_init(&config);

    NRF_LOG_INFO("PWM initialized");
    NRF_LOG_INFO("GPIOTE initialized");
    NRF_LOG_INFO("Waiting for double click");
    esl_hsv_t hsv = {
        .h = ESL_HSV_DEFAULT_HUE,
        .s = ESL_HSV_DEFAULT_SATURATION,
        .v = ESL_HSV_DEFAULT_VALUE
    };

    esl_rgb_t rgb = esl_hsv_to_rgb(hsv);

    esl_pwm_led_set_rgb(rgb.r, rgb.g, rgb.b);

    NRF_LOG_INFO("HSV: H=%u S=%u V=%u",
             hsv.h, hsv.s, hsv.v);

    NRF_LOG_INFO("RGB: R=%u G=%u B=%u",
             rgb.r, rgb.g, rgb.b);

    while (1) {
        LOG_BACKEND_USB_PROCESS();
        NRF_LOG_PROCESS();
    }
}
