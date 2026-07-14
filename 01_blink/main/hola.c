#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define NUM_PINS 6

static const int pins[NUM_PINS] = {4, 5, 6, 7, 15, 16};

void app_main(void)
{
    for (int i = 0; i < NUM_PINS; i++)
    {
        gpio_reset_pin(pins[i]);
        gpio_set_direction(pins[i], GPIO_MODE_OUTPUT);
    }
    while (1)
    {
        for (int i = 0; i < NUM_PINS; i++)
        {
            gpio_set_level(pins[i], 1);
            vTaskDelay(pdMS_TO_TICKS(80));
            gpio_set_level(pins[i], 0);
        }
        for (int i = NUM_PINS - 2; i > 0; i--)
        {
            gpio_set_level(pins[i], 1);
            vTaskDelay(pdMS_TO_TICKS(80));
            gpio_set_level(pins[i], 0);
        }
    }
}
