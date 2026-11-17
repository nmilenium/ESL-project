#ifndef ESL_PWM_LED_H
#define ESL_PWM_LED_H

#include "project_config.h"
#include "nrf_drv_pwm.h"
#include "led.h"
#include <stdlib.h>

void esl_pwm_led_init();
void esl_pwm_led_set_sequence(uint8_t m_blink_counts[L_NUM]);
void esl_pwm_led_blink();
void esl_pwm_led_duty_cycle_led_step();
void els_pwm_led_duty_cycle_sequence_step();

#endif