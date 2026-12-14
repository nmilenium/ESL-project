#ifndef ESL_HSV_H
#define ESL_HSV_H

#include <stdint.h>

typedef struct {
    uint8_t h;
    uint8_t s;
    uint8_t v;
} esl_hsv_t;

typedef struct {
    uint16_t r;
    uint16_t g;
    uint16_t b;
} esl_rgb_t;

esl_rgb_t esl_hsv_to_rgb(esl_hsv_t hsv);

#endif