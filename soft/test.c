/* 実機用。配布Makefileの単一翻訳単位を維持する。 */
#include "crt0.c"
#include "common/field.c"
#include "common/input.c"
#include "common/display.c"
#include "common/app.c"
#include "common/board.c"
#include "common/keypad.c"
#include "common/rotary_enc.c"
#include "versus/versus_io.c"
#include "solo/solo_io.c"
#include "versus/versus.c"
#include "versus/versus_view.c"
#include "solo/solo.c"
#include "solo/solo_view.c"

static volatile unsigned int ticks;

void interrupt_handler(void) {
    ++ticks;
}

void main(void) {
    static App app;
    char held[2] = {0};
    volatile unsigned int *buttons = (volatile unsigned int *)0xff04;
    unsigned int prev = *buttons, pending = 0;
    board_display_init();
    app.selected = (*buttons & 1) ? SOLO : VERSUS;
    app_draw(&app);
    int presenting = 1;
    unsigned int last = ticks;
    for (;;) {
        unsigned int sw = *buttons;
        pending |= sw & ~prev;
        prev = sw;
        if (!presenting && last != ticks) {
            last = ticks;
            app_tick(&app, (sw & 1) ? SOLO : VERSUS, pending & (1u << 7), pending & (1u << 4));
            pending = 0;
            app_draw(&app);
            presenting = 1;
        }
        RawInput raw = app_read_input(&app);
        Input input = input_edges(&raw, held);
        if (app.scene == PLAYING) field_input(&app.field, &input);
        if (presenting && board_present_step()) presenting = 0;
    }
}
