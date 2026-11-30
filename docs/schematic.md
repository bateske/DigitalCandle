# Schematic

This page is the complete schematic of the Digital Candle board, written out
as text: every part and every net. It is enough to understand, probe and
program the board. Board layout files are not published.

## Credit

The LED driver and matrix section started from Adafruit's
[IS31FL3731 CharliePlex LED Breakout](https://github.com/adafruit/Adafruit-IS31FL3731-CharliePlex-LED-Breakout-PCB)
and its matching LED grid. That design was made by Limor Fried (Ladyada) for
Adafruit Industries and is shared under Creative Commons
Attribution/Share-Alike. Adafruit invests time and resources providing open
source designs; please support them by buying from
[adafruit.com](https://www.adafruit.com). This schematic documentation is
shared under the same terms (CC BY-SA 4.0).

## Parts

| Ref | Part | Value | Function |
| --- | --- | --- | --- |
| U2 | ESP32-S3-WROOM-1-N4R2 | | Microcontroller module, 4 MB flash, 2 MB PSRAM |
| U1 | IS31FL3731-SALS2 | | 144-LED charlieplex PWM driver, I2C |
| IC2 | 3.3 V LDO regulator | 3.3 V | Low-dropout regulator, 1 A |
| J1 | USB-C receptacle | | Power and USB data |
| SW1 | KMR2 tactile switch | | BOOT button |
| SW2 | KMR2 tactile switch | | RESET button |
| LED1 | LED | | Status LED |
| C1-1 ... C9-16 | LED | 144 pcs | Matrix LEDs |
| R1 | Resistor | 20 k | IS31FL3731 `R_EXT`, sets LED current |
| R2 | Resistor | 4.7 k | IS31FL3731 `SDB` pull-up |
| R3 | Resistor | 4.7 k | SDA pull-up |
| R4 | Resistor | 4.7 k | SCL pull-up |
| R5 | Resistor | 4.7 k | IS31FL3731 `INTB` pull-up |
| R6 | Resistor | 4.7 k | IS31FL3731 `AD` to GND (address 0x74) |
| R7 | Resistor | 4.7 k | `EN` pull-up |
| R8, R9 | Resistor | 5.1 k | USB-C CC pull-downs |
| R10 | Resistor | 4.7 k | Status LED series resistor |
| C1 | Capacitor | 1 uF | 3.3 V decoupling |
| C2 | Capacitor | 0.1 uF | IS31FL3731 `C_FILT` |
| C3 | Capacitor | 1 uF | `EN` reset delay |
| C5 | Capacitor | 0.1 uF | 3.3 V decoupling |
| C6 | Capacitor | 4.7 uF | Regulator input |
| C11 | Capacitor | 1 uF | Regulator output |

## Nets

### Power

| Net | Connections |
| --- | --- |
| VIN (USB 5 V) | J1 `VBUS`, IC2 `VIN`, IC2 enable (regulator always on), C6 |
| 3.3V | IC2 `VOUT`, U2 `3V3`, U1 `VCC`, C1, C5, C11, R2, R3, R4, R5, R7 |
| GND | J1 `GND` and shield, IC2 `GND`, U2 `GND`, U1 `GND`, U1 `AUDIOIN`, SW1, SW2, R1, R6, R8, R9, LED1 cathode, C1, C2, C3, C5, C6, C11 |

### USB

| Net | Connections |
| --- | --- |
| D+ | J1 `D+`, U2 `IO20` |
| D- | J1 `D-`, U2 `IO19` |
| CC1 | J1 `CC1`, R9 to GND |
| CC2 | J1 `CC2`, R8 to GND |

### ESP32-S3

| Net | Connections |
| --- | --- |
| SDA | U2 `IO15`, U1 `SDA`, R3 to 3.3V |
| SCL | U2 `IO16`, U1 `SCL`, R4 to 3.3V |
| BOOT0 | U2 `IO0`, SW1 to GND |
| RESET | U2 `EN`, SW2 to GND, R7 to 3.3V, C3 to GND |
| D13 | U2 `IO13`, R10, then LED1 to GND |

All other module pins are not connected: IO1 to IO12, IO14, IO17, IO18,
IO21, IO35 to IO42, IO45 to IO48, TXD0 and RXD0.

### IS31FL3731

| Pin | Net | Connections |
| --- | --- | --- |
| `SDA` | SDA | U2 `IO15` |
| `SCL` | SCL | U2 `IO16` |
| `AD` | ADDR | R6 to GND, so the 7-bit address is `0x74` |
| `SDB` | SHUTDOWN | R2 to 3.3V (hardware shutdown never asserted) |
| `INTB` | INTB | R5 to 3.3V (not connected to the ESP32) |
| `R_EXT` | N$2 | R1 (20 k) to GND |
| `C_FILT` | N$1 | C2 (0.1 uF) to GND |
| `AUDIOIN` | GND | |
| `VCC` | 3.3V | |
| `CA1` ... `CA9` | CA1 ... CA9 | Matrix A charlieplex lines |
| `CB1` ... `CB9` | CB1 ... CB9 | Matrix B charlieplex lines |

### LED matrix

The 144 LEDs are wired as the IS31FL3731 datasheet's two 8 x 9 charlieplex
matrices (A on `CA1`-`CA9`, B on `CB1`-`CB9`). Each LED's reference follows
the datasheet's naming, `C<row>-<column>`, and its PWM register is

```
register = 0x24 + 16 * (row - 1) + (column - 1)
```

The board stands the 16 x 9 grid on its end. On the candle, looking at the
front, the LED at `(x, y)` (x = 0..8 left to right, y = 0..15 top to bottom)
is:

```
part     = C<x + 1>-<16 - y>
register = 0x24 + 16 * x + (15 - y)
```

So the top-left LED is `C1-16`, the bottom-left is `C1-1` and the top-right
is `C9-16`. The SDK does this mapping in `candle_display_led_index()`.

| | x = 0 | x = 1 | ... | x = 8 |
| --- | --- | --- | --- | --- |
| **y = 0** (top) | C1-16 | C2-16 | ... | C9-16 |
| **y = 1** | C1-15 | C2-15 | ... | C9-15 |
| ... | | | | |
| **y = 15** (bottom) | C1-1 | C2-1 | ... | C9-1 |
