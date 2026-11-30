/*
 * Digital Candle SDK.
 *
 * Include this one header to get everything:
 *
 *   #include "candle.h"
 *
 *   void app_main(void)
 *   {
 *       candle_init();
 *       candle_canvas_t c;
 *       while (true) {
 *           candle_clear(&c, 0);
 *           candle_set(&c, 4, 8, 255);
 *           candle_show(&c);
 *           candle_frame_sync(30);
 *       }
 *   }
 *
 * See docs/api.md for the full reference.
 */
#pragma once

#include <stdint.h>

#include "esp_err.h"

#include "candle_board.h"
#include "candle_display.h"
#include "candle_font.h"
#include "candle_gfx.h"
#include "candle_input.h"

#ifdef __cplusplus
extern "C" {
#endif

#define CANDLE_SDK_VERSION_MAJOR 0
#define CANDLE_SDK_VERSION_MINOR 1
#define CANDLE_SDK_VERSION_PATCH 0

/* Bring up the display, the button and the status LED. Logs and returns an
 * error if the LED driver does not answer on I2C. */
esp_err_t candle_init(void);

/* Shorthand for candle_display_show(). */
static inline esp_err_t candle_show(const candle_canvas_t *canvas)
{
    return candle_display_show(canvas);
}

/* Sleep until the next frame boundary for the given frame rate, measured from
 * the previous call. Keeps a steady rhythm even when frames take different
 * amounts of time. Returns the seconds elapsed since the previous call
 * (use it as dt for animation). The first call returns 1/fps. */
float candle_frame_sync(uint32_t fps);

/* Seconds since boot. */
float candle_seconds(void);

/* Hardware random numbers. */
uint32_t candle_random(void);
float candle_random_float(void); /* [0, 1) */
int candle_random_range(int lo, int hi_exclusive);

#ifdef __cplusplus
}
#endif
