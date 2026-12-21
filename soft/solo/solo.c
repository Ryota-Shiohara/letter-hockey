#include "solo.h"

static int solo_returns;

void solo_init(void) {
    solo_returns = 0;
}

int solo_score(void) {
    return solo_returns;
}

Action solo_update(Event event) {
    if (event.type == EV_HIT && event.player == P1) ++solo_returns;
    if (event.type == EV_MISS && event.player == P1) return FINISH;
    return CONTINUE_PLAY;
}
