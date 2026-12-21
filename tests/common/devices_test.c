#include <assert.h>
#include "common/internal.h"
#include "common/device_regs.h"

static unsigned int keys, counts, reads;

unsigned int device_register(unsigned int address) {
    ++reads;
    assert(address == 0xff10 || address == 0xff14);
    return address == 0xff10 ? keys : counts;
}

int main(void) {
    assert(!keypad_read(-1) && !rotary_enc_read(2) && !reads);
    keys = 0x4630;
    assert(keypad_read(0) == '0' && keypad_read(1) == 'F');
    char held[2] = {0};
    RawInput raw = {{0,0}, {keypad_read(0), keypad_read(1)}};
    assert(input_edges(&raw, held).key[P1] == '0');
    assert(!input_edges(&raw, held).key[P1]);
    keys = 0x4700;
    assert(!keypad_read(0) && !keypad_read(1));

    counts = 0x01fe;
    assert(!rotary_enc_read(0) && !rotary_enc_read(1));
    counts = 0xfe01;
    assert(rotary_enc_read(1) == -3);
    assert(rotary_enc_read(0) == 3);
    assert(!rotary_enc_read(0) && !rotary_enc_read(1));
    counts = 0xff00;
    assert(rotary_enc_read(0) == -1 && rotary_enc_read(1) == 1);
    return 0;
}
