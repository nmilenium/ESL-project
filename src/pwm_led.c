#include "pwm_led.h"

static uint8_t m_blink_counts[L_NUM];

static uint8_t m_blinks_done   = 0;
static bool    m_sequence_done = false;

static nrf_drv_pwm_t m_pwm0 = NRF_DRV_PWM_INSTANCE(0);
static uint16_t                    m_top;
static uint16_t                    m_step;
static uint8_t                     m_phase;
static nrf_pwm_values_individual_t m_seq_values;
static nrf_pwm_sequence_t const    m_seq =
{
    .values.p_individual = &m_seq_values,
    .length              = NRF_PWM_VALUES_LENGTH(m_seq_values),
    .repeats             = 0,
    .end_delay           = 0
};

static void esl_pwm_handler(nrf_drv_pwm_evt_type_t event_type)
{
    if (event_type == NRF_DRV_PWM_EVT_FINISHED)
    {
        if (m_sequence_done)
        {
            m_seq_values.channel_0 = 0;
            m_seq_values.channel_1 = 0;
            m_seq_values.channel_2 = 0;
            m_seq_values.channel_3 = 0;
            m_phase                = 0;

            m_blinks_done  = 0;
            m_sequence_done = false;
        }
        uint8_t channel    = m_phase >> 1;
        bool down = (m_phase & 1u) != 0;

        uint16_t * p_channels = (uint16_t *)&m_seq_values;
        uint16_t value = p_channels[channel];
        if (!down)
        {
            uint32_t next = (uint32_t)value + m_step;

            if (next >= m_top)
            {
                value = m_top;
                m_phase++;
            }
            else
            {
                value = (uint16_t)next;
            }
        }
        else
        {
            if (value <= m_step)
            {
                value = 0;
                m_blinks_done++;

                if (m_blinks_done >= m_blink_counts[channel])
                {
                    m_blinks_done = 0;

                    if (channel == 3)
                    {
                        m_sequence_done = true;
                    }
                    else
                    {
                        m_phase = (uint8_t)((channel + 1u) * 2u);
                    }
                }
                else
                {
                    m_phase = (uint8_t)(channel * 2u);
                }
            }
            else
            {
                value -= m_step;
            }
        }
        p_channels[channel] = value;
    }
}

void esl_pwm_init(uint8_t blinks_counts[4], uint8_t top_value, void (*esl_pwm_handler)(nrf_drv_pwm_evt_type_t))
{
    nrf_drv_pwm_config_t const config0 =
    {
        .output_pins =
        {
            ESL_LED_YELLOW | NRF_DRV_PWM_PIN_INVERTED,
            ESL_LED_RED    | NRF_DRV_PWM_PIN_INVERTED,
            ESL_LED_GREEN  | NRF_DRV_PWM_PIN_INVERTED,
            ESL_LED_BLUE   | NRF_DRV_PWM_PIN_INVERTED
        },
        .irq_priority = APP_IRQ_PRIORITY_LOWEST,
        .base_clock   = NRF_PWM_CLK_1MHz,
        .count_mode   = NRF_PWM_MODE_UP,
        .top_value    = m_top,
        .load_mode    = NRF_PWM_LOAD_INDIVIDUAL,
        .step_mode    = NRF_PWM_STEP_AUTO
    };
    nrf_drv_pwm_init(&m_pwm0, &config0, esl_pwm_handler);

    m_seq_values.channel_0 = 0;
    m_seq_values.channel_1 = 0;
    m_seq_values.channel_2 = 0;
    m_seq_values.channel_3 = 0;
    m_phase                = 0;

    m_blinks_done  = 0;
    m_sequence_done = false;

    (void)nrf_drv_pwm_simple_playback(&m_pwm0, &m_seq, 1, NRF_DRV_PWM_FLAG_LOOP);
}

void esl_pwm_led_set_sequence(uint8_t *blink_counts)
{
    memcpy(m_blink_counts, blink_counts, sizeof(*blink_counts) * L_NUM);
}