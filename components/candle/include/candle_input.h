/*
 * The BOOT button (SW1) and the status LED (LED1).
 *
 * The button is polled: call candle_button_poll() once per frame (or more)
 * and act on the event it returns. Debouncing is handled for you.
 */
#pragma once

#include <stdbool.h>

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    CANDLE_BUTTON_NONE = 0,
    CANDLE_BUTTON_DOWN,       /* just pressed */
    CANDLE_BUTTON_UP,         /* just released (after any kind of press) */
    CANDLE_BUTTON_CLICK,      /* released before the long-press time */
    CANDLE_BUTTON_LONG_PRESS, /* held for the long-press time; fires once per hold */
} candle_button_event_t;

/* Long-press threshold in milliseconds. */
#define CANDLE_BUTTON_LONG_MS 600

esp_err_t candle_button_init(void);

/* Next pending event, or CANDLE_BUTTON_NONE. A single press produces
 * DOWN, then either CLICK + UP or LONG_PRESS ... UP. */
candle_button_event_t candle_button_poll(void);

/* Debounced level: true while the button is held. */
bool candle_button_is_down(void);

esp_err_t candle_status_led_init(void);
void candle_status_led(bool on);

#ifdef __cplusplus
}
#endif
