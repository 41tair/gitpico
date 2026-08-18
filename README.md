# Pico W + Waveshare 2.13" e-Paper V4 (B/W) — Hello World

This minimal Raspberry Pi Pico SDK C project displays **Hello World** on a
Waveshare 2.13" e-Paper HAT (V4, black/white) whenever the Pico boots. The text
is centered in the panel's landscape orientation. After the refresh, the panel
enters deep sleep and retains the image without further display updates.

## Wiring

These pins match `lib/Config/DEV_Config.c`:

- EPD_RST  -> GP12
- EPD_DC   -> GP8
- EPD_BUSY -> GP13
- EPD_CS   -> GP9
- EPD_CLK  -> GP10 (SPI1 SCK)
- EPD_MOSI -> GP11 (SPI1 TX)
- VCC      -> 3V3
- GND      -> GND

## Build and flash

Install the compiler and the
[Raspberry Pi Pico C/C++ SDK](https://github.com/raspberrypi/pico-sdk). On
Omarchy or another Arch-based system:

```bash
sudo pacman -S --needed cmake arm-none-eabi-gcc arm-none-eabi-newlib
git clone --recurse-submodules https://github.com/raspberrypi/pico-sdk.git "$HOME/pico-sdk"
```

Then configure and build (replace the SDK path if yours is elsewhere):

```bash
cmake -S . -B build -DPICO_SDK_PATH="$HOME/pico-sdk"
cmake --build build -j
```

Hold the Pico's **BOOTSEL** button while connecting it over USB, then copy
`build/pico_epaper_hello.uf2` to the `RPI-RP2` drive. On this first boot and
every later power-up, the display refreshes to show **Hello World**.
