#include "internal.h"
#include "../ChrFont0.h"

unsigned char pixels[HEIGHT][WIDTH];

void display_clear(void) {
    for (int y = 0; y < HEIGHT; ++y)
        for (int x = 0; x < WIDTH; ++x) pixels[y][x] = 0;
}

static void display_char(int x, int y, char c, unsigned char color) {
    if (c < ' ' || c > '~') return;
    for (int i = 0; i < 8; ++i) {
        unsigned char bits = font8x8[8 * (c - ' ') + i];
        for (int j = 0; j < 8; ++j) {
            if ((unsigned)(x+i) < WIDTH && (unsigned)(y+j) < HEIGHT)
                pixels[y+j][x+i] = bits & (1 << j) ? color : 0;
        }
    }
}

void draw_text(int x, int y, const char *text) {
    while (*text) {
        display_char(x, y, *text++, 255);
        x += 8;
    }
}

void draw_number(int x, int y, int value) {
    char digits[11];
    int i = 10;
    digits[i] = 0;
    if (value < 0) return;
    do {
        digits[--i] = '0' + value % 10;
        value /= 10;
    } while (value);
    draw_text(x, y, digits + i);
}

void draw_field(const Field *f) {
    for (int y = 0; y < HEIGHT; ++y) {
        int left = y - f->paddle_y[P2];
        int right = y - f->paddle_y[P1];
        if (f->mode == SOLO || (left >= -HALF_HEIGHT && left < HALF_HEIGHT))
            pixels[y][1] = pixels[y][2] = 255;
        if (right >= -HALF_HEIGHT && right < HALF_HEIGHT)
            pixels[y][93] = pixels[y][94] = 255;
    }
    display_char(f->ball.x - 4, f->ball.y - 4, f->ball.symbol,
                 f->at_paddle ? 252 : 255);
}
