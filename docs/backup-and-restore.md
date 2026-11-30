# Backing up and restoring the flame

The flame firmware lives in the candle's 4 MB flash. Before you flash your
own app, copy that flash to a file. Writing the file back later returns the
candle to exactly the state it shipped in, flame and saved brightness
setting included.

Keep the backup file for yourself. It is tied to your candle, and it holds
the unpublished flame firmware.

These commands use `esptool`, which comes with ESP-IDF. Run them in the
ESP-IDF shell (see [getting-started.md](getting-started.md)), or install it on
its own with `pip install esptool`. Replace `COM3` with your candle's port.

## Back up

```sh
python -m esptool --chip esp32s3 -p COM3 -b 460800 read-flash 0 0x400000 candle-backup.bin
```

This reads all 4 MB (`0x400000` bytes) and takes about two minutes. The
candle resets afterwards and goes back to its flame.

Check the file is 4,194,304 bytes. Copy it somewhere safe, off this machine
as well.

## Restore

```sh
python -m esptool --chip esp32s3 -p COM3 -b 460800 write-flash 0 candle-backup.bin
```

Press RESET (or unplug and replug) when it finishes. The flame should be
back.

If the port is missing because an app has taken over USB, put the candle in
its bootloader first: hold BOOT, press and release RESET, release BOOT.

## Older esptool versions

esptool 4.x spells the commands with underscores: `read_flash` and
`write_flash`. esptool 5 (bundled with ESP-IDF 6) accepts the hyphenated
forms shown above.

## No backup?

Until the stock firmware is published, there is no official image to
download. If you flashed an app without making a backup, get in touch through
[digitalcandle.ai](https://digitalcandle.ai).
