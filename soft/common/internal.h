#ifndef LETTER_HOCKEY_INTERNAL_H
#define LETTER_HOCKEY_INTERNAL_H
#include "game.h"

enum { WIDTH = 96, HEIGHT = 64, TOP = 4, BOTTOM = 59,
       LEFT_LINE = 7, RIGHT_LINE = 88, HALF_HEIGHT = 12 };

typedef enum { TITLE, PLAYING, RESULT } Scene;
typedef struct {
    Field field;
    Scene scene;
    Mode selected;
} App;

void app_tick(App *app, Mode selected, int start, int back);
void app_draw(const App *app);
void display_clear(void);
extern unsigned char pixels[HEIGHT][WIDTH];
Input input_edges(const Input *raw, char held[2]);
#endif
