/*
 * The LED matrix: an IS31FL3731 driving 144 amber LEDs over I2C.
 *
 * candle_display_show() takes a canvas of perceptual brightness, applies a
 * CIE 1931 lightness curve and the global brightness, writes the result to
 * the driver's hidden frame and then flips to it, so frames never tear.
 *
 * Call the display functions from one task only.
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "driver/i2c_master.h"
#include "esp_err.h"

#include "candle_gfx.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Create the I2C bus, find the IS31FL3731 and blank the matrix.
 * Safe to call more than once; later calls do nothing. */
esp_err_t candle_display_init(void);

/* Show a canvas. Blocks while the frame goes out over I2C: about 15 ms at the
 * default 100 kHz clock, about 4 ms at 400 kHz (menuconfig: Digital Candle). */
esp_err_t candle_display_show(const candle_canvas_t *canvas);

/* Show raw PWM duty values (0..255, linear light output) with no lightness
 * curve and no global brightness. For people porting their own pipelines. */
esp_err_t candle_display_show_raw(const uint8_t pwm[CANDLE_H][CANDLE_W]);

/* Global brightness applied on top of every frame, 0..255. Default 255.
 * Scales light output linearly, after the lightness curve. */
void candle_display_set_brightness(uint8_t level);
uint8_t candle_display_get_brightness(void);

/* Put the driver in software shutdown (all LEDs off, frame kept) or wake it. */
esp_err_t candle_display_enable(bool on);

/* The candle's I2C bus, for adding your own devices to it. Valid after
 * candle_display_init(). */
i2c_master_bus_handle_t candle_i2c_bus(void);

/* Map a matrix coordinate to the IS31FL3731 LED index (0..143), which is the
 * offset from its PWM register 0x24. Exposed for documentation and tests. */
int candle_display_led_index(int x, int y);

#ifdef __cplusplus
}
#endif
