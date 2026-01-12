#include "pico/stdlib.h"
#include "DEV_Config.h"
#include "EPD_2in13_V4.h"

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define EPD_WIDTH EPD_2in13_V4_WIDTH
#define EPD_HEIGHT EPD_2in13_V4_HEIGHT
#define WIDTH_BYTES ((EPD_WIDTH + 7) / 8)

static inline void set_pixel(uint8_t *buf, int x, int y, bool black) {
    if (x < 0 || y < 0 || x >= EPD_WIDTH || y >= EPD_HEIGHT) {
        return;
    }
    uint32_t index = (uint32_t)(x / 8) + (uint32_t)y * WIDTH_BYTES;
    uint8_t mask = (uint8_t)(0x80u >> (x % 8));
    if (black) {
        buf[index] &= (uint8_t)~mask;
    } else {
        buf[index] |= mask;
    }
}

static void draw_hline(uint8_t *buf, int x0, int x1, int y, bool black) {
    if (y < 0 || y >= EPD_HEIGHT) {
        return;
    }
    if (x0 > x1) {
        int tmp = x0;
        x0 = x1;
        x1 = tmp;
    }
    if (x1 < 0 || x0 >= EPD_WIDTH) {
        return;
    }
    if (x0 < 0) {
        x0 = 0;
    }
    if (x1 >= EPD_WIDTH) {
        x1 = EPD_WIDTH - 1;
    }
    for (int x = x0; x <= x1; x++) {
        set_pixel(buf, x, y, black);
    }
}

static void draw_filled_rect(uint8_t *buf, int x, int y, int w, int h, bool black) {
    for (int yy = 0; yy < h; yy++) {
        draw_hline(buf, x, x + w - 1, y + yy, black);
    }
}

static void draw_filled_circle(uint8_t *buf, int cx, int cy, int r, bool black) {
    int r2 = r * r;
    for (int y = -r; y <= r; y++) {
        for (int x = -r; x <= r; x++) {
            if (x * x + y * y <= r2) {
                set_pixel(buf, cx + x, cy + y, black);
            }
        }
    }
}

static void draw_filled_triangle(uint8_t *buf,
                                 int x0, int y0,
                                 int x1, int y1,
                                 int x2, int y2,
                                 bool black) {
    if (y0 > y1) {
        int tx = x0, ty = y0;
        x0 = x1; y0 = y1;
        x1 = tx; y1 = ty;
    }
    if (y1 > y2) {
        int tx = x1, ty = y1;
        x1 = x2; y1 = y2;
        x2 = tx; y2 = ty;
    }
    if (y0 > y1) {
        int tx = x0, ty = y0;
        x0 = x1; y0 = y1;
        x1 = tx; y1 = ty;
    }

    int total_height = y2 - y0;
    if (total_height == 0) {
        return;
    }

    for (int y = y0; y <= y2; y++) {
        bool second_half = y > y1 || y1 == y0;
        int segment_height = second_half ? (y2 - y1) : (y1 - y0);
        if (segment_height == 0) {
            continue;
        }
        float alpha = (float)(y - y0) / (float)total_height;
        float beta = (float)(y - (second_half ? y1 : y0)) / (float)segment_height;

        int ax = x0 + (int)((x2 - x0) * alpha);
        int bx = second_half ? x1 + (int)((x2 - x1) * beta)
                             : x0 + (int)((x1 - x0) * beta);

        if (ax > bx) {
            int tmp = ax;
            ax = bx;
            bx = tmp;
        }
        draw_hline(buf, ax, bx, y, black);
    }
}

static void draw_elf(uint8_t *buf) {
    memset(buf, 0xFF, WIDTH_BYTES * EPD_HEIGHT);

    int cx = EPD_WIDTH / 2;

    int hat_top = 15;
    int hat_h = 55;
    int hat_base = 80;
    draw_filled_triangle(buf,
                         cx, hat_top,
                         cx - hat_base / 2, hat_top + hat_h,
                         cx + hat_base / 2, hat_top + hat_h,
                         true);

    int brim_y = hat_top + hat_h - 4;
    draw_filled_rect(buf, cx - hat_base / 2, brim_y, hat_base, 6, true);

    int head_r = 22;
    int head_cy = hat_top + hat_h + head_r - 4;
    draw_filled_circle(buf, cx, head_cy, head_r, true);

    int ear_len = 12;
    int ear_h = 16;
    draw_filled_triangle(buf,
                         cx - head_r, head_cy - ear_h / 2,
                         cx - head_r, head_cy + ear_h / 2,
                         cx - head_r - ear_len, head_cy,
                         true);
    draw_filled_triangle(buf,
                         cx + head_r, head_cy - ear_h / 2,
                         cx + head_r, head_cy + ear_h / 2,
                         cx + head_r + ear_len, head_cy,
                         true);

    draw_filled_circle(buf, cx - 7, head_cy - 6, 2, false);
    draw_filled_circle(buf, cx + 7, head_cy - 6, 2, false);
    draw_hline(buf, cx - 6, cx + 6, head_cy + 6, false);

    int body_top = head_cy + head_r + 6;
    int body_w = 60;
    int body_h = 45;
    draw_filled_rect(buf, cx - body_w / 2, body_top, body_w, body_h, true);

    draw_filled_triangle(buf,
                         cx, body_top + 6,
                         cx - 10, body_top + 18,
                         cx + 10, body_top + 18,
                         false);

    draw_hline(buf, cx - body_w / 2 + 4, cx + body_w / 2 - 4, body_top + 30, false);
}

int main(void) {
    if (DEV_Module_Init() != 0) {
        return -1;
    }

    EPD_2in13_V4_Init();
    EPD_2in13_V4_Clear();

    static uint8_t image[WIDTH_BYTES * EPD_HEIGHT];
    draw_elf(image);
    EPD_2in13_V4_Display(image);
    EPD_2in13_V4_Sleep();

    while (true) {
        sleep_ms(1000);
    }
}
