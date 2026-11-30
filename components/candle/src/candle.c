#include "candle.h"

#include "esp_check.h"
#include "esp_log.h"
#include "esp_random.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "candle";

esp_err_t candle_init(void)
{
    ESP_LOGI(TAG, "Digital Candle SDK %d.%d.%d", CANDLE_SDK_VERSION_MAJOR, CANDLE_SDK_VERSION_MINOR,
             CANDLE_SDK_VERSION_PATCH);
    ESP_RETURN_ON_ERROR(candle_status_led_init(), TAG, "status LED");
    ESP_RETURN_ON_ERROR(candle_button_init(), TAG, "button");
    ESP_RETURN_ON_ERROR(candle_display_init(), TAG, "display");
    return ESP_OK;
}

float candle_frame_sync(uint32_t fps)
{
    static int64_t next_us;
    static int64_t last_us;
    if (fps == 0) {
        fps = 1;
    }
    const int64_t period = 1000000LL / fps;
    int64_t now = esp_timer_get_time();

    if (next_us == 0) {
        next_us = now + period;
        last_us = now;
    }

    /* Sleep in RTOS ticks while there is at least one tick to spare, then
     * yield until the deadline. Small overshoot, no busy-wait for long. */
    const int64_t tick_us = 1000000LL / configTICK_RATE_HZ;
    while (true) {
        now = esp_timer_get_time();
        int64_t left = next_us - now;
        if (left <= 0) {
            break;
        }
        if (left > tick_us) {
            vTaskDelay((TickType_t)(left / tick_us));
        } else {
            taskYIELD();
        }
    }

    next_us += period;
    if (now - next_us > period) {
        next_us = now + period; /* fell far behind (debugger, long frame): resync */
    }

    float dt = (now - last_us) / 1e6f;
    last_us = now;
    return dt > 0 ? dt : 1.0f / fps;
}

float candle_seconds(void)
{
    return esp_timer_get_time() / 1e6f;
}

uint32_t candle_random(void)
{
    return esp_random();
}

float candle_random_float(void)
{
    return (esp_random() >> 8) * (1.0f / 16777216.0f);
}

int candle_random_range(int lo, int hi_exclusive)
{
    if (hi_exclusive <= lo) {
        return lo;
    }
    return lo + (int)(esp_random() % (uint32_t)(hi_exclusive - lo));
}
