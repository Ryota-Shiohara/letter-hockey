#include <assert.h>
#include "devices.h"
#include "versus/versus.h"

int main(void) {
    RawInput raw = versus_read_input();
    assert(raw.key[P1] == '0' && raw.key[P2] == 'F');
    assert(raw.steps[P1] == 2 && raw.steps[P2] == -1);
    raw = versus_read_input();
    assert(raw.key[P1] == '0' && raw.steps[P1] == 0 && raw.steps[P2] == 0);
    Field f = {.mode=VERSUS, .ball={48,32,2,2,'A'}, .paddle_y={32,32}};
    versus_init();
    assert(versus_update((Event){EV_MISS,P2}) == SERVE_P2);
    assert(versus_score(P1) == 1);
    for (int i = 1; i <= 5; ++i) {
        assert(versus_update((Event){EV_HIT,P1}) == CONTINUE_PLAY);
        Action a = versus_update((Event){EV_MISS,P1});
        assert(a == (i == 5 ? FINISH : SERVE_P1));
        versus_draw(&f, a == FINISH);
        assert(versus_score(P2) == i);
    }
    versus_init();
    assert(!versus_score(P1) && !versus_score(P2));
    return 0;
}
