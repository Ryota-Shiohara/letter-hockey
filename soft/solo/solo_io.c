#include "devices.h"

/* C: 左端は自動反射。P2用デバイスにはアクセスしない。 */
RawInput solo_read_input(void) {
    RawInput raw = {0};
    raw.key[P1] = keypad_read(0);
    raw.steps[P1] = rotary_enc_read(0);
    return raw;
}
