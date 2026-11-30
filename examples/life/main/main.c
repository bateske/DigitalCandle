/*
 * life: Conway's Game of Life on the 9 x 16 matrix.
 *
 * The board wraps at the edges. Cells fade in and out instead of switching,
 * and the board reseeds itself when it dies out or settles into a loop.
 * Click the button to reseed by hand.
 */
#include <string.h>

#include "candle.h"

#define FPS 30
#define GEN_SECONDS 0.25f
#define STALE_GENERATIONS 40

static uint8_t cells[CANDLE_H][CANDLE_W];
static uint8_t next_cells[CANDLE_H][CANDLE_W];
static float level[CANDLE_H][CANDLE_W];

static void seed(void)
{
    int density = candle_random_range(28, 42); /* percent */
    for (int y = 0; y < CANDLE_H; y++) {
        for (int x = 0; x < CANDLE_W; x++) {
            cells[y][x] = candle_random_range(0, 100) < density;
        }
    }
}

static int neighbours(int x, int y)
{
    int n = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx || dy) {
                n += cells[(y + dy + CANDLE_H) % CANDLE_H][(x + dx + CANDLE_W) % CANDLE_W];
            }
        }
    }
    return n;
}

/* Advance one generation. Returns a cheap hash of the new board. */
static uint32_t step(void)
{
    uint32_t hash = 2166136261u;
    for (int y = 0; y < CANDLE_H; y++) {
        for (int x = 0; x < CANDLE_W; x++) {
            int n = neighbours(x, y);
            uint8_t alive = cells[y][x] ? (n == 2 || n == 3) : (n == 3);
            next_cells[y][x] = alive;
            hash = (hash ^ alive) * 16777619u;
        }
    }
    memcpy(cells, next_cells, sizeof(cells));
    return hash;
}

void app_main(void)
{
    ESP_ERROR_CHECK(candle_init());
    seed();

    candle_canvas_t canvas;
    float clock = 0;
    uint32_t history[4] = {0};
    int stale = 0;
    int generation = 0;

    while (true) {
        float dt = candle_frame_sync(FPS);

        if (candle_button_poll() == CANDLE_BUTTON_CLICK) {
            seed();
            stale = 0;
        }

        clock += dt;
        if (clock >= GEN_SECONDS) {
            clock -= GEN_SECONDS;
            uint32_t h = step();
            generation++;

            /* Still lifes and short oscillators repeat a recent hash. */
            bool repeat = false;
            for (int i = 0; i < 4; i++) {
                repeat |= (history[i] == h);
            }
            history[generation % 4] = h;
            stale = repeat ? stale + 1 : 0;
            if (stale > STALE_GENERATIONS) {
                seed();
                stale = 0;
            }
        }

        /* Ease each LED toward its cell state. */
        float k = dt * 8.0f;
        if (k > 1) {
            k = 1;
        }
        for (int y = 0; y < CANDLE_H; y++) {
            for (int x = 0; x < CANDLE_W; x++) {
                float target = cells[y][x] ? 1.0f : 0.0f;
                level[y][x] += (target - level[y][x]) * k;
                canvas.px[y][x] = (uint8_t)(level[y][x] * 255.0f);
            }
        }

        candle_show(&canvas);
    }
}
