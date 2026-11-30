# SDK reference

The SDK is one ESP-IDF component, [`components/candle`](../components/candle).
Include `candle.h` and everything below is available. It is plain C and
works from C++ as well.

- [Setup and timing](#setup-and-timing) (`candle.h`)
- [Drawing](#drawing) (`candle_gfx.h`)
- [Text](#text) (`candle_font.h`)
- [Display](#display) (`candle_display.h`)
- [Button and status LED](#button-and-status-led) (`candle_input.h`)
- [Board constants](#board-constants) (`candle_board.h`)

Functions that touch hardware return `esp_err_t` (`ESP_OK` on success).
Wrap them in `ESP_ERROR_CHECK()` while you are developing so failures stop
with a clear message.

## Setup and timing

### `esp_err_t candle_init(void)`

Starts the display, button and status LED. Call it once at the top of
`app_main()`. Fails if the LED driver does not answer on I2C.

### `esp_err_t candle_show(const candle_canvas_t *canvas)`

Sends a canvas to the matrix. Same as `candle_display_show()`.

### `float candle_frame_sync(uint32_t fps)`

Waits until the next frame boundary for the given rate and returns the
seconds since the previous call. Use the return value as `dt` for movement.
If a frame runs long, the next one starts immediately; if the loop stalls
for a long time (a debugger pause), the rhythm restarts instead of rushing
to catch up.

### `float candle_seconds(void)`

Seconds since boot, with microsecond resolution.

### Random numbers

```c
uint32_t candle_random(void);                    /* 32 random bits */
float    candle_random_float(void);              /* [0, 1) */
int      candle_random_range(int lo, int hi);    /* lo <= n < hi */
```

These use the ESP32-S3's hardware random number generator.

## Drawing

```c
typedef struct {
    uint8_t px[CANDLE_H][CANDLE_W];   /* px[y][x], 0..255 perceptual brightness */
} candle_canvas_t;
```

A canvas is 144 bytes. You can keep several (layers, a background, the
previous frame) and combine them with `candle_blit()`. You can also read and
write `px` directly.

All drawing clips to the matrix.

| Function | What it does |
| --- | --- |
| `candle_clear(c, level)` | Fill everything with `level`. |
| `candle_fade(c, keep)` | Multiply every pixel by `keep / 256`. Call each frame for trails. |
| `candle_set(c, x, y, level)` | Set one pixel. |
| `candle_get(c, x, y)` | Read one pixel (0 outside the matrix). |
| `candle_plot(c, x, y, level, op)` | Set one pixel with a blend mode. |
| `candle_hline(c, x0, x1, y, level)` | Horizontal line, both ends included. |
| `candle_vline(c, x, y0, y1, level)` | Vertical line, both ends included. |
| `candle_line(c, x0, y0, x1, y1, level)` | Any line (Bresenham). |
| `candle_rect(c, x, y, w, h, level)` | Rectangle outline. |
| `candle_fill_rect(c, x, y, w, h, level)` | Filled rectangle. |
| `candle_dot(c, x, y, level)` | Point at a fractional position, shared over the four nearest LEDs. Pixel centres are at `n + 0.5`. |
| `candle_bitmap(c, x, y, rows, w, h, level)` | 1-bit image, one byte per row, bit 7 on the left, up to 8 wide. |
| `candle_blit(dst, src, dx, dy, op)` | Copy a canvas onto another with an offset. |

Blend modes (`candle_op_t`):

| Mode | Result |
| --- | --- |
| `CANDLE_OP_SET` | Replace the pixel. |
| `CANDLE_OP_MAX` | Keep the brighter of the two. Good for drawing over a background. |
| `CANDLE_OP_ADD` | Add, stopping at 255. Good for glows and particles. |

A bitmap example, a 5 x 5 heart:

```c
static const uint8_t heart[] = {
    0b01010000,
    0b11111000,
    0b11111000,
    0b01110000,
    0b00100000,
};
candle_bitmap(&canvas, 2, 5, heart, 5, 5, 255);
```

## Text

```c
int candle_text(candle_canvas_t *c, const candle_font_t *font,
                int x, int y, const char *text, uint8_t level);
int candle_text_width(const candle_font_t *font, const char *text);
```

`candle_text` draws with the top-left of the first glyph at `(x, y)` and
returns the `x` just past the last glyph. `candle_text_width` measures
without drawing. Characters partly off the matrix are clipped, which is what
makes scrolling work.

| Font | Size | Contents |
| --- | --- | --- |
| `candle_font_5x7` | 7 rows, up to 5 columns, proportional | A-Z, 0-9, `! " # $ % & ' ( ) * + , - . / : ; < = > ? @ _` and space. Lower case draws as upper case. |
| `candle_font_3x5` | 5 rows, 3 columns | 0-9, `-`, `:` and space |
| `candle_font_digits_4x7` | 7 rows, 4 columns | 0-9 and space |

A character a font lacks falls back to its upper case form, then `?`, then a
blank.

## Display

| Function | What it does |
| --- | --- |
| `candle_display_init()` | Start the I2C bus and LED driver. Called by `candle_init()`. |
| `candle_display_show(canvas)` | Lightness curve, global brightness, send, flip. |
| `candle_display_show_raw(pwm)` | Send `uint8_t pwm[16][9]` as PWM duty, no processing. |
| `candle_display_set_brightness(level)` | Global brightness 0..255 (default 255). |
| `candle_display_get_brightness()` | Current global brightness. |
| `candle_display_enable(on)` | Software shutdown (`false`) or wake (`true`). |
| `candle_i2c_bus()` | The I2C bus handle, to add your own devices. |
| `candle_display_led_index(x, y)` | Driver LED index (0..143) for a pixel, or -1. |

Call display functions from a single task. If you split drawing and display
across tasks, guard them with a mutex.

There are no spare pins broken out on the candle, but `candle_i2c_bus()` is
there for anyone adding hardware to the bus by hand: add a device with
`i2c_master_bus_add_device()` as usual.

## Button and status LED

```c
typedef enum {
    CANDLE_BUTTON_NONE,
    CANDLE_BUTTON_DOWN,        /* just pressed */
    CANDLE_BUTTON_UP,          /* just released */
    CANDLE_BUTTON_CLICK,       /* released before CANDLE_BUTTON_LONG_MS */
    CANDLE_BUTTON_LONG_PRESS,  /* held CANDLE_BUTTON_LONG_MS (600 ms), once per hold */
} candle_button_event_t;

candle_button_event_t candle_button_poll(void);
bool candle_button_is_down(void);
void candle_status_led(bool on);
```

Call `candle_button_poll()` at least once per frame. Events queue up (up to
eight), so to handle everything that happened since the last frame, loop
until it returns `CANDLE_BUTTON_NONE`:

```c
candle_button_event_t e;
while ((e = candle_button_poll()) != CANDLE_BUTTON_NONE) {
    if (e == CANDLE_BUTTON_CLICK)      next_mode();
    if (e == CANDLE_BUTTON_LONG_PRESS) toggle_power();
}
```

A short press gives `DOWN`, `CLICK`, `UP`. A long press gives `DOWN`,
`LONG_PRESS`, then `UP` when let go, with no `CLICK`.

## Board constants

From `candle_board.h`:

| Constant | Value |
| --- | --- |
| `CANDLE_W`, `CANDLE_H`, `CANDLE_PIXELS` | 9, 16, 144 |
| `CANDLE_PIN_I2C_SDA`, `CANDLE_PIN_I2C_SCL` | GPIO 15, GPIO 16 |
| `CANDLE_IS31_ADDR` | `0x74` |
| `CANDLE_PIN_BUTTON` | GPIO 0 |
| `CANDLE_PIN_STATUS_LED` | GPIO 13 |
| `CANDLE_PIN_USB_DM`, `CANDLE_PIN_USB_DP` | GPIO 19, GPIO 20 |

## Configuration

`idf.py menuconfig`, then **Digital Candle**:

| Option | Default | Meaning |
| --- | --- | --- |
| `CANDLE_I2C_FREQ_HZ` | 100000 | I2C clock to the LED driver. 400000 sends frames about four times faster. |

## Versioning

The SDK follows semantic versioning from 1.0. Until then (0.x), function
names may still change between minor versions; [CHANGELOG.md](../CHANGELOG.md)
lists every change.
