/*
 * button: read the BOOT button and drive the status LED.
 *
 *   click        next brightness level (dim, medium, bright), shown as bars
 *   long press   turn the matrix off, or back on
 *
 * The status LED lights while the button is held.
 *
 * The BOOT button is also how you force the candle into its bootloader: hold
 * it while pressing RESET (or while plugging in USB). That does not get in
 * the way of using it in your app once the app is running.
 */
#include "candle.h"
#include "esp_log.h"

static const char *TAG = "button";

static const uint8_t kLevels[] = {40, 120, 255};
#define NUM_LEVELS (sizeof(kLevels) / sizeof(kLevels[0]))

void app_main(void)
{
    ESP_ERROR_CHECK(candle_init());

    int level = NUM_LEVELS - 1;
    bool display_on = true;
    candle_display_set_brightness(kLevels[level]);

    candle_canvas_t canvas;

    while (true) {
        candle_button_event_t e;
        while ((e = candle_button_poll()) != CANDLE_BUTTON_NONE) {
            switch (e) {
            case CANDLE_BUTTON_CLICK:
                level = (level + 1) % NUM_LEVELS;
                candle_display_set_brightness(kLevels[level]);
                ESP_LOGI(TAG, "brightness %d", kLevels[level]);
                break;
            case CANDLE_BUTTON_LONG_PRESS:
                display_on = !display_on;
                candle_display_enable(display_on);
                ESP_LOGI(TAG, "display %s", display_on ? "on" : "off");
                break;
            default:
                break;
            }
        }

        candle_status_led(candle_button_is_down());

        /* One bar per level, filled up to the current one. */
        candle_clear(&canvas, 0);
        for (int i = 0; i < (int)NUM_LEVELS; i++) {
            int y = CANDLE_H - 4 - i * 5;
            candle_fill_rect(&canvas, 1, y, CANDLE_W - 2, 3, i <= level ? 255 : 25);
        }

        candle_show(&canvas);
        candle_frame_sync(60);
    }
}
