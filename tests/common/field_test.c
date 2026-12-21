#include <assert.h>
#include "common/internal.h"

static Field approach(int y) {
    Field f;
    field_serve(&f, VERSUS, P1);
    f.ball = (Ball){86, y-2, 2, 2, 'A'};
    return f;
}

int main(void) {
    Field hit = approach(32);
    hit.ball.x -= 2;
    field_input(&hit, &(Input){{1,0}, {0,0}});
    field_step(&hit);
    assert(!hit.at_paddle && hit.strike_steps == 0);
    field_input(&hit, &(Input){{-2,3}, {0,0}});
    field_input(&hit, &(Input){{1,0}, {0,0}});
    field_step(&hit);
    assert(hit.at_paddle && hit.strike_steps == -1);
    field_input(&hit, &(Input){{4,0}, {'A',0}});
    assert(hit.strike_steps == -1);
    assert(field_step(&hit).type == EV_HIT);
    assert(hit.strike_steps == 0 && hit.ball.vx == -2 && hit.ball.vy == 2);

    field_serve(&hit, VERSUS, P2);
    hit.ball = (Ball){9, 30, -2, 2, '7'};
    field_input(&hit, &(Input){{-3,2}, {0,0}});
    field_step(&hit);
    assert(hit.at_paddle && hit.strike_steps == 2);
    assert(field_step(&hit).type == EV_MISS && hit.strike_steps == 0);

    Field f = approach(20);
    char held[2] = {0};
    RawInput raw = {{0, 0}, {'A', 0}};
    Input press = input_edges(&raw, held);
    field_input(&f, &press);
    assert(field_step(&f).type == EV_NONE && f.at_paddle && !f.strike_key);
    press = input_edges(&raw, held);
    field_input(&f, &press);
    assert(field_step(&f).type == EV_MISS);
    assert(!f.at_paddle && !f.strike_key);

    f = approach(44);
    assert(field_step(&f).type == EV_MISS);
    f = approach(20);
    field_step(&f);
    raw.key[P1] = 0;
    input_edges(&raw, held);
    raw.key[P1] = 'A';
    press = input_edges(&raw, held);
    field_input(&f, &press);
    Event e = field_step(&f);
    assert(e.type == EV_HIT && e.player == P1 && f.receiver == P2);
    assert(f.ball.vx < 0 && f.ball.symbol != 'A');

    f = approach(32);
    field_step(&f);
    field_input(&f, &(Input){{20,-20}, {0,'A'}});
    assert(f.paddle_y[P1] == 52 && f.paddle_y[P2] == 12);
    assert(field_step(&f).type == EV_MISS);
    f = approach(32);
    field_step(&f);
    field_input(&f, &(Input){{0,0}, {'0',0}});
    field_input(&f, &press);
    assert(field_step(&f).type == EV_MISS);

    f = approach(59);
    f.paddle_y[P1] = 52;
    field_step(&f);
    assert(f.at_paddle && f.ball.symbol == 'A');
    field_input(&f, &press);
    assert(field_step(&f).type == EV_HIT && f.ball.vy < 0);
    field_serve(&f, SOLO, P2);
    f.ball = (Ball){8, 20, -2, 2, '0'};
    assert(field_step(&f).type == EV_WALL && f.receiver == P1);
    assert(f.ball.symbol != '0' && !f.at_paddle);
    f.ball = (Ball){40, 5, 2, -2, 'B'};
    assert(field_step(&f).type == EV_SIDE && f.ball.vy > 0 && f.ball.symbol != 'B');
    return 0;
}
