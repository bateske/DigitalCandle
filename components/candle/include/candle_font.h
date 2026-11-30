/*
 * Pixel fonts sized for the 9 x 16 matrix.
 *
 *   candle_font_5x7         Proportional upper case, digits and symbols.
 *                           Lower case is drawn as upper case.
 *   candle_font_3x5         Tiny digits for counters and timers.
 *   candle_font_digits_4x7  Clock digits; two fit side by side.
 *
 * Fonts cover printable ASCII (32..126). A character a font lacks falls back
 * to its upper case form, then to '?', then to a blank.
 */
#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint8_t width;   /* columns; 0 = not in this font */
    uint8_t rows[8]; /* one byte per row, bit 7 = leftmost column */
} candle_glyph_t;

typedef struct {
    uint8_t height;              /* rows per glyph */
    uint8_t spacing;             /* blank columns between glyphs */
    const candle_glyph_t *glyphs; /* 95 entries, ASCII 32..126 */
} candle_font_t;

extern const candle_font_t candle_font_5x7;
extern const candle_font_t candle_font_3x5;
extern const candle_font_t candle_font_digits_4x7;

/* Glyph that will be drawn for ch, after fallbacks. Never NULL. */
const candle_glyph_t *candle_font_glyph(const candle_font_t *font, char ch);

/* Width in columns of text drawn with this font (no trailing spacing). */
int candle_text_width(const candle_font_t *font, const char *text);

#ifdef __cplusplus
}
#endif
