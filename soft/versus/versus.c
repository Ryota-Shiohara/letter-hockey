#include "versus.h"

static int versus_points[2];

void versus_init(void) {
    versus_points[P1] = versus_points[P2] = 0;
}

int versus_score(Player p) {
    return versus_points[p];
}

Action versus_update(Event event) {
    if (event.type != EV_MISS) return CONTINUE_PLAY;
    Player winner = event.player == P1 ? P2 : P1;
    if (++versus_points[winner] >= 5) return FINISH;
    return event.player == P1 ? SERVE_P1 : SERVE_P2;
}
