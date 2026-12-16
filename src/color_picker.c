#include "color_picker.h"
#include "project_config.h"
#include "pwm_led.h"

static esl_input_mode_t mode;
static esl_hsv_t hsv;

static bool saturation_up;
static bool value_up;

void esl_color_picker_init(void)
{
    mode = ESL_INPUT_NONE;

    hsv = (esl_hsv_t) {
        .h = ESL_HSV_DEFAULT_HUE,
        .s = ESL_HSV_DEFAULT_SATURATION,
        .v = ESL_HSV_DEFAULT_VALUE
    };

    saturation_up = false;
    value_up = false;
}

void esl_color_picker_next_mode(void)
{
    mode = (esl_input_mode_t)(
        (mode + 1u) % ESL_INPUT_MODE_COUNT
    );
}

static void adjust_percent(uint8_t *percent,
                           bool *increasing)
{
    if (*percent == 100u) {
        *increasing = false;
    } else if (*percent == 0u) {
        *increasing = true;
    }

    if (*increasing) {
        ++(*percent);
    } else {
        --(*percent);
    }
}

bool esl_color_picker_adjust(void)
{
    switch (mode) {
        case ESL_INPUT_HUE:
            hsv.h = (uint8_t)((hsv.h + 1u) % 100u);
            break;

        case ESL_INPUT_SATURATION:
            adjust_percent(&hsv.s, &saturation_up);
            break;

        case ESL_INPUT_VALUE:
            adjust_percent(&hsv.v, &value_up);
            break;

        case ESL_INPUT_NONE:
        default:
            return false;
    }

    return true;
}

void esl_color_picker_show(void)
{
    esl_rgb_t rgb = esl_hsv_to_rgb(hsv);

    esl_pwm_led_set_rgb(
        rgb.r,
        rgb.g,
        rgb.b
    );
}

esl_input_mode_t esl_color_picker_get_mode(void)
{
    return mode;
}

esl_hsv_t esl_color_picker_get_hsv(void)
{
    return hsv;
}