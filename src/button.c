#include "button.h"

void esl_button_init() {
    nrf_gpio_cfg_input(ESL_MAIN_BUTTON, NRF_GPIO_PIN_PULLUP);
}

bool esl_button_get_state(esl_button_t button) {
    return nrf_gpio_pin_read(button) ? 0 : 1;
}

void esl_button_wait_until_holded() {
    while (!esl_button_get_state(ESL_MAIN_BUTTON)) {
    }
}
