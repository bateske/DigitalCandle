/*
 * Digital Candle board definition.
 *
 * Every pin and address the candle uses, in one place. Values match the
 * schematic (docs/schematic.md). GPIOs not listed here are not connected on
 * the candle board.
 */
#pragma once

#include "driver/gpio.h"

/* LED matrix: 9 columns x 16 rows, portrait, viewed from the front. */
#define CANDLE_W 9
#define CANDLE_H 16
#define CANDLE_PIXELS (CANDLE_W * CANDLE_H)

/* I2C bus to the IS31FL3731 LED driver (U1). 4.7 k pull-ups on the board. */
#define CANDLE_PIN_I2C_SDA GPIO_NUM_15 /* module pin 8 */
#define CANDLE_PIN_I2C_SCL GPIO_NUM_16 /* module pin 9 */

/* IS31FL3731 7-bit I2C address. The ADDR pin is tied to GND through R6. */
#define CANDLE_IS31_ADDR 0x74

/*
 * SW1, the BOOT button. Active low, no external pull-up (enable the internal
 * one). IO0 is also a strapping pin: holding it while the board resets starts
 * the ROM bootloader instead of your app.
 */
#define CANDLE_PIN_BUTTON GPIO_NUM_0

/* LED1, the small status LED. Active high, through a 4.7 k resistor (R10). */
#define CANDLE_PIN_STATUS_LED GPIO_NUM_13

/* Native USB (USB Serial/JTAG) on the USB-C connector. Leave these alone. */
#define CANDLE_PIN_USB_DM GPIO_NUM_19
#define CANDLE_PIN_USB_DP GPIO_NUM_20

/* SW2 is the RESET button, wired to the module's EN pin. It is not a GPIO. */
