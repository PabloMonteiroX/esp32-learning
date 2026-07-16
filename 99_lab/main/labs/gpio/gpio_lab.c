#include <stdbool.h>

#include "gpio_lab.h"

#include "driver/gpio.h"
#include "esp_log.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

/*----------------------------------------------------------
 * GPIO Configuration
 *---------------------------------------------------------*/

#define LED_GPIO        GPIO_NUM_4
#define BUTTON_GPIO     GPIO_NUM_5

#define GPIO_LOW        0
#define GPIO_HIGH       1

/*----------------------------------------------------------
 * Types
 *---------------------------------------------------------*/

typedef struct
{
    bool ledState;
    int lastButton;

} gpioLabState_t;

/*----------------------------------------------------------
 * Module State
 *---------------------------------------------------------*/

static const char *TAG = "GPIO";

static gpioLabState_t gpioState = {
    .ledState = false,
    .lastButton = GPIO_HIGH
};

/*----------------------------------------------------------
 * GPIO Configuration
 *---------------------------------------------------------*/

/*
 * Configure the LED GPIO as a digital output.
 */
static void configureLed(void)
{
    gpio_config_t ledConfig = {
        .pin_bit_mask = (1ULL << LED_GPIO),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    gpio_config(&ledConfig);
}

/*
 * Configure the button GPIO as a digital input
 * using the internal pull-up resistor.
 */
static void configureButton(void)
{
    gpio_config_t buttonConfig = {
        .pin_bit_mask = (1ULL << BUTTON_GPIO),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    gpio_config(&buttonConfig);
}

/*----------------------------------------------------------
 * Information
 *---------------------------------------------------------*/

/*
 * Display basic information about this laboratory.
 */
static void printLabInfo(void)
{
    ESP_LOGI(TAG, "========================================");
    ESP_LOGI(TAG, "GPIO LAB");
    ESP_LOGI(TAG, "LED GPIO    : %d", LED_GPIO);
    ESP_LOGI(TAG, "BUTTON GPIO : %d", BUTTON_GPIO);
    ESP_LOGI(TAG, "========================================");
}

/*----------------------------------------------------------
 * Hardware Access
 *---------------------------------------------------------*/

/*
 * Read the current button level.
 */
static int readButton(void)
{
    return gpio_get_level(BUTTON_GPIO);
}

/*
 * Update the LED output according to the
 * current software state.
 */
static void updateLed(void)
{
    gpio_set_level(
        LED_GPIO,
        gpioState.ledState ? GPIO_HIGH : GPIO_LOW
    );
}

/*----------------------------------------------------------
 * GPIO Logic
 *---------------------------------------------------------*/

/*
 * Process the button state.
 *
 * The button uses the internal pull-up resistor:
 *
 * Released -> HIGH
 * Pressed  -> LOW
 *
 * The LED changes state only when a falling edge
 * (HIGH -> LOW) is detected.
 */
static void processButton(void)
{
    int button = readButton();

    if (button == GPIO_LOW &&
        gpioState.lastButton == GPIO_HIGH)
    {
        gpioState.ledState = !gpioState.ledState;

        ESP_LOGI(
            TAG,
            "LED State: %s",
            gpioState.ledState ? "ON" : "OFF");
    }

    gpioState.lastButton = button;
}

/*----------------------------------------------------------
 * Main Loop
 *---------------------------------------------------------*/

/*
 * Execute the GPIO laboratory.
 */
static void gpioRun(void)
{
    /* Apply the initial LED state. */
    updateLed();

    while (true)
    {
        processButton();

        updateLed();

        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

/*----------------------------------------------------------
 * Public Interface
 *---------------------------------------------------------*/

/*
 * Entry point of the GPIO laboratory.
 */
void gpioLab(void)
{
    configureLed();

    configureButton();

    printLabInfo();

    gpioRun();
}
