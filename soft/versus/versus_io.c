#include "devices.h"

/* B: IDと端子の対応は hard/versus/versus_top.v と揃える。
   P1 (画面右): KYPD=iod, ENC=ioc / P2 (画面左): KYPD=ioa, ENC=iob */
enum { VERSUS_P1_DEVICE = 0, VERSUS_P2_DEVICE = 1 };

RawInput versus_read_input(void) {
    RawInput raw = {0};
    raw.key[P1] = keypad_read(VERSUS_P1_DEVICE);
    raw.steps[P1] = rotary_enc_read(VERSUS_P1_DEVICE);
    raw.key[P2] = keypad_read(VERSUS_P2_DEVICE);
    raw.steps[P2] = rotary_enc_read(VERSUS_P2_DEVICE);
    return raw;
}
