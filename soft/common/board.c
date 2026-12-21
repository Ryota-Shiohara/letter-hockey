#include "internal.h"

/* 0xff0c: write bit9 = power, bit8 = data, read bit0 = SPI busy. */
enum { LCD_POWER = 0x200, LCD_DATA = 0x100, LCD_BURST = 16 };

#ifdef LCD_TEST
/* Host test supplies the register and delay functions. */
unsigned int lcd_busy(void);
void lcd_write(unsigned int word);
void lcd_wait(int iterations);
#else
static volatile unsigned int *const lcd_port = (volatile unsigned int *)0xff0c;

static unsigned int lcd_busy(void) {
    return *lcd_port & 1u;
}

static void lcd_write(unsigned int word) {
    *lcd_port = word;
}

static void lcd_wait(int iterations) {
    for (volatile int i = 0; i < iterations; ++i) {}
}
#endif

static void lcd_send(unsigned int word) {
    while (lcd_busy()) {}
    lcd_write(word);
}

void board_display_init(void) {
    static const unsigned char commands[] = {
        0xa0, 0x20,             /* 8-bit colour, horizontal increment */
        0x15, 0, WIDTH - 1,
        0x75, 0, HEIGHT - 1,
        0xaf
    };
    lcd_send(LCD_POWER);
    lcd_wait(700000);
    for (unsigned int i = 0; i < sizeof commands; ++i) {
        lcd_send(commands[i]);
        lcd_wait(1000);
    }
}

/* 完了まで pixels を書き換えない。各ブロックの間に入力走査を行う。 */
int board_present_step(void) {
    static int x, y;
    for (int i = 0; i < LCD_BURST; ++i) {
        lcd_send(LCD_DATA | pixels[y][x]);
        if (++x == WIDTH) {
            x = 0;
            if (++y == HEIGHT) {
                y = 0;
                return 1;
            }
        }
    }
    return 0;
}
