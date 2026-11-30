# Examples

Each folder is a complete ESP-IDF project. Build and flash any of them from
inside its folder:

```sh
cd examples/hello_candle
idf.py -p COM3 flash monitor
```

| Example | Shows |
| --- | --- |
| [`blank`](blank) | The smallest app: one breathing pixel. Copy this to start your own. |
| [`hello_candle`](hello_candle) | A tour of the drawing functions, starting with every LED in order to check orientation. |
| [`scroll_text`](scroll_text) | Scrolling text in the 5 x 7 font, with a counter in the 3 x 5 font. |
| [`button`](button) | Click and long-press events, global brightness, the status LED. |
| [`life`](life) | Conway's Game of Life with soft fades. Click to reseed. |

[Back up your candle](../docs/backup-and-restore.md) before flashing any of
these for the first time.
