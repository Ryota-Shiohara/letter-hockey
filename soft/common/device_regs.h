#ifndef LETTER_HOCKEY_DEVICE_REGS_H
#define LETTER_HOCKEY_DEVICE_REGS_H

enum { KEY_REG = 0xff10, ENC_REG = 0xff14 };

#ifdef DEVICE_TEST
unsigned int device_register(unsigned int address);
#else
static inline unsigned int device_register(unsigned int address) {
    const volatile unsigned int *port = address == KEY_REG
        ? (const volatile unsigned int *)KEY_REG
        : (const volatile unsigned int *)ENC_REG;
    return *port;
}
#endif

static inline unsigned int device_byte(unsigned int address, int id) {
    return (device_register(address) >> (8 * id)) & 0xffu;
}
#endif
