#include <assert.h>
#include "solo/solo.h"

int main(void) {
    Field f = {.mode=SOLO, .ball={48,32,2,2,'7'}, .paddle_y={32,32}};
    solo_init();
    for (int i = 1; i <= 2; ++i) {
        assert(solo_update((Event){EV_HIT,P1}) == CONTINUE_PLAY);
        assert(solo_update((Event){EV_WALL,P2}) == CONTINUE_PLAY);
        assert(solo_update((Event){EV_SIDE,P1}) == CONTINUE_PLAY);
        solo_draw(&f, 0);
        assert(solo_score() == i);
    }
    assert(solo_update((Event){EV_MISS,P1}) == FINISH);
    solo_draw(&f, 1);
    assert(solo_score() == 2);
    solo_init();
    assert(!solo_score());
    return 0;
}
