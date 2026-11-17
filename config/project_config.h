#ifndef PROJECT_CONFIG_H
#define PROJECT_CONFIG_H

#ifndef BOARD_PCA10059
#define BOARD_PCA10059
#endif

#define LED_BLINK_DELAY 500
#define LED_IN_CYCLE_DELAY 1500
#define LED_CYCLE_END_DELAY 3000

#define Y_BLINKS 6
#define R_BLINKS 5
#define G_BLINKS 8
#define B_BLINKS 6

#define L_NUM 4

#define LED_PWM_TOP       1000u
#define LED_FADE_STEPS    100u
#define LED_FADE_STEP_MS  5u
#define LED_PAUSE_MS      200u
#endif