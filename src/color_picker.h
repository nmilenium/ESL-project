#ifndef ESL_COLOR_PICKER_H
#define ESL_COLOR_PICKER_H

#include <stdbool.h>
#include "hsv.h"

typedef enum {
    ESL_INPUT_NONE = 0,
    ESL_INPUT_HUE,
    ESL_INPUT_SATURATION,
    ESL_INPUT_VALUE,
    ESL_INPUT_MODE_COUNT
} esl_input_mode_t;

void esl_color_picker_init(void);
void esl_color_picker_next_mode(void);
void esl_color_picker_show(void);

bool esl_color_picker_adjust(void);

esl_input_mode_t esl_color_picker_get_mode(void);
esl_hsv_t esl_color_picker_get_hsv(void);

#endif