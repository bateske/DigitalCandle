# candle

ESP-IDF component for the Digital Candle: board pins, the IS31FL3731 LED
matrix driver, drawing, pixel fonts, the BOOT button and the status LED.

```c
#include "candle.h"

void app_main(void)
{
    ESP_ERROR_CHECK(candle_init());
    candle_canvas_t c;
    while (true) {
        candle_clear(&c, 0);
        candle_text(&c, &candle_font_5x7, 2, 4, "A", 255);
        candle_show(&c);
        candle_frame_sync(30);
    }
}
```

Use it from your own project with the component manager
(`main/idf_component.yml`):

```yaml
dependencies:
  candle:
    git: https://github.com/bateske/DigitalCandle.git
    path: components/candle
```

Requires ESP-IDF 5.3 or newer, target `esp32s3`.

Documentation: [SDK reference](../../docs/api.md),
[display](../../docs/display.md), [hardware](../../docs/hardware.md).
