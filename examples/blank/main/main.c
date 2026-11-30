/*
 * blank: the smallest useful candle app. Copy this folder to start your own.
 *
 * It draws one slowly breathing pixel in the middle of the matrix.
 */
#include <math.h>

#include "candle.h"

void app_main(void)
{
    ESP_ERROR_CHECK(candle_init());

    candle_canvas_t canvas;

    while (true) {
        float t = candle_seconds();

        candle_clear(&canvas, 0);

        /* Your drawing goes here. */
        uint8_t level = (uint8_t)(128 + 127 * sinf(t * 2.0f));
        candle_set(&canvas, 4, 8, level);

        candle_show(&canvas);
        candle_frame_sync(30);
    }
}
