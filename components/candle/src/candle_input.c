#include "candle_input.h"

#include "driver/gpio.h"
#include "esp_check.h"
#include "esp_timer.h"

#include "candle_board.h"

static const char *TAG = "candle_input";

#define DEBOUNCE_US 25000
#define QUEUE_LEN 8

static bool s_button_ready;
static bool s_stable_down;
static bool s_raw_down;
static int64_t s_raw_changed_us;
static int64_t s_down_since_us;
static bool s_long_sent;

static candle_button_event_t s_queue[QUEUE_LEN];
static int s_head;
static int s_count;

static void push(candle_button_event_t e)
{
    if (s_count == QUEUE_LEN) {
        return; /* nobody is polling; drop rather than block */
    }
    s_queue[(s_head + s_count) % QUEUE_LEN] = e;
    s_count++;
}

esp_err_t candle_button_init(void)
{
    if (s_button_ready) {
        return ESP_OK;
    }
    gpio_config_t cfg = {
        .pin_bit_mask = 1ULL << CANDLE_PIN_BUTTON,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE, /* no external pull-up on IO0 */
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ESP_RETURN_ON_ERROR(gpio_config(&cfg), TAG, "configure button");
    s_raw_down = s_stable_down = gpio_get_level(CANDLE_PIN_BUTTON) == 0;
    s_raw_changed_us = esp_timer_get_time();
    s_button_ready = true;
    return ESP_OK;
}

static void update(void)
{
    if (!s_button_ready) {
        return;
    }
    int64_t now = esp_timer_get_time();
    bool raw = gpio_get_level(CANDLE_PIN_BUTTON) == 0;
    if (raw != s_raw_down) {
        s_raw_down = raw;
        s_raw_changed_us = now;
    }

    if (s_raw_down != s_stable_down && now - s_raw_changed_us >= DEBOUNCE_US) {
        s_stable_down = s_raw_down;
        if (s_stable_down) {
            s_down_since_us = now;
            s_long_sent = false;
            push(CANDLE_BUTTON_DOWN);
        } else {
            if (!s_long_sent) {
                push(CANDLE_BUTTON_CLICK);
            }
            push(CANDLE_BUTTON_UP);
        }
    }

    if (s_stable_down && !s_long_sent && now - s_down_since_us >= CANDLE_BUTTON_LONG_MS * 1000LL) {
        s_long_sent = true;
        push(CANDLE_BUTTON_LONG_PRESS);
    }
}

candle_button_event_t candle_button_poll(void)
{
    update();
    if (s_count == 0) {
        return CANDLE_BUTTON_NONE;
    }
    candle_button_event_t e = s_queue[s_head];
    s_head = (s_head + 1) % QUEUE_LEN;
    s_count--;
    return e;
}

bool candle_button_is_down(void)
{
    update();
    return s_stable_down;
}

esp_err_t candle_status_led_init(void)
{
    gpio_config_t cfg = {
        .pin_bit_mask = 1ULL << CANDLE_PIN_STATUS_LED,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ESP_RETURN_ON_ERROR(gpio_config(&cfg), TAG, "configure status LED");
    return gpio_set_level(CANDLE_PIN_STATUS_LED, 0);
}

void candle_status_led(bool on)
{
    gpio_set_level(CANDLE_PIN_STATUS_LED, on ? 1 : 0);
}
