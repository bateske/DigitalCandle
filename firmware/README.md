# Stock firmware

This folder will hold the source of the firmware every Digital Candle ships
with: the flame, the brightness button, and whatever comes after.

It is not published yet. When it is, it will:

- be an ESP-IDF project in this folder, built and flashed the same way as the
  examples (`idf.py build`, `idf.py flash`),
- use the same [`candle` component](../components/candle) for the board, the
  display and the button, so anything you learn from the SDK carries over.

Until then, [back up your candle](../docs/backup-and-restore.md) before
flashing your own apps. The backup is a complete copy of the stock firmware
and can be written back at any time.
