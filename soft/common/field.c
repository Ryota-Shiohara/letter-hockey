#include "game.h"
#include "internal.h"

static char field_symbol(char previous) {
    static unsigned int seed = 1;
    const char *symbols = "0123456789ABCDEF";
    seed = seed * 1664525u + 1013904223u;
    unsigned int index = seed >> 28;
    if (symbols[index] == previous) index = (index + 1) & 15;
    return symbols[index];
}

void field_serve(Field *f, Mode mode, Player receiver) {
    f->mode = mode;
    f->receiver = receiver;
    f->paddle_y[P1] = f->paddle_y[P2] = 32;
    f->at_paddle = 0;
    f->strike_key = 0;
    f->strike_steps = 0;
    f->ball = (Ball){48, 32, receiver == P1 ? 2 : -2, 2, field_symbol(0)};
}

void field_input(Field *f, const Input *in) {
    for (int p = P1; p <= P2; ++p) {
        if (p == P2 && f->mode == SOLO) break;
        int y = f->paddle_y[p] + 4 * in->steps[p];
        if (y < HALF_HEIGHT) y = HALF_HEIGHT;
        if (y > HEIGHT - HALF_HEIGHT) y = HEIGHT - HALF_HEIGHT;
        f->paddle_y[p] = y;
        if (!f->at_paddle && p == (int)f->receiver)
            f->strike_steps += in->steps[p];
    }
    if (f->at_paddle && !f->strike_key)
        f->strike_key = in->key[f->receiver];
}

/* 追加ルール用。時計回りは下向き、反時計回りは上向き。 */
static int field_paddle_vy(int vy, int steps) {
    (void)steps;
    return vy;
}

static void field_return(Field *f) {
    f->ball.vx = -f->ball.vx;
    f->receiver = f->receiver == P1 ? P2 : P1;
    f->ball.symbol = field_symbol(f->ball.symbol);
}

Event field_step(Field *f) {
    Ball *b = &f->ball;
    Player p = f->receiver;
    if (f->at_paddle) {
        int ok = f->strike_key == b->symbol;
        f->at_paddle = 0;
        f->strike_key = 0;
        if (ok) {
            b->vy = field_paddle_vy(b->vy, f->strike_steps);
            field_return(f);
        }
        f->strike_steps = 0;
        return (Event){ok ? EV_HIT : EV_MISS, p};
    }

    int steps = f->strike_steps;
    f->strike_steps = 0;
    /* 斜め移動を1pxずつ進め、判定線を飛び越さない。 */
    int dx = b->vx < 0 ? -b->vx : b->vx;
    int dy = b->vy < 0 ? -b->vy : b->vy;
    int n = dx > dy ? dx : dy;
    int ax = 0, ay = 0;
    Event event = {EV_NONE, p};
    for (int i = 0; i < n; ++i) {
        ax += dx;
        ay += dy;
        if (ax >= n) {
            b->x += b->vx > 0 ? 1 : -1;
            ax -= n;
        }
        int side = 0;
        if (ay >= n) {
            b->y += b->vy > 0 ? 1 : -1;
            ay -= n;
            side = b->y == TOP || b->y == BOTTOM;
            if (side) b->vy = -b->vy;
        }
        if (b->x == (p == P1 ? RIGHT_LINE : LEFT_LINE)) {
            if (p == P2 && f->mode == SOLO) {
                field_return(f);
                return (Event){EV_WALL, p};
            }
            int offset = b->y - f->paddle_y[p];
            if (offset < -HALF_HEIGHT || offset >= HALF_HEIGHT)
                return (Event){EV_MISS, p};
            f->at_paddle = 1;
            f->strike_steps = steps;
            f->strike_key = 0;
            return (Event){EV_NONE, p};
        }
        if (side) {
            b->symbol = field_symbol(b->symbol);
            event.type = EV_SIDE;
        }
    }
    return event;
}
