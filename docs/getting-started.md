# Getting started

From a candle in its box to your own code on the matrix. Allow about half an
hour, most of it for installing the toolchain.

You need:

- a Digital Candle,
- a USB-C cable that carries data (some charging cables do not),
- a Windows, macOS or Linux computer.

## 1. Back up your candle first

Flashing your own app replaces the flame firmware. The flame's source is not
published yet, so **make a copy of your candle's flash before you do
anything else**. It takes about two minutes and lets you put the flame back
at any time. The steps are in [backup-and-restore.md](backup-and-restore.md).

## 2. Install ESP-IDF

The candle is programmed with [ESP-IDF](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/get-started/index.html),
Espressif's official framework for the ESP32-S3. The SDK and examples are
tested with **ESP-IDF v6.0.1** and need v5.3 or newer.

- **Windows:** use the ESP-IDF Installation Manager from the link above. It
  installs the tools and adds an "ESP-IDF PowerShell" shortcut. Run every
  command below in that shell.
- **macOS and Linux:** follow the manual install steps on the same page, then
  run `. $HOME/esp/esp-idf/export.sh` in each new terminal.

Check it worked:

```sh
idf.py --version
```

If you prefer an editor, the
[ESP-IDF extension for VS Code](https://marketplace.visualstudio.com/items?itemName=espressif.esp-idf-extension)
wraps the same tools; open an example folder and use its build and flash
buttons.

## 3. Get this repository

```sh
git clone https://github.com/bateske/DigitalCandle.git
cd DigitalCandle/examples/hello_candle
```

## 4. Build

```sh
idf.py build
```

The examples already set the target to `esp32s3`, so there is no need for
`idf.py set-target`. The first build compiles all of ESP-IDF and takes a few
minutes; later builds take seconds.

## 5. Find the serial port

Plug the candle in. It appears as a USB serial port:

| OS | Port looks like | Where to look |
| --- | --- | --- |
| Windows | `COM3`, `COM7`, ... | Device Manager, under Ports (COM & LPT), "USB Serial Device" |
| macOS | `/dev/cu.usbmodem1101` | `ls /dev/cu.usbmodem*` |
| Linux | `/dev/ttyACM0` | `ls /dev/ttyACM*` (add yourself to the `dialout` group if access is denied) |

## 6. Flash and watch the log

```sh
idf.py -p COM3 flash monitor
```

Replace `COM3` with your port. The candle resets into the bootloader on its
own, takes the new firmware and starts it. Every LED lights in turn from the
top-left, then the demo moves through a few drawing scenes. The monitor shows
the app's log; press `Ctrl+]` to leave it.

## 7. Write your own app

Copy [`examples/blank`](../examples/blank) somewhere and start editing
`main/main.c`. The whole program is:

```c
#include "candle.h"

void app_main(void)
{
    ESP_ERROR_CHECK(candle_init());
    candle_canvas_t canvas;

    while (true) {
        candle_clear(&canvas, 0);
        candle_set(&canvas, 4, 8, 255); /* x, y, brightness */
        candle_show(&canvas);
        candle_frame_sync(30);         /* 30 frames per second */
    }
}
```

If you copy an example out of this repository, its `CMakeLists.txt` can no
longer find `components/candle` by relative path. Either set
`EXTRA_COMPONENT_DIRS` to wherever you keep the SDK, or let the ESP-IDF
component manager fetch it by adding `main/idf_component.yml`:

```yaml
dependencies:
  candle:
    git: https://github.com/bateske/DigitalCandle.git
    path: components/candle
```

and removing the `EXTRA_COMPONENT_DIRS` line.

Next:

- [api.md](api.md): every function in the SDK.
- [display.md](display.md): how brightness, timing and the matrix work.
- [hardware.md](hardware.md): pins, buttons, USB and power.

## If the candle stops showing up

An app that crashes at boot, sleeps, or reuses the USB pins can make the
serial port disappear. The ROM bootloader is always there underneath:

1. Hold the **BOOT** button.
2. Press and release **RESET**.
3. Release **BOOT**.

The port comes back with the chip waiting for new firmware. Flash any example
(or your backup) as usual, then press RESET to run it.

On the schematic, BOOT is SW1 and RESET is SW2.

## Troubleshooting

**`no IS31FL3731 at 0x74` in the log.** The ESP32 cannot reach the LED
driver. Check the build uses this repository's `candle` component and that
nothing in your app reconfigures IO15 or IO16.

**The matrix is dark but the log looks fine.** Make sure your loop calls
`candle_show()`, and that brightness is not 0 (`candle_display_set_brightness`).

**Random resets with `Brownout detector was triggered`.** The 3.3 V supply
is running out of headroom. Lower the brightness, and see the power notes in
[hardware.md](hardware.md#power) if you are using Wi-Fi or Bluetooth.

**`A fatal error occurred: Failed to connect`.** Use a data-capable USB
cable, close any other serial monitor on the same port, then try the BOOT +
RESET sequence above.
