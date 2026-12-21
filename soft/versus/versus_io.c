#include "devices.h"

/* B: 独立2組を仮定した論理割り当て。物理配線は hard/versus/ で確認する。 */
RawInput versus_read_input(void) {
    RawInput raw = {0};
    raw.key[P1] = keypad_read(0);
    raw.steps[P1] = rotary_enc_read(0);
    raw.key[P2] = keypad_read(1);
    raw.steps[P2] = rotary_enc_read(1);
    return raw;
}
