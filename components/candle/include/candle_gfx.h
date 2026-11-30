/*
 * Drawing on the 9 x 16 matrix.
 *
 * A canvas holds one brightness value (0..255) per LED. Values are perceptual:
 * 128 looks about half as bright as 255. candle_display_show() converts them
 * to PWM duty with a lightness curve, so you never deal with gamma yourself.
 *
 * Coordinates: x = column 0..8 (left to right), y = row 0..15 (top to bottom),
 * looking at the front of the candle. Drawing outside the matrix is clipped,
 * so negative and oversized coordinates are fine.
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "candle_board.h"
#include "candle_font.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint8_t px[CANDLE_H][CANDLE_W]; /* px[y][x] */
} candle_canvas_t;

/* How a drawing call combines with what is already on the canvas. */
typedef enum {
    CANDLE_OP_SET = 0, /* overwrite */
    CANDLE_OP_MAX,     /* keep the brighter value (sprites over a background) */
    CANDLE_OP_ADD,     /* add, saturating at 255 (glows, particles) */
} candle_op_t;

/* Fill the whole canvas with one level (0 = all off). */
void candle_clear(candle_canvas_t *c, uint8_t level);

/* Scale every pixel by keep/256. Call once per frame for trails:
 * candle_fade(&c, 220) leaves a short tail, 250 a long one. */
void candle_fade(candle_canvas_t *c, uint8_t keep);

void candle_set(candle_canvas_t *c, int x, int y, uint8_t level);
uint8_t candle_get(const candle_canvas_t *c, int x, int y); /* 0 outside the matrix */
void candle_plot(candle_canvas_t *c, int x, int y, uint8_t level, candle_op_t op);

/* Lines and rectangles. Ends and edges are inclusive. */
void candle_hline(candle_canvas_t *c, int x0, int x1, int y, uint8_t level);
void candle_vline(candle_canvas_t *c, int x, int y0, int y1, uint8_t level);
void candle_line(candle_canvas_t *c, int x0, int y0, int x1, int y1, uint8_t level);
void candle_rect(candle_canvas_t *c, int x, int y, int w, int h, uint8_t level);
void candle_fill_rect(candle_canvas_t *c, int x, int y, int w, int h, uint8_t level);

/* Light a point at a sub-pixel position, spread over the four nearest LEDs.
 * Pixel centres sit at integer + 0.5, so (4.5, 8.5) is exactly one LED.
 * Moving a dot by small fractions each frame reads as smooth motion. */
void candle_dot(candle_canvas_t *c, float x, float y, uint8_t level);

/*
 * 1-bit bitmap: one byte per row, bit 7 = leftmost column, up to 8 wide.
 * Lit bits are drawn at `level` with CANDLE_OP_MAX; unlit bits are skipped.
 */
void candle_bitmap(candle_canvas_t *c, int x, int y, const uint8_t *rows, int w, int h, uint8_t level);

/*
 * Text. Draws left to right from (x, y) = top-left of the first glyph and
 * returns the x just past the last glyph, so you can chain calls. To scroll,
 * draw at a decreasing x each frame (see examples/scroll_text).
 */
int candle_text(candle_canvas_t *c, const candle_font_t *font, int x, int y, const char *text, uint8_t level);

/* Copy another canvas onto this one, shifted by (dx, dy), combining with op. */
void candle_blit(candle_canvas_t *dst, const candle_canvas_t *src, int dx, int dy, candle_op_t op);

#ifdef __cplusplus
}
#endif
