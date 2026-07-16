#include <stdio.h>

#include "menu.h"
#include "../labs/system/system.h"
#include "../labs/gpio/gpio_lab.h"
#include "../labs/timing/timing_lab.h"

void menuStart(void)
{
    systemLab();
    timingLab();
    gpioLab();
}
