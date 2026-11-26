#ifndef ESL_PWM_LED_H
#define ESL_PWM_LED_H

#include <stdint.h>

#include "project_config.h"

void esl_pwm_led_init(uint8_t blinks_num[L_NUM]);
void esl_pwm_led_start_sequence();
void esl_pwm_led_stop_sequence();
void esl_pwm_led_resume_sequence();
void esl_pwm_led_toggle_sequence();

#endif
