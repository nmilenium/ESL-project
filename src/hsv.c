#include "hsv.h"
#include "project_config.h"

esl_rgb_t esl_hsv_to_rgb(esl_hsv_t hsv)
{
    uint32_t h6 = (hsv.h % 100u) * 6u;

    uint32_t sector = h6 / 100u;
    uint32_t fraction = h6 % 100u;

    uint32_t peak =
        ((uint32_t)hsv.v * ESL_LED_PWM_TOP + 50u) / 100u;

    uint32_t c =
        (peak * hsv.s + 50u) / 100u;

    uint32_t x =
        (c * ((sector % 2u)
            ? 100u - fraction
            : fraction) + 50u) / 100u;

    uint32_t m = peak - c;

    esl_rgb_t rgb = {0, 0, 0};

    switch (sector) {
        case 0:
            rgb.r = c;
            rgb.g = x;
            break;

        case 1:
            rgb.r = x;
            rgb.g = c;
            break;

        case 2:
            rgb.g = c;
            rgb.b = x;
            break;

        case 3:
            rgb.g = x;
            rgb.b = c;
            break;

        case 4:
            rgb.r = x;
            rgb.b = c;
            break;

        case 5:
            rgb.r = c;
            rgb.b = x;
            break;
    }

    rgb.r += m;
    rgb.g += m;
    rgb.b += m;

    return rgb;
}