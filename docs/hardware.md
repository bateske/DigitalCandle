# Hardware

The Digital Candle is a single board: an ESP32-S3 module, an IS31FL3731 LED
driver and 144 amber LEDs arranged 9 wide by 16 tall, powered from USB-C.
Everything an app needs to know about it is on this page. The full
connection list is in [schematic.md](schematic.md).

## At a glance

| | |
| --- | --- |
| Microcontroller | ESP32-S3-WROOM-1-N4R2 (dual-core Xtensa LX7 up to 240 MHz, 512 KB SRAM) |
| Memory | 4 MB flash, 2 MB quad PSRAM (in the module) |
| Display | 144 amber LEDs, 9 columns x 16 rows, 8-bit PWM per LED |
| LED driver | ISSI IS31FL3731 at I2C address `0x74` |
| Controls | BOOT button (SW1, usable in apps), RESET button (SW2) |
| Indicator | Status LED (LED1) on IO13 |
| Connector | USB-C: power, programming and serial console |
| Power | 5 V from USB, MCP1711 3.3 V regulator (150 mA rated) |
| Radio | Wi-Fi and Bluetooth LE in the module; see [Power](#power) before using them |

## Block diagram

```mermaid
flowchart LR
    USB["USB-C (J1)"] -- "VBUS 5 V" --> LDO["MCP1711 3.3 V LDO (IC2)"]
    USB -- "D+ / D- (IO20 / IO19)" --> MCU
    LDO -- "3.3 V" --> MCU["ESP32-S3-WROOM-1 (U2)"]
    LDO -- "3.3 V" --> DRV["IS31FL3731 (U1)"]
    MCU -- "I2C: SDA IO15, SCL IO16" --> DRV
    DRV -- "CA1-CA9, CB1-CB9" --> LEDS["9 x 16 LED matrix"]
    BOOT["BOOT button (SW1)"] --> IO0["IO0"] --> MCU
    RST["RESET button (SW2)"] --> EN["EN"] --> MCU
    MCU -- "IO13" --> STAT["Status LED (LED1)"]
```

## Pin map

These are the only ESP32-S3 pins connected to anything. Every other GPIO on
the module is unconnected on the candle board.

| GPIO | Module pin | Net | Use | Notes |
| --- | --- | --- | --- | --- |
| IO15 | 8 | SDA | I2C data to the LED driver | 4.7 k pull-up (R3) |
| IO16 | 9 | SCL | I2C clock to the LED driver | 4.7 k pull-up (R4) |
| IO0 | 27 | BOOT0 | BOOT button (SW1) | Active low, no external pull-up, strapping pin |
| IO13 | 21 | D13 | Status LED (LED1) | Active high, 4.7 k series resistor (R10) |
| IO19 | 13 | D- | USB | Native USB Serial/JTAG |
| IO20 | 14 | D+ | USB | Native USB Serial/JTAG |
| EN | 3 | RESET | RESET button (SW2) | 4.7 k pull-up (R7), 1 uF to ground (C3) |

The same values live in code in
[`candle_board.h`](../components/candle/include/candle_board.h).

## The LED matrix

The matrix is the IS31FL3731's standard 16 x 9 charlieplexed grid, stood on
its end to make a portrait 9 x 16 display. The SDK hides that: you draw at
`(x, y)` with `x` from 0 to 8 left to right and `y` from 0 to 15 top to
bottom, looking at the front of the candle. [display.md](display.md) covers
brightness, timing and the exact LED mapping.

The IS31FL3731's `SDB` (shutdown) pin is pulled high through R2 and its `INTB`
pin is pulled up through R5; neither reaches the ESP32. Use the chip's
software shutdown register instead (`candle_display_enable(false)`). The
audio input is tied to ground, so the driver's audio modes do nothing.

## Buttons

**BOOT (SW1)** connects IO0 to ground. It is free for apps to use: the SDK
reads it as `candle_button_poll()` with click and long-press events. Enable
the internal pull-up (the SDK does), as there is no external one.

IO0 is also a strapping pin. If it is held low while the chip comes out of
reset, the ESP32-S3 starts its ROM bootloader instead of your app. That is
the recovery path when an app stops USB from working; see
[getting-started.md](getting-started.md#if-the-candle-stops-showing-up).

**RESET (SW2)** pulls the module's `EN` pin low and restarts the chip. It is
not readable from software.

## USB

The USB-C connector goes straight to the ESP32-S3's native USB pins. There is
no separate USB-to-serial chip. The ESP32-S3 shows up as a "USB JTAG/serial
debug unit" and gives you:

- a serial port for flashing and for `printf` / `ESP_LOG` output,
- a JTAG port for debugging with OpenOCD and GDB.

Both work with the stock ESP-IDF tools. 5.1 k resistors on CC1 and CC2 (R8,
R9) let USB-C chargers and cables supply 5 V.

If your app reconfigures IO19 or IO20, or crashes before USB comes up, the
port disappears. Hold BOOT and tap RESET to get it back.

## Power

USB `VBUS` feeds an MCP1711 3.3 V low-dropout regulator (IC2), with 4.7 uF on
its input (C6) and 1 uF on its output (C11). The 3.3 V rail powers the
ESP32-S3 module and the IS31FL3731, which in turn supplies the LED current.

The MCP1711 is rated for 150 mA. The stock flame firmware runs with the radio
off, and the LED brightness levels are chosen to fit. Two things to keep in
mind when you write your own apps:

- **Brightness costs current.** All 144 LEDs at full brightness is the
  heaviest load the board sees. The SDK's global brightness
  (`candle_display_set_brightness()`) is the easiest way to keep it down.
- **Wi-Fi and Bluetooth transmit in bursts that can exceed 150 mA.** The
  radio has not been validated on this board. If you experiment with it,
  lower the transmit power (`esp_wifi_set_max_tx_power()`), keep the matrix
  dim while transmitting, and watch the log for `Brownout detector was
  triggered` resets.

## Memory and partitions

The module has 4 MB of flash. The examples use ESP-IDF's default
single-app partition table, which leaves room for an app of about 1 MB plus
NVS storage. If you need more space for the app, switch to
`CONFIG_PARTITION_TABLE_SINGLE_APP_LARGE` in menuconfig.

The 2 MB PSRAM is not enabled by default. Turn it on under
`Component config > ESP PSRAM` (mode: Quad) if you need it.

## Datasheets

- [ESP32-S3-WROOM-1 module](https://www.espressif.com/sites/default/files/documentation/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf)
- [ESP32-S3 technical reference manual](https://www.espressif.com/sites/default/files/documentation/esp32-s3_technical_reference_manual_en.pdf)
- [IS31FL3731 LED driver](https://www.lumissil.com/assets/pdf/core/IS31FL3731_DS.pdf)
- [MCP1711 regulator](https://www.microchip.com/en-us/product/MCP1711)
