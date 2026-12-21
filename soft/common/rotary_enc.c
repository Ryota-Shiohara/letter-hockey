#include "devices.h"
#include "device_regs.h"

int rotary_enc_read(int device_id) {
    static unsigned char previous[2], initialized[2];
    if ((unsigned int)device_id >= 2) return 0;
    unsigned int now = device_byte(ENC_REG, device_id);
    int delta = (now - previous[device_id]) & 0xffu;
    previous[device_id] = now;
    if (!initialized[device_id]) {
        initialized[device_id] = 1;
        return 0;
    }
    return delta >= 128 ? delta - 256 : delta;
}
