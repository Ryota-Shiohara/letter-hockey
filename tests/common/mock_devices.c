#include <assert.h>
#include "devices.h"

/* IDの取り違えと差分の二重読みを検出する固定入力。 */
char keypad_read(int id) {
    assert(id == 0 || id == 1);
    return id == 0 ? '0' : 'F';
}

int rotary_enc_read(int id) {
    static int delta[2] = {2, -1};
    assert(id == 0 || id == 1);
    int value = delta[id];
    delta[id] = 0;
    return value;
}
