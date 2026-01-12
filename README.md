# Pico W + Waveshare 2.13" e‑Paper V4 (B/W) — Elf MVP

This is a minimal Raspberry Pi Pico SDK C project that draws a simple "elf" and displays it on a Waveshare 2.13" e‑Paper HAT (V4, black/white).

## Wiring (default pin map)
These match the defaults in `lib/Config/DEV_Config.c`:

- EPD_RST  -> GP12
- EPD_DC   -> GP8
- EPD_BUSY -> GP13
- EPD_CS   -> GP9
- EPD_CLK  -> GP10 (SPI1 SCK)
- EPD_MOSI -> GP11 (SPI1 TX)
- VCC      -> 3V3
- GND      -> GND

## Build
You need the Pico SDK installed and `PICO_SDK_PATH` set.

```bash
mkdir build
cd build
cmake ..
make -j
```

Flash the generated `pico_epaper_elf.uf2` to the Pico W.
