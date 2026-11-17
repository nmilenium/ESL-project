#include <blinky.h>
#include "pwm_led.h"

int main(void)
{
    pwm_init();
    while (1)
    {
       __WFE();
    }
}