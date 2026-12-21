#include "versus.h"

void versus_draw(const Field *f, int finished) {
    if (finished) {
        draw_text(20, 24, versus_score(P1) > versus_score(P2) ? "P1 WINS" : "P2 WINS");
        draw_text(4, 48, "3:NEW 0:TOP");
    }
    draw_number(28, 0, versus_score(P2));
    draw_number(60, 0, versus_score(P1));
    if (!finished) draw_field(f);
}
