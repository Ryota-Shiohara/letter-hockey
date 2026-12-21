#include <assert.h>
#include <stdio.h>
#include "common/internal.h"
#include "solo/solo.h"

static void preview(App *app) {
    app_draw(app);
    for (int y = 0; y < HEIGHT; y += 2) {
        for (int x = 0; x < WIDTH; ++x)
            putchar(pixels[y][x] || pixels[y+1][x] ? '#' : ' ');
        putchar('\n');
    }
}

int main(int argc, char **argv) {
    App app = {0};
    app_draw(&app);
    app_tick(&app, SOLO, 1, 0);
    assert(app.scene == PLAYING);
    /* 初球は下壁で反射し y=46 で着弾。板を1クリック下げる。 */
    field_input(&app.field, &(Input){{1,0}, {0,0}});
    for (int i = 0; i < 20; ++i) app_tick(&app, VERSUS, 0, 0);
    assert(app.field.at_paddle && app.selected == SOLO);
    RawInput raw = app_read_input(&app);
    assert(raw.key[P1] == '0' && raw.key[P2] == 0);
    if (argc > 1) preview(&app);
    field_input(&app.field, &(Input){{0,0}, {app.field.ball.symbol,0}});
    app_tick(&app, SOLO, 0, 0);
    assert(solo_score() == 1 && app.field.receiver == P2);
    for (int i = 0; i < 90 && app.scene == PLAYING; ++i)
        app_tick(&app, SOLO, 0, 0);
    assert(app.scene == RESULT);
    app_tick(&app, VERSUS, 1, 0);
    assert(app.selected == SOLO && app.scene == PLAYING);
    assert(solo_score() == 0);
    for (int i = 0; i < 21; ++i) app_tick(&app, SOLO, 0, 0);
    app_tick(&app, VERSUS, 0, 1);
    assert(app.scene == TITLE);
    app_tick(&app, VERSUS, 1, 0);
    for (int i = 0; i < 105; ++i) app_tick(&app, SOLO, 0, 0);
    assert(app.scene == RESULT && app.selected == VERSUS);
    raw = app_read_input(&app);
    assert(raw.key[P2] == 'F' && raw.steps[P2] == -1);
    if (argc > 1) preview(&app);
    (void)argv;
    return 0;
}
