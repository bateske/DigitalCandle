/*
 * hello_candle: a tour of the drawing functions.
 *
 * Cycles through four short scenes, a few seconds each:
 *   1. Every LED lights in turn, top-left to bottom-right (checks the wiring
 *      and orientation: the first LED is the top-left one, facing the candle).
 *   2. A brightness ramp, one level per row, to show the lightness curve.
 *   3. A dot bouncing at sub-pixel positions with a fading trail.
 *   4. Lines and rectangles.
 */
#include <math.h>

#include "candle.h"
#include "esp_log.h"

static const char *TAG = "hello_candle";

#define FPS 30

static void scene_walk(candle_canvas_t *c, float t)
{
    int i = (int)(t * 40.0f) % CANDLE_PIXELS;
    candle_fade(c, 200);
    candle_set(c, i % CANDLE_W, i / CANDLE_W, 255);
}

static void scene_ramp(candle_canvas_t *c, float t)
{
    (void)t;
    for (int y = 0; y < CANDLE_H; y++) {
        /* Row 0 is brightest, row 15 is off. */
        candle_hline(c, 0, CANDLE_W - 1, y, (uint8_t)(255 - y * 17));
    }
}

static void scene_bounce(candle_canvas_t *c, float dt)
{
    static float x = 1.5f, y = 2.5f, vx = 3.1f, vy = 7.3f;
    x += vx * dt;
    y += vy * dt;
    if (x < 0.5f || x > CANDLE_W - 0.5f) {
        vx = -vx;
        x += vx * dt;
    }
    if (y < 0.5f || y > CANDLE_H - 0.5f) {
        vy = -vy;
        y += vy * dt;
    }
    candle_fade(c, 210);
    candle_dot(c, x, y, 255);
}

static void scene_shapes(candle_canvas_t *c, float t)
{
    candle_clear(c, 0);
    candle_rect(c, 0, 0, CANDLE_W, CANDLE_H, 60);
    int k = (int)(t * 6.0f) % 8;
    candle_rect(c, 2, 2 + k, 5, 5, 255);
    candle_line(c, 0, CANDLE_H - 1, CANDLE_W - 1, (int)(t * 8.0f) % CANDLE_H, 140);
}

void app_main(void)
{
    ESP_ERROR_CHECK(candle_init());
    ESP_LOGI(TAG, "hello from the candle");

    candle_canvas_t canvas;
    candle_clear(&canvas, 0);

    const float scene_len = 5.0f;
    int last_scene = -1;

    while (true) {
        float t = candle_seconds();
        float dt = candle_frame_sync(FPS);
        int scene = (int)(t / scene_len) % 4;
        float local = fmodf(t, scene_len);

        if (scene != last_scene) {
            candle_clear(&canvas, 0);
            last_scene = scene;
            ESP_LOGI(TAG, "scene %d", scene + 1);
        }

        switch (scene) {
        case 0:
            scene_walk(&canvas, local);
            break;
        case 1:
            scene_ramp(&canvas, local);
            break;
        case 2:
            scene_bounce(&canvas, dt);
            break;
        default:
            scene_shapes(&canvas, local);
            break;
        }

        candle_show(&canvas);
    }
}
