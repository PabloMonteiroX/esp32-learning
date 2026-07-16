#include <stdio.h>

#include "menu.h"
#include "../labs/system/system.h"
#include "../labs/gpio/gpio_lab.h"

void menuStart(void)
{
    systemLab();
    gpioLab();
}
