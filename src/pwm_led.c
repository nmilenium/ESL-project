#include "pwm_led.h"

#include <stdint.h>
#include <string.h>
#include <stdbool.h>

#include "app_error.h"
#include "app_util_platform.h"

#include "led.h"
#include "nrf_drv_pwm.h"
#include "nrf_pwm.h"
#include "project_config.h"

#include "nrf_log.h"

static nrf_drv_pwm_t esl_pwm = NRF_DRV_PWM_INSTANCE(0);
static nrf_pwm_values_individual_t esl_sequence_values;
static nrf_pwm_values_individual_t esl_manual_values;
static volatile bool esl_pwm_manual_mode = false;
static nrf_pwm_values_individual_t esl_dma_values[2];
static nrf_pwm_sequence_t esl_sequences[2];

static uint8_t esl_pwm_led_blinks_num[L_NUM];
static uint8_t esl_pwm_phase;
static uint8_t blinks_done;
static bool sequence_done;
static volatile bool esl_pwm_sequence_going;

static void reset_sequence() {
    esl_sequence_values.channel_0 = 0;
    esl_sequence_values.channel_1 = 0;
    esl_sequence_values.channel_2 = 0;
    esl_sequence_values.channel_3 = 0;

    esl_pwm_phase = 0;
    blinks_done = 0;
    sequence_done = false;
}


static void advance_blinky(void)
{
    if (sequence_done) {
        reset_sequence();
    }

    uint8_t channel = esl_pwm_phase >> 1;
    bool down = (esl_pwm_phase & 1) != 0;

    uint16_t *p_channels =
        (uint16_t *)&esl_sequence_values;

    uint16_t value = p_channels[channel];

    if (down) {
        if (value <= ESL_LED_PWM_STEP) {
            value = 0;
            blinks_done++;

            if (blinks_done >= esl_pwm_led_blinks_num[channel]) {
                blinks_done = 0;

                if (channel == 3) {
                    sequence_done = true;
                } else {
                    esl_pwm_phase =
                        (uint8_t)((channel + 1) * 2);
                }
            } else {
                esl_pwm_phase = (uint8_t)(channel * 2);
            }
        } else {
            value -= ESL_LED_PWM_STEP;
        }
    } else {
        uint32_t next =
            (uint32_t)value + ESL_LED_PWM_STEP;

        if (next >= ESL_LED_PWM_TOP) {
            value = ESL_LED_PWM_TOP;
            esl_pwm_phase++;
        } else {
            value = (uint16_t)next;
        }
    }

    p_channels[channel] = value;
}


static void esl_pwm_handler(nrf_drv_pwm_evt_type_t event_type)
{
    uint8_t buffer_index;

    switch (event_type) {
        case NRF_DRV_PWM_EVT_END_SEQ0:
            buffer_index = 0;
            break;

        case NRF_DRV_PWM_EVT_END_SEQ1:
            buffer_index = 1;
            break;

        default:
            return;
    }

    CRITICAL_REGION_ENTER();

    if (esl_pwm_manual_mode) {
        esl_dma_values[buffer_index] =
            esl_manual_values;
    } else {
        if (esl_pwm_sequence_going) {
            advance_blinky();
        }

        esl_dma_values[buffer_index] =
            esl_sequence_values;
    }

    CRITICAL_REGION_EXIT();
}


void esl_pwm_led_init(uint8_t blinks_num[L_NUM])
{
    nrf_drv_pwm_config_t config = {
        .output_pins = {
            ESL_LED_YELLOW | NRF_DRV_PWM_PIN_INVERTED,
            ESL_LED_RED   | NRF_DRV_PWM_PIN_INVERTED,
            ESL_LED_GREEN | NRF_DRV_PWM_PIN_INVERTED,
            ESL_LED_BLUE  | NRF_DRV_PWM_PIN_INVERTED
        },

        .irq_priority = APP_IRQ_PRIORITY_LOWEST,
        .base_clock = NRF_PWM_CLK_1MHz,
        .count_mode = NRF_PWM_MODE_UP,
        .top_value = ESL_LED_PWM_TOP,
        .load_mode = NRF_PWM_LOAD_INDIVIDUAL,
        .step_mode = NRF_PWM_STEP_AUTO
    };

    APP_ERROR_CHECK(
        nrf_drv_pwm_init(
            &esl_pwm,
            &config,
            esl_pwm_handler
        )
    );

    reset_sequence();

    memcpy(
        esl_pwm_led_blinks_num,
        blinks_num,
        L_NUM * sizeof(uint8_t)
    );

    for (uint8_t i = 0; i < 2; i++) {
        esl_dma_values[i] = esl_sequence_values;

        esl_sequences[i].values.p_individual =
            &esl_dma_values[i];

        esl_sequences[i].length =
            NRF_PWM_VALUES_LENGTH(esl_dma_values[i]);

        esl_sequences[i].repeats = 0;
        esl_sequences[i].end_delay = 0;
    

        nrf_drv_pwm_complex_playback(
            &esl_pwm,
            &esl_sequences[0],
            &esl_sequences[1],
            1,
            NRF_DRV_PWM_FLAG_LOOP |
            NRF_DRV_PWM_FLAG_SIGNAL_END_SEQ0 |
            NRF_DRV_PWM_FLAG_SIGNAL_END_SEQ1 |
            NRF_DRV_PWM_FLAG_NO_EVT_FINISHED
        );
    }
}

void esl_pwm_led_start_sequence() { esl_pwm_sequence_going = true; }

void esl_pwm_led_stop_sequence() { esl_pwm_sequence_going = false; }
void esl_pwm_led_resume_sequence() { esl_pwm_sequence_going = true; }

void esl_pwm_led_toggle_sequence()
{
    if (esl_pwm_manual_mode) {
        return;
    }
    esl_pwm_sequence_going =
        !esl_pwm_sequence_going;

    if (esl_pwm_sequence_going) {
        NRF_LOG_INFO("PWM sequence started");
    } else {
        NRF_LOG_INFO("PWM sequence paused");
        NRF_LOG_INFO(
        "PWM values: Y=%u R=%u G=%u B=%u",
        esl_sequence_values.channel_0,
        esl_sequence_values.channel_1,
        esl_sequence_values.channel_2,
        esl_sequence_values.channel_3
    );
    }
}

void esl_pwm_led_use_blinky(void)
{
    CRITICAL_REGION_ENTER();

    esl_pwm_manual_mode = false;

    CRITICAL_REGION_EXIT();
}

void esl_pwm_led_set_rgb(uint16_t r, uint16_t g, uint16_t b)
{
    if (r > ESL_LED_PWM_TOP) {
        r = ESL_LED_PWM_TOP;
    }

    if (g > ESL_LED_PWM_TOP) {
        g = ESL_LED_PWM_TOP;
    }

    if (b > ESL_LED_PWM_TOP) {
        b = ESL_LED_PWM_TOP;
    }

    CRITICAL_REGION_ENTER();

    esl_manual_values.channel_0 = 0;
    esl_manual_values.channel_1 = r;
    esl_manual_values.channel_2 = g;
    esl_manual_values.channel_3 = b;

    esl_pwm_manual_mode = true;

    CRITICAL_REGION_EXIT();
}


