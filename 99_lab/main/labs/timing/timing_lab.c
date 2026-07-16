#include <stdbool.h>
#include <inttypes.h>

#include "timing_lab.h"

#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_timer.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

/*----------------------------------------------------------
* Configuration
*---------------------------------------------------------*/

#define LED_GPIO            GPIO_NUM_4

#define PERIOD_MS           100
#define WORKLOAD_MS         30
#define ITERATIONS          50

#define SHORT_DELAY_MS      5
#define TRUNC_ITERATIONS    10

#define US_PER_MS           1000

/*----------------------------------------------------------
 * Module State
 *---------------------------------------------------------*/

static const char *TAG = "TIMING";

/*----------------------------------------------------------
 * GPIO Configuration
 *---------------------------------------------------------*/

/*
 * Configure the LED GPIO as a digital output.
 */
static void timingConfigureLed(void)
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

/*----------------------------------------------------------
 * Instrumentation
 *---------------------------------------------------------*/

/*
 * Simulate a CPU workload of the given duration.
 *
 * DELIBERATE bounded busy-wait: this is a workload
 * simulator for the experiment, not a delay.
 */
static void timingBusyWork(int ms)
{
    int64_t start = esp_timer_get_time();

    while (esp_timer_get_time() - start < (int64_t)ms * US_PER_MS)
    {
        /* Burn CPU on purpose. */
    }
}

/*
 * Log one iteration: real elapsed time vs ideal,
 * and the accumulated error.
 */
static void timingLogIteration(int i, int64_t phaseStart, int periodMs)
{
    int64_t elapsedMs = (esp_timer_get_time() - phaseStart) / US_PER_MS;
    int64_t idealMs = (int64_t)(i + 1) * periodMs;

    ESP_LOGI(TAG,
             "iter %3d | real %6" PRId64 " ms | ideal %6" PRId64
             " ms | drift %5" PRId64 " ms",
             i,
             elapsedMs,
             idealMs,
             elapsedMs - idealMs);
}

/*----------------------------------------------------------
 * Phase A: Relative Delay Drift
 *---------------------------------------------------------*/

/*
 * Blink using vTaskDelay() after a fixed workload.
 *
 * vTaskDelay() waits PERIOD_MS from the moment it is
 * called, so the workload time ADDS to every period:
 * the error accumulates.
 */
static void timingPhaseDrift(void)
{
    bool ledState = false;

    ESP_LOGI(TAG, "========================================");
    ESP_LOGI(TAG, "PHASE A: vTaskDelay (relative)");
    ESP_LOGI(TAG, "Period %d ms + workload %d ms",
             PERIOD_MS, WORKLOAD_MS);
    ESP_LOGI(TAG, "========================================");

    int64_t phaseStart = esp_timer_get_time();

    for (int i = 0; i < ITERATIONS; i++)
    {
        timingBusyWork(WORKLOAD_MS);

        ledState = !ledState;
        gpio_set_level(LED_GPIO, ledState);

        vTaskDelay(pdMS_TO_TICKS(PERIOD_MS));

        timingLogIteration(i, phaseStart, PERIOD_MS);
    }
}

/*----------------------------------------------------------
 * Phase B: Absolute Period
 *---------------------------------------------------------*/

/*
 * Blink using vTaskDelayUntil() after the same workload.
 *
 * The wake-up time is computed from an ABSOLUTE reference
 * (lastWake), not from the moment of the call: the workload
 * time is absorbed and the error does not accumulate.
 */
static void timingPhaseAbsolute(void)
{
    bool ledState = false;

    ESP_LOGI(TAG, "========================================");
    ESP_LOGI(TAG, "PHASE B: vTaskDelayUntil (absolute)");
    ESP_LOGI(TAG, "Period %d ms + workload %d ms",
             PERIOD_MS, WORKLOAD_MS);
    ESP_LOGI(TAG, "========================================");

    int64_t phaseStart = esp_timer_get_time();

    TickType_t lastWake = xTaskGetTickCount();

    for (int i = 0; i < ITERATIONS; i++)
    {
        timingBusyWork(WORKLOAD_MS);

        ledState = !ledState;
        gpio_set_level(LED_GPIO, ledState);

        vTaskDelayUntil(&lastWake, pdMS_TO_TICKS(PERIOD_MS));

        timingLogIteration(i, phaseStart, PERIOD_MS);
    }
}

/*----------------------------------------------------------
 * Phase C: Tick Truncation
 *---------------------------------------------------------*/

/*
 * Request a delay SHORTER than one tick.
 *
 * With CONFIG_FREERTOS_HZ = 100 (tick = 10 ms),
 * pdMS_TO_TICKS(5) truncates to 0 ticks:
 * vTaskDelay(0) does not block, it only yields.
 *
 * Measured: each ESP_LOGI in the loop costs ~4 ms of
 * UART transmission time, dominating the loop period.
 * Instrumentation is not free.
 */
static void timingPhaseTruncation(void)
{
    ESP_LOGI(TAG, "========================================");
    ESP_LOGI(TAG, "PHASE C: truncation below one tick");
    ESP_LOGI(TAG, "Requested delay: %d ms", SHORT_DELAY_MS);
    ESP_LOGI(TAG, "pdMS_TO_TICKS(%d) = %d ticks",
             SHORT_DELAY_MS,
             (int)pdMS_TO_TICKS(SHORT_DELAY_MS));
    ESP_LOGI(TAG, "========================================");

    int64_t phaseStart = esp_timer_get_time();

    for (int i = 0; i < TRUNC_ITERATIONS; i++)
    {
        vTaskDelay(pdMS_TO_TICKS(SHORT_DELAY_MS));

        ESP_LOGI(TAG,
                 "iter %2d | elapsed %6" PRId64 " us",
                 i,
                 esp_timer_get_time() - phaseStart);
    }
}

/*----------------------------------------------------------
 * Public Interface
 *---------------------------------------------------------*/

/*
 * Entry point of the timing laboratory.
 */
void timingLab(void)
{
    timingConfigureLed();

    timingPhaseDrift();

    timingPhaseAbsolute();

    timingPhaseTruncation();
}
