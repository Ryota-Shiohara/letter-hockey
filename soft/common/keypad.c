#include "devices.h"
#include "device_regs.h"

char keypad_read(int device_id) {
    if ((unsigned int)device_id >= 2) return 0;
    unsigned int key = device_byte(KEY_REG, device_id);
    if ((key >= '0' && key <= '9') || (key >= 'A' && key <= 'F'))
        return (char)key;
    return 0;
}
