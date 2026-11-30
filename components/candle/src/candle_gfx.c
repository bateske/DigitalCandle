#include "candle_gfx.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

static inline bool inside(int x, int y)
{
    return x >= 0 && x < CANDLE_W && y >= 0 && y < CANDLE_H;
}

static inline void put(candle_canvas_t *c, int x, int y, uint8_t v, candle_op_t op)
{
    if (!inside(x, y)) {
        return;
    }
    uint8_t *p = &c->px[y][x];
    switch (op) {
    case CANDLE_OP_MAX:
        if (v > *p) {
            *p = v;
        }
        break;
    case CANDLE_OP_ADD: {
        int s = *p + v;
        *p = (uint8_t)(s > 255 ? 255 : s);
        break;
    }
    case CANDLE_OP_SET:
    default:
        *p = v;
        break;
    }
}

void candle_clear(candle_canvas_t *c, uint8_t level)
{
    memset(c->px, level, sizeof(c->px));
}

void candle_fade(candle_canvas_t *c, uint8_t keep)
{
    uint8_t *p = &c->px[0][0];
    for (int i = 0; i < CANDLE_PIXELS; i++) {
        p[i] = (uint8_t)((p[i] * keep) >> 8);
    }
}

void candle_set(candle_canvas_t *c, int x, int y, uint8_t level)
{
    put(c, x, y, level, CANDLE_OP_SET);
}

uint8_t candle_get(const candle_canvas_t *c, int x, int y)
{
    return inside(x, y) ? c->px[y][x] : 0;
}

void candle_plot(candle_canvas_t *c, int x, int y, uint8_t level, candle_op_t op)
{
    put(c, x, y, level, op);
}

void candle_hline(candle_canvas_t *c, int x0, int x1, int y, uint8_t level)
{
    if (x0 > x1) {
        int t = x0;
        x0 = x1;
        x1 = t;
    }
    for (int x = x0; x <= x1; x++) {
        put(c, x, y, level, CANDLE_OP_SET);
    }
}

void candle_vline(candle_canvas_t *c, int x, int y0, int y1, uint8_t level)
{
    if (y0 > y1) {
        int t = y0;
        y0 = y1;
        y1 = t;
    }
    for (int y = y0; y <= y1; y++) {
        put(c, x, y, level, CANDLE_OP_SET);
    }
}

void candle_line(candle_canvas_t *c, int x0, int y0, int x1, int y1, uint8_t level)
{
    /* Bresenham. */
    int dx = abs(x1 - x0);
    int sx = x0 < x1 ? 1 : -1;
    int dy = -abs(y1 - y0);
    int sy = y0 < y1 ? 1 : -1;
    int err = dx + dy;
    while (true) {
        put(c, x0, y0, level, CANDLE_OP_SET);
        if (x0 == x1 && y0 == y1) {
            break;
        }
        int e2 = 2 * err;
        if (e2 >= dy) {
            err += dy;
            x0 += sx;
        }
        if (e2 <= dx) {
            err += dx;
            y0 += sy;
        }
    }
}

void candle_rect(candle_canvas_t *c, int x, int y, int w, int h, uint8_t level)
{
    if (w <= 0 || h <= 0) {
        return;
    }
    candle_hline(c, x, x + w - 1, y, level);
    candle_hline(c, x, x + w - 1, y + h - 1, level);
    candle_vline(c, x, y, y + h - 1, level);
    candle_vline(c, x + w - 1, y, y + h - 1, level);
}

void candle_fill_rect(candle_canvas_t *c, int x, int y, int w, int h, uint8_t level)
{
    for (int yy = y; yy < y + h; yy++) {
        for (int xx = x; xx < x + w; xx++) {
            put(c, xx, yy, level, CANDLE_OP_SET);
        }
    }
}

void candle_dot(candle_canvas_t *c, float x, float y, uint8_t level)
{
    float fx = x - 0.5f;
    float fy = y - 0.5f;
    int x0 = (int)floorf(fx);
    int y0 = (int)floorf(fy);
    float ax = fx - x0;
    float ay = fy - y0;
    put(c, x0, y0, (uint8_t)lrintf(level * (1 - ax) * (1 - ay)), CANDLE_OP_MAX);
    put(c, x0 + 1, y0, (uint8_t)lrintf(level * ax * (1 - ay)), CANDLE_OP_MAX);
    put(c, x0, y0 + 1, (uint8_t)lrintf(level * (1 - ax) * ay), CANDLE_OP_MAX);
    put(c, x0 + 1, y0 + 1, (uint8_t)lrintf(level * ax * ay), CANDLE_OP_MAX);
}

void candle_bitmap(candle_canvas_t *c, int x, int y, const uint8_t *rows, int w, int h, uint8_t level)
{
    if (w > 8) {
        w = 8;
    }
    for (int r = 0; r < h; r++) {
        uint8_t bits = rows[r];
        for (int col = 0; col < w; col++) {
            if (bits & (0x80 >> col)) {
                put(c, x + col, y + r, level, CANDLE_OP_MAX);
            }
        }
    }
}

int candle_text(candle_canvas_t *c, const candle_font_t *font, int x, int y, const char *text, uint8_t level)
{
    bool first = true;
    for (const char *p = text; *p; p++) {
        const candle_glyph_t *g = candle_font_glyph(font, *p);
        if (!first) {
            x += font->spacing;
        }
        first = false;
        if (x < CANDLE_W && x + g->width > 0) {
            candle_bitmap(c, x, y, g->rows, g->width, font->height, level);
        }
        x += g->width;
    }
    return x;
}

void candle_blit(candle_canvas_t *dst, const candle_canvas_t *src, int dx, int dy, candle_op_t op)
{
    for (int y = 0; y < CANDLE_H; y++) {
        for (int x = 0; x < CANDLE_W; x++) {
            put(dst, x + dx, y + dy, src->px[y][x], op);
        }
    }
}
