#include "internal.h"

RawInput app_read_input(const App *app) {
    return app->selected == VERSUS ? versus_read_input() : solo_read_input();
}

void app_tick(App *app, Mode selected, int start, int back) {
    Field *f = &app->field;
    if (app->scene == RESULT && back) app->scene = TITLE;
    if (app->scene == TITLE) app->selected = selected;
    if (app->scene != PLAYING) {
        if (start && !back) {
            if (app->selected == VERSUS) versus_init();
            else solo_init();
            field_serve(f, app->selected, P1);
            app->scene = PLAYING;
        }
        return;
    }
    Event e = field_step(f);
    Action a = f->mode == VERSUS ? versus_update(e) : solo_update(e);
    if (a == FINISH) app->scene = RESULT;
    if (a == SERVE_P1 || a == SERVE_P2)
        field_serve(f, f->mode, a == SERVE_P1 ? P1 : P2);
}

void app_draw(const App *app) {
    display_clear();
    if (app->scene == TITLE) {
        draw_text(0, 4, "LETTERHOCKEY");
        draw_text(16, 20, app->selected == VERSUS ? "VS  2P" : "SOLO 1P");
        draw_text(4, 32, app->selected == VERSUS ? "2KYPD 2ENC" : "1KYPD 1ENC");
        draw_text(8, 48, "BTN3 START");
    } else if (app->selected == VERSUS) {
        versus_draw(&app->field, app->scene == RESULT);
    } else {
        solo_draw(&app->field, app->scene == RESULT);
    }
}
