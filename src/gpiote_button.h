
#ifndef GPIOTE_BUTTON_H
#define GPIOTE_BUTTON_H

#include <stdbool.h>

typedef enum {
    ESL_BUTTON_EVT_DOUBLE_CLICK,
    ESL_BUTTON_EVT_HOLD_STEP,
    ESL_BUTTON_EVT_HOLD_END
} esl_button_event_t;

typedef void (*esl_button_event_handler_t)(
    esl_button_event_t event
);

void esl_gpiote_button_init(void);

void esl_gpiote_button_set_handler(
    esl_button_event_handler_t handler
);

#endif
