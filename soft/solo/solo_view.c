#include "solo.h"

void solo_draw(const Field *f, int finished) {
    if (finished) {
        draw_text(12, 12, "GAME OVER");
        draw_text(4, 48, "3:NEW 0:TOP");
    }
    draw_number(12, finished ? 28 : 0, solo_score());
    if (!finished) draw_field(f);
}
