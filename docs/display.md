# The display

144 amber LEDs, 9 columns by 16 rows, each with its own 8-bit brightness.
This page explains what happens between your canvas and the light.

## Coordinates

```
        x = 0 1 2 3 4 5 6 7 8
y =  0      . . . . . . . . .    top of the candle
y =  1      . . . . . . . . .
   ...
y = 15      . . . . . . . . .    bottom
```

Looking at the front of the candle, `x` runs left to right and `y` runs top
to bottom. A `candle_canvas_t` stores the pixels as `px[y][x]`. Drawing
functions clip, so you can draw shapes that hang off the edges.

## Brightness values

Canvas values are **perceptual**: 0 is off, 255 is full, and 128 looks about
half as bright as 255. That is what you want when you fade, blend and pick
levels by eye.

The LEDs themselves respond linearly: PWM duty 128 gives half the light of
255, which the eye reads as much brighter than half. So
`candle_display_show()` passes every value through the CIE 1931 lightness
curve before sending it. The curve is flat at the bottom, so the lowest dozen
or so levels all map to the dimmest PWM step. At full global brightness every
non-zero level stays visible.

If you have your own pipeline and want to send PWM duty directly, use
`candle_display_show_raw()`. It skips the curve and the global brightness.

## Global brightness

`candle_display_set_brightness(level)` scales every frame's light output
(after the lightness curve) by `level / 255`. It is the right control for a
user-facing brightness setting: animations keep their full range of levels
and only the overall output changes. It also lowers power draw.

`candle_display_enable(false)` puts the LED driver in software shutdown: the
matrix goes dark and draws almost no current, and the current frame is
restored when you enable it again.

## Frames and timing

The IS31FL3731 holds eight frames of picture memory. The SDK uses two of them
as a double buffer: `candle_display_show()` writes the frame that is not on
screen, then switches to it in one register write. You never see a frame
half drawn.

Sending a frame is 145 bytes over I2C:

| I2C clock | Time per frame | Practical frame rate |
| --- | --- | --- |
| 100 kHz (default) | about 15 ms | up to about 60 fps |
| 400 kHz | about 4 ms | 100 fps and more |

The default matches the stock firmware. To change it, run `idf.py menuconfig`
and open **Digital Candle**.

`candle_frame_sync(fps)` paces your loop. It sleeps until the next frame
boundary and returns the real time since the previous frame, which you
should use to move things (`position += speed * dt`). 30 fps is plenty for
most animation on this matrix; the flame runs at 30.

The driver scans the charlieplexed matrix by itself, so the ESP32 does no
work between frames. A static picture stays on with the CPU idle.

## Sub-pixel motion

With only nine columns, moving one whole LED per step looks jumpy.
`candle_dot()` places a point between LEDs by splitting its brightness over
the four nearest ones. Moving it a fraction of a pixel per frame reads as
smooth motion, which is how the bouncing dot in `examples/hello_candle`
works. Combine it with `candle_fade()` for trails.

## Text

The 5 x 7 font fits a single character across the matrix with room to spare,
so text scrolls. `examples/scroll_text` shows the pattern: measure with
`candle_text_width()`, then draw at a decreasing `x` each frame.

`candle_font_3x5` fits two digits side by side and `candle_font_digits_4x7`
fits two taller clock digits, so `"12"` over `"34"` makes a clock face.

## Under the hood

The matrix is the IS31FL3731's standard 16 x 9 charlieplex grid turned on
its side. The LED at canvas position `(x, y)` is driver LED index
`16 * x + (15 - y)`, which is PWM register `0x24` plus that index. The
schematic page has the full mapping to part references:
[schematic.md](schematic.md#led-matrix).

The SDK keeps every LED enabled, blink off, and uses picture mode. The
driver's auto-play, breath and audio modes are not used (the audio input is
grounded on this board).
