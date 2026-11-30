/*
 * scroll_text: scroll a message across the matrix.
 *
 * The matrix is 9 columns wide, so text moves sideways through the middle of
 * the candle. A clock readout in the 3 x 5 font sits underneath.
 *
 * Change MESSAGE to whatever you like. Lower case is drawn as upper case.
 */
#include <stdio.h>

#include "candle.h"

#define MESSAGE "HELLO FROM THE DIGITAL CANDLE"
#define SPEED_COLS_PER_SEC 8.0f
#define FPS 30

void app_main(void)
{
    ESP_ERROR_CHECK(candle_init());

    const candle_font_t *font = &candle_font_5x7;
    const int text_w = candle_text_width(font, MESSAGE);
    const int text_y = 2; /* rows 2..8 */

    candle_canvas_t canvas;
    float offset = 0;

    while (true) {
        float dt = candle_frame_sync(FPS);

        offset += SPEED_COLS_PER_SEC * dt;
        if (offset > text_w + CANDLE_W) {
            offset = 0; /* start again from the right edge */
        }

        candle_clear(&canvas, 0);
        candle_text(&canvas, font, CANDLE_W - (int)offset, text_y, MESSAGE, 255);

        /* Seconds since boot, bottom-aligned in the tiny font. */
        char secs[8];
        snprintf(secs, sizeof(secs), "%02d", (int)candle_seconds() % 100);
        int w = candle_text_width(&candle_font_3x5, secs);
        candle_text(&canvas, &candle_font_3x5, (CANDLE_W - w) / 2, 11, secs, 70);

        candle_show(&canvas);
    }
}
