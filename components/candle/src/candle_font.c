/*
 * Pixel fonts for the 9 x 16 matrix. Generated from the Digital Candle site's
 * font tables (site/js/led/font.js). Each glyph row is one byte, bit 7 = the
 * leftmost column. Width 0 marks a character the font does not have.
 */
#include "candle_font.h"

#include <stdbool.h>
#include <stddef.h>

/* Proportional 5 x 7: A-Z, 0-9 and common symbols. Lower case draws as upper case. */
static const candle_glyph_t candle_font_5x7_glyphs[95] = {
    {3, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}}, /*   */
    {1, {0x80, 0x80, 0x80, 0x80, 0x80, 0x00, 0x80, 0x00}}, /* ! */
    {3, {0xA0, 0xA0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}}, /* " */
    {5, {0x50, 0x50, 0xF8, 0x50, 0xF8, 0x50, 0x50, 0x00}}, /* # */
    {5, {0x20, 0x78, 0xA0, 0x70, 0x28, 0xF0, 0x20, 0x00}}, /* $ */
    {5, {0xC0, 0xC8, 0x10, 0x20, 0x40, 0x98, 0x18, 0x00}}, /* % */
    {5, {0x60, 0x90, 0xA0, 0x40, 0xA8, 0x90, 0x68, 0x00}}, /* & */
    {1, {0x80, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}}, /* ' */
    {2, {0x40, 0x80, 0x80, 0x80, 0x80, 0x80, 0x40, 0x00}}, /* ( */
    {2, {0x80, 0x40, 0x40, 0x40, 0x40, 0x40, 0x80, 0x00}}, /* ) */
    {5, {0x00, 0xA8, 0x70, 0xF8, 0x70, 0xA8, 0x00, 0x00}}, /* asterisk */
    {5, {0x00, 0x20, 0x20, 0xF8, 0x20, 0x20, 0x00, 0x00}}, /* + */
    {2, {0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x80, 0x00}}, /* , */
    {4, {0x00, 0x00, 0x00, 0xF0, 0x00, 0x00, 0x00, 0x00}}, /* - */
    {1, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00}}, /* . */
    {5, {0x08, 0x08, 0x10, 0x20, 0x40, 0x80, 0x80, 0x00}}, /* slash */
    {5, {0x70, 0x88, 0x98, 0xA8, 0xC8, 0x88, 0x70, 0x00}}, /* 0 */
    {3, {0x40, 0xC0, 0x40, 0x40, 0x40, 0x40, 0xE0, 0x00}}, /* 1 */
    {5, {0x70, 0x88, 0x08, 0x10, 0x20, 0x40, 0xF8, 0x00}}, /* 2 */
    {5, {0xF8, 0x10, 0x20, 0x10, 0x08, 0x88, 0x70, 0x00}}, /* 3 */
    {5, {0x10, 0x30, 0x50, 0x90, 0xF8, 0x10, 0x10, 0x00}}, /* 4 */
    {5, {0xF8, 0x80, 0xF0, 0x08, 0x08, 0x88, 0x70, 0x00}}, /* 5 */
    {5, {0x30, 0x40, 0x80, 0xF0, 0x88, 0x88, 0x70, 0x00}}, /* 6 */
    {5, {0xF8, 0x08, 0x10, 0x20, 0x40, 0x40, 0x40, 0x00}}, /* 7 */
    {5, {0x70, 0x88, 0x88, 0x70, 0x88, 0x88, 0x70, 0x00}}, /* 8 */
    {5, {0x70, 0x88, 0x88, 0x78, 0x08, 0x10, 0x60, 0x00}}, /* 9 */
    {1, {0x00, 0x00, 0x80, 0x00, 0x00, 0x80, 0x00, 0x00}}, /* : */
    {2, {0x00, 0x00, 0x40, 0x00, 0x00, 0x40, 0x80, 0x00}}, /* ; */
    {4, {0x10, 0x20, 0x40, 0x80, 0x40, 0x20, 0x10, 0x00}}, /* < */
    {5, {0x00, 0x00, 0xF8, 0x00, 0xF8, 0x00, 0x00, 0x00}}, /* = */
    {4, {0x80, 0x40, 0x20, 0x10, 0x20, 0x40, 0x80, 0x00}}, /* > */
    {5, {0x70, 0x88, 0x08, 0x10, 0x20, 0x00, 0x20, 0x00}}, /* ? */
    {5, {0x70, 0x88, 0xB8, 0xA8, 0xB8, 0x80, 0x70, 0x00}}, /* @ */
    {5, {0x70, 0x88, 0x88, 0xF8, 0x88, 0x88, 0x88, 0x00}}, /* A */
    {5, {0xF0, 0x88, 0x88, 0xF0, 0x88, 0x88, 0xF0, 0x00}}, /* B */
    {5, {0x70, 0x88, 0x80, 0x80, 0x80, 0x88, 0x70, 0x00}}, /* C */
    {5, {0xF0, 0x88, 0x88, 0x88, 0x88, 0x88, 0xF0, 0x00}}, /* D */
    {5, {0xF8, 0x80, 0x80, 0xF0, 0x80, 0x80, 0xF8, 0x00}}, /* E */
    {5, {0xF8, 0x80, 0x80, 0xF0, 0x80, 0x80, 0x80, 0x00}}, /* F */
    {5, {0x70, 0x88, 0x80, 0xB8, 0x88, 0x88, 0x78, 0x00}}, /* G */
    {5, {0x88, 0x88, 0x88, 0xF8, 0x88, 0x88, 0x88, 0x00}}, /* H */
    {3, {0xE0, 0x40, 0x40, 0x40, 0x40, 0x40, 0xE0, 0x00}}, /* I */
    {5, {0x38, 0x10, 0x10, 0x10, 0x10, 0x90, 0x60, 0x00}}, /* J */
    {5, {0x88, 0x90, 0xA0, 0xC0, 0xA0, 0x90, 0x88, 0x00}}, /* K */
    {5, {0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0xF8, 0x00}}, /* L */
    {5, {0x88, 0xD8, 0xA8, 0xA8, 0x88, 0x88, 0x88, 0x00}}, /* M */
    {5, {0x88, 0x88, 0xC8, 0xA8, 0x98, 0x88, 0x88, 0x00}}, /* N */
    {5, {0x70, 0x88, 0x88, 0x88, 0x88, 0x88, 0x70, 0x00}}, /* O */
    {5, {0xF0, 0x88, 0x88, 0xF0, 0x80, 0x80, 0x80, 0x00}}, /* P */
    {5, {0x70, 0x88, 0x88, 0x88, 0xA8, 0x90, 0x68, 0x00}}, /* Q */
    {5, {0xF0, 0x88, 0x88, 0xF0, 0xA0, 0x90, 0x88, 0x00}}, /* R */
    {5, {0x78, 0x80, 0x80, 0x70, 0x08, 0x08, 0xF0, 0x00}}, /* S */
    {5, {0xF8, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x00}}, /* T */
    {5, {0x88, 0x88, 0x88, 0x88, 0x88, 0x88, 0x70, 0x00}}, /* U */
    {5, {0x88, 0x88, 0x88, 0x88, 0x88, 0x50, 0x20, 0x00}}, /* V */
    {5, {0x88, 0x88, 0x88, 0xA8, 0xA8, 0xA8, 0x50, 0x00}}, /* W */
    {5, {0x88, 0x88, 0x50, 0x20, 0x50, 0x88, 0x88, 0x00}}, /* X */
    {5, {0x88, 0x88, 0x50, 0x20, 0x20, 0x20, 0x20, 0x00}}, /* Y */
    {5, {0xF8, 0x08, 0x10, 0x20, 0x40, 0x80, 0xF8, 0x00}}, /* Z */
    {0, {0}},                                    /* [ (missing) */
    {0, {0}},                                    /* backslash (missing) */
    {0, {0}},                                    /* ] (missing) */
    {0, {0}},                                    /* ^ (missing) */
    {5, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x00}}, /* _ */
    {0, {0}},                                    /* ` (missing) */
    {0, {0}},                                    /* a (missing) */
    {0, {0}},                                    /* b (missing) */
    {0, {0}},                                    /* c (missing) */
    {0, {0}},                                    /* d (missing) */
    {0, {0}},                                    /* e (missing) */
    {0, {0}},                                    /* f (missing) */
    {0, {0}},                                    /* g (missing) */
    {0, {0}},                                    /* h (missing) */
    {0, {0}},                                    /* i (missing) */
    {0, {0}},                                    /* j (missing) */
    {0, {0}},                                    /* k (missing) */
    {0, {0}},                                    /* l (missing) */
    {0, {0}},                                    /* m (missing) */
    {0, {0}},                                    /* n (missing) */
    {0, {0}},                                    /* o (missing) */
    {0, {0}},                                    /* p (missing) */
    {0, {0}},                                    /* q (missing) */
    {0, {0}},                                    /* r (missing) */
    {0, {0}},                                    /* s (missing) */
    {0, {0}},                                    /* t (missing) */
    {0, {0}},                                    /* u (missing) */
    {0, {0}},                                    /* v (missing) */
    {0, {0}},                                    /* w (missing) */
    {0, {0}},                                    /* x (missing) */
    {0, {0}},                                    /* y (missing) */
    {0, {0}},                                    /* z (missing) */
    {0, {0}},                                    /* { (missing) */
    {0, {0}},                                    /* | (missing) */
    {0, {0}},                                    /* } (missing) */
    {0, {0}},                                    /* ~ (missing) */
};
const candle_font_t candle_font_5x7 = { 7, 1, candle_font_5x7_glyphs };

/* Tiny 3 x 5: digits, minus, colon and space. */
static const candle_glyph_t candle_font_3x5_glyphs[95] = {
    {3, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}}, /*   */
    {0, {0}},                                    /* ! (missing) */
    {0, {0}},                                    /* " (missing) */
    {0, {0}},                                    /* # (missing) */
    {0, {0}},                                    /* $ (missing) */
    {0, {0}},                                    /* % (missing) */
    {0, {0}},                                    /* & (missing) */
    {0, {0}},                                    /* ' (missing) */
    {0, {0}},                                    /* ( (missing) */
    {0, {0}},                                    /* ) (missing) */
    {0, {0}},                                    /* asterisk (missing) */
    {0, {0}},                                    /* + (missing) */
    {0, {0}},                                    /* , (missing) */
    {3, {0x00, 0x00, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00}}, /* - */
    {0, {0}},                                    /* . (missing) */
    {0, {0}},                                    /* slash (missing) */
    {3, {0xE0, 0xA0, 0xA0, 0xA0, 0xE0, 0x00, 0x00, 0x00}}, /* 0 */
    {3, {0x40, 0xC0, 0x40, 0x40, 0xE0, 0x00, 0x00, 0x00}}, /* 1 */
    {3, {0xC0, 0x20, 0x40, 0x80, 0xE0, 0x00, 0x00, 0x00}}, /* 2 */
    {3, {0xC0, 0x20, 0x40, 0x20, 0xC0, 0x00, 0x00, 0x00}}, /* 3 */
    {3, {0xA0, 0xA0, 0xE0, 0x20, 0x20, 0x00, 0x00, 0x00}}, /* 4 */
    {3, {0xE0, 0x80, 0xC0, 0x20, 0xC0, 0x00, 0x00, 0x00}}, /* 5 */
    {3, {0x60, 0x80, 0xE0, 0xA0, 0xE0, 0x00, 0x00, 0x00}}, /* 6 */
    {3, {0xE0, 0x20, 0x40, 0x40, 0x40, 0x00, 0x00, 0x00}}, /* 7 */
    {3, {0xE0, 0xA0, 0xE0, 0xA0, 0xE0, 0x00, 0x00, 0x00}}, /* 8 */
    {3, {0xE0, 0xA0, 0xE0, 0x20, 0xC0, 0x00, 0x00, 0x00}}, /* 9 */
    {1, {0x00, 0x80, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00}}, /* : */
    {0, {0}},                                    /* ; (missing) */
    {0, {0}},                                    /* < (missing) */
    {0, {0}},                                    /* = (missing) */
    {0, {0}},                                    /* > (missing) */
    {0, {0}},                                    /* ? (missing) */
    {0, {0}},                                    /* @ (missing) */
    {0, {0}},                                    /* A (missing) */
    {0, {0}},                                    /* B (missing) */
    {0, {0}},                                    /* C (missing) */
    {0, {0}},                                    /* D (missing) */
    {0, {0}},                                    /* E (missing) */
    {0, {0}},                                    /* F (missing) */
    {0, {0}},                                    /* G (missing) */
    {0, {0}},                                    /* H (missing) */
    {0, {0}},                                    /* I (missing) */
    {0, {0}},                                    /* J (missing) */
    {0, {0}},                                    /* K (missing) */
    {0, {0}},                                    /* L (missing) */
    {0, {0}},                                    /* M (missing) */
    {0, {0}},                                    /* N (missing) */
    {0, {0}},                                    /* O (missing) */
    {0, {0}},                                    /* P (missing) */
    {0, {0}},                                    /* Q (missing) */
    {0, {0}},                                    /* R (missing) */
    {0, {0}},                                    /* S (missing) */
    {0, {0}},                                    /* T (missing) */
    {0, {0}},                                    /* U (missing) */
    {0, {0}},                                    /* V (missing) */
    {0, {0}},                                    /* W (missing) */
    {0, {0}},                                    /* X (missing) */
    {0, {0}},                                    /* Y (missing) */
    {0, {0}},                                    /* Z (missing) */
    {0, {0}},                                    /* [ (missing) */
    {0, {0}},                                    /* backslash (missing) */
    {0, {0}},                                    /* ] (missing) */
    {0, {0}},                                    /* ^ (missing) */
    {0, {0}},                                    /* _ (missing) */
    {0, {0}},                                    /* ` (missing) */
    {0, {0}},                                    /* a (missing) */
    {0, {0}},                                    /* b (missing) */
    {0, {0}},                                    /* c (missing) */
    {0, {0}},                                    /* d (missing) */
    {0, {0}},                                    /* e (missing) */
    {0, {0}},                                    /* f (missing) */
    {0, {0}},                                    /* g (missing) */
    {0, {0}},                                    /* h (missing) */
    {0, {0}},                                    /* i (missing) */
    {0, {0}},                                    /* j (missing) */
    {0, {0}},                                    /* k (missing) */
    {0, {0}},                                    /* l (missing) */
    {0, {0}},                                    /* m (missing) */
    {0, {0}},                                    /* n (missing) */
    {0, {0}},                                    /* o (missing) */
    {0, {0}},                                    /* p (missing) */
    {0, {0}},                                    /* q (missing) */
    {0, {0}},                                    /* r (missing) */
    {0, {0}},                                    /* s (missing) */
    {0, {0}},                                    /* t (missing) */
    {0, {0}},                                    /* u (missing) */
    {0, {0}},                                    /* v (missing) */
    {0, {0}},                                    /* w (missing) */
    {0, {0}},                                    /* x (missing) */
    {0, {0}},                                    /* y (missing) */
    {0, {0}},                                    /* z (missing) */
    {0, {0}},                                    /* { (missing) */
    {0, {0}},                                    /* | (missing) */
    {0, {0}},                                    /* } (missing) */
    {0, {0}},                                    /* ~ (missing) */
};
const candle_font_t candle_font_3x5 = { 5, 1, candle_font_3x5_glyphs };

/* Clock digits 4 x 7: two fit side by side on the 9-column matrix. */
static const candle_glyph_t candle_font_digits_4x7_glyphs[95] = {
    {4, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}}, /*   */
    {0, {0}},                                    /* ! (missing) */
    {0, {0}},                                    /* " (missing) */
    {0, {0}},                                    /* # (missing) */
    {0, {0}},                                    /* $ (missing) */
    {0, {0}},                                    /* % (missing) */
    {0, {0}},                                    /* & (missing) */
    {0, {0}},                                    /* ' (missing) */
    {0, {0}},                                    /* ( (missing) */
    {0, {0}},                                    /* ) (missing) */
    {0, {0}},                                    /* asterisk (missing) */
    {0, {0}},                                    /* + (missing) */
    {0, {0}},                                    /* , (missing) */
    {0, {0}},                                    /* - (missing) */
    {0, {0}},                                    /* . (missing) */
    {0, {0}},                                    /* slash (missing) */
    {4, {0x60, 0x90, 0x90, 0x90, 0x90, 0x90, 0x60, 0x00}}, /* 0 */
    {4, {0x20, 0x60, 0x20, 0x20, 0x20, 0x20, 0x70, 0x00}}, /* 1 */
    {4, {0x60, 0x90, 0x10, 0x20, 0x40, 0x80, 0xF0, 0x00}}, /* 2 */
    {4, {0x60, 0x90, 0x10, 0x60, 0x10, 0x90, 0x60, 0x00}}, /* 3 */
    {4, {0x10, 0x30, 0x50, 0x90, 0xF0, 0x10, 0x10, 0x00}}, /* 4 */
    {4, {0xF0, 0x80, 0xE0, 0x10, 0x10, 0x90, 0x60, 0x00}}, /* 5 */
    {4, {0x60, 0x80, 0x80, 0xE0, 0x90, 0x90, 0x60, 0x00}}, /* 6 */
    {4, {0xF0, 0x10, 0x10, 0x20, 0x40, 0x40, 0x40, 0x00}}, /* 7 */
    {4, {0x60, 0x90, 0x90, 0x60, 0x90, 0x90, 0x60, 0x00}}, /* 8 */
    {4, {0x60, 0x90, 0x90, 0x70, 0x10, 0x10, 0x60, 0x00}}, /* 9 */
    {0, {0}},                                    /* : (missing) */
    {0, {0}},                                    /* ; (missing) */
    {0, {0}},                                    /* < (missing) */
    {0, {0}},                                    /* = (missing) */
    {0, {0}},                                    /* > (missing) */
    {0, {0}},                                    /* ? (missing) */
    {0, {0}},                                    /* @ (missing) */
    {0, {0}},                                    /* A (missing) */
    {0, {0}},                                    /* B (missing) */
    {0, {0}},                                    /* C (missing) */
    {0, {0}},                                    /* D (missing) */
    {0, {0}},                                    /* E (missing) */
    {0, {0}},                                    /* F (missing) */
    {0, {0}},                                    /* G (missing) */
    {0, {0}},                                    /* H (missing) */
    {0, {0}},                                    /* I (missing) */
    {0, {0}},                                    /* J (missing) */
    {0, {0}},                                    /* K (missing) */
    {0, {0}},                                    /* L (missing) */
    {0, {0}},                                    /* M (missing) */
    {0, {0}},                                    /* N (missing) */
    {0, {0}},                                    /* O (missing) */
    {0, {0}},                                    /* P (missing) */
    {0, {0}},                                    /* Q (missing) */
    {0, {0}},                                    /* R (missing) */
    {0, {0}},                                    /* S (missing) */
    {0, {0}},                                    /* T (missing) */
    {0, {0}},                                    /* U (missing) */
    {0, {0}},                                    /* V (missing) */
    {0, {0}},                                    /* W (missing) */
    {0, {0}},                                    /* X (missing) */
    {0, {0}},                                    /* Y (missing) */
    {0, {0}},                                    /* Z (missing) */
    {0, {0}},                                    /* [ (missing) */
    {0, {0}},                                    /* backslash (missing) */
    {0, {0}},                                    /* ] (missing) */
    {0, {0}},                                    /* ^ (missing) */
    {0, {0}},                                    /* _ (missing) */
    {0, {0}},                                    /* ` (missing) */
    {0, {0}},                                    /* a (missing) */
    {0, {0}},                                    /* b (missing) */
    {0, {0}},                                    /* c (missing) */
    {0, {0}},                                    /* d (missing) */
    {0, {0}},                                    /* e (missing) */
    {0, {0}},                                    /* f (missing) */
    {0, {0}},                                    /* g (missing) */
    {0, {0}},                                    /* h (missing) */
    {0, {0}},                                    /* i (missing) */
    {0, {0}},                                    /* j (missing) */
    {0, {0}},                                    /* k (missing) */
    {0, {0}},                                    /* l (missing) */
    {0, {0}},                                    /* m (missing) */
    {0, {0}},                                    /* n (missing) */
    {0, {0}},                                    /* o (missing) */
    {0, {0}},                                    /* p (missing) */
    {0, {0}},                                    /* q (missing) */
    {0, {0}},                                    /* r (missing) */
    {0, {0}},                                    /* s (missing) */
    {0, {0}},                                    /* t (missing) */
    {0, {0}},                                    /* u (missing) */
    {0, {0}},                                    /* v (missing) */
    {0, {0}},                                    /* w (missing) */
    {0, {0}},                                    /* x (missing) */
    {0, {0}},                                    /* y (missing) */
    {0, {0}},                                    /* z (missing) */
    {0, {0}},                                    /* { (missing) */
    {0, {0}},                                    /* | (missing) */
    {0, {0}},                                    /* } (missing) */
    {0, {0}},                                    /* ~ (missing) */
};
const candle_font_t candle_font_digits_4x7 = { 7, 1, candle_font_digits_4x7_glyphs };

static const candle_glyph_t *lookup(const candle_font_t *font, char ch)
{
    if (ch < 32 || ch > 126) {
        return NULL;
    }
    const candle_glyph_t *g = &font->glyphs[ch - 32];
    return g->width ? g : NULL;
}

const candle_glyph_t *candle_font_glyph(const candle_font_t *font, char ch)
{
    const candle_glyph_t *g = lookup(font, ch);
    if (!g && ch >= 'a' && ch <= 'z') {
        g = lookup(font, (char)(ch - 'a' + 'A'));
    }
    if (!g) {
        g = lookup(font, '?');
    }
    if (!g) {
        g = &font->glyphs[0]; /* space */
    }
    return g;
}

int candle_text_width(const candle_font_t *font, const char *text)
{
    int w = 0;
    bool first = true;
    for (const char *p = text; *p; p++) {
        if (!first) {
            w += font->spacing;
        }
        first = false;
        w += candle_font_glyph(font, *p)->width;
    }
    return w;
}
