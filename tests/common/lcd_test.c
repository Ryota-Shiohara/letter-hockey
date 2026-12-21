#include <assert.h>
#include "common/internal.h"

static const unsigned int init[] = {0x200,0xa0,0x20,0x15,0,95,0x75,0,63,0xaf};
static unsigned int writes, waits, busy;

unsigned int lcd_busy(void) {
    if (!busy) return 0;
    --busy;
    return 1;
}

void lcd_wait(int n) {
    assert(n == (waits ? 1000 : 700000));
    assert(++waits == writes);
}

void lcd_write(unsigned int word) {
    assert(!busy);
    busy = 2;
    if (writes < 10) {
        assert(word == init[writes]);
    } else {
        int pos = (writes - 10) % (WIDTH * HEIGHT);
        assert(word == (0x100u | pixels[pos / WIDTH][pos % WIDTH]));
    }
    ++writes;
}

int main(void) {
    board_display_init();
    assert(writes == 10 && waits == 10);
    for (int frame = 1; frame <= 2; ++frame) {
        for (int y = 0; y < HEIGHT; ++y)
            for (int x = 0; x < WIDTH; ++x)
                pixels[y][x] = (unsigned char)(y * 17 + x + frame);
        int blocks = 0;
        do {
            ++blocks;
            assert(blocks <= WIDTH * HEIGHT);
        } while (!board_present_step());
        assert(blocks > 1);
        assert(writes == 10u + frame * WIDTH * HEIGHT);
    }
    return 0;
}
