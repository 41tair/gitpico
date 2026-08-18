#include "pico/stdlib.h"

#include "DEV_Config.h"
#include "EPD_2in13_V4.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define EPD_WIDTH EPD_2in13_V4_WIDTH
#define EPD_HEIGHT EPD_2in13_V4_HEIGHT
#define WIDTH_BYTES ((EPD_WIDTH + 7) / 8)
#define IMAGE_SIZE (WIDTH_BYTES * EPD_HEIGHT)
#define DISPLAY_WIDTH EPD_HEIGHT
#define DISPLAY_HEIGHT EPD_WIDTH

typedef struct {
    char character;
    uint8_t rows[7];
} glyph_t;

/* Five-bit-wide glyphs, stored one row at a time from top to bottom. */
static const glyph_t font[] = {
    {' ', {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}},
    {'H', {0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}},
    {'W', {0x11, 0x11, 0x11, 0x15, 0x15, 0x15, 0x0A}},
    {'d', {0x01, 0x01, 0x0D, 0x13, 0x11, 0x13, 0x0D}},
    {'e', {0x00, 0x00, 0x0E, 0x11, 0x1F, 0x10, 0x0E}},
    {'l', {0x0C, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E}},
    {'o', {0x00, 0x00, 0x0E, 0x11, 0x11, 0x11, 0x0E}},
    {'r', {0x00, 0x00, 0x16, 0x19, 0x10, 0x10, 0x10}},
};

static void set_pixel(uint8_t *image, int x, int y, bool black)
{
    if (x < 0 || x >= EPD_WIDTH || y < 0 || y >= EPD_HEIGHT) {
        return;
    }

    const size_t index = (size_t)y * WIDTH_BYTES + (size_t)x / 8;
    const uint8_t mask = (uint8_t)(0x80u >> (x % 8));
    if (black) {
        image[index] &= (uint8_t)~mask;
    } else {
        image[index] |= mask;
    }
}

/* Rotate the panel's 122x250 native memory into its 250x122 physical layout. */
static void set_display_pixel(uint8_t *image, int x, int y, bool black)
{
    if (x < 0 || x >= DISPLAY_WIDTH || y < 0 || y >= DISPLAY_HEIGHT) {
        return;
    }
    set_pixel(image, EPD_WIDTH - 1 - y, x, black);
}

static const uint8_t *find_glyph(char character)
{
    for (size_t i = 0; i < sizeof(font) / sizeof(font[0]); ++i) {
        if (font[i].character == character) {
            return font[i].rows;
        }
    }
    return font[0].rows;
}

static void draw_character(uint8_t *image, int x, int y, char character, int scale)
{
    const uint8_t *rows = find_glyph(character);

    for (int row = 0; row < 7; ++row) {
        for (int column = 0; column < 5; ++column) {
            if ((rows[row] & (uint8_t)(1u << (4 - column))) == 0) {
                continue;
            }
            for (int dy = 0; dy < scale; ++dy) {
                for (int dx = 0; dx < scale; ++dx) {
                    set_display_pixel(image,
                                      x + column * scale + dx,
                                      y + row * scale + dy,
                                      true);
                }
            }
        }
    }
}

static void draw_centered_text(uint8_t *image, int y, const char *text, int scale)
{
    const int length = (int)strlen(text);
    const int width = length == 0 ? 0 : (length * 6 - 1) * scale;
    int x = (DISPLAY_WIDTH - width) / 2;

    for (int i = 0; i < length; ++i) {
        draw_character(image, x, y, text[i], scale);
        x += 6 * scale;
    }
}

static void draw_hello_world(uint8_t *image)
{
    const int scale = 3;
    const int glyph_height = 7 * scale;
    const int top = (DISPLAY_HEIGHT - glyph_height) / 2;

    memset(image, 0xFF, IMAGE_SIZE);
    draw_centered_text(image, top, "Hello World", scale);
}

int main(void)
{
    static uint8_t image[IMAGE_SIZE];

    if (DEV_Module_Init() != 0) {
        return 1;
    }

    draw_hello_world(image);
    EPD_2in13_V4_Init();
    EPD_2in13_V4_Display(image);
    EPD_2in13_V4_Sleep();
    DEV_Module_Exit();

    /* E-paper keeps the image without power, so no further refresh is needed. */
    while (true) {
        sleep_ms(1000);
    }
}
