#ifndef ESL_BUTTON_H
#define ESL_BUTTON_H

#include "nrf_gpio.h"

typedef enum {
    ESL_MAIN_BUTTON = NRF_GPIO_PIN_MAP(1, 6)
} esl_button_t;

void esl_button_init();
bool esl_button_get_state(esl_button_t button);
void esl_button_wait_until_holded();

#endif