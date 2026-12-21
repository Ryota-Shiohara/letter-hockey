#ifndef LETTER_HOCKEY_GAME_H
#define LETTER_HOCKEY_GAME_H

typedef enum { P1 = 0, P2 = 1 } Player;
typedef enum { VERSUS, SOLO } Mode;
typedef enum { EV_NONE, EV_SIDE, EV_WALL, EV_HIT, EV_MISS } EventType;
typedef enum { CONTINUE_PLAY, SERVE_P1, SERVE_P2, FINISH } Action;

typedef struct {
    int steps[2];      /* P1, P2 の回転量。下が正 */
    char key[2];       /* 新規押下のASCII文字。押下なしは '\0' */
} Input;

typedef struct {
    int x, y, vx, vy;
    char symbol;
} Ball;

typedef struct {
    Mode mode;
    Ball ball;
    int paddle_y[2];
    Player receiver;
    int at_paddle;     /* 着弾してキー受付中なら1 */
    char strike_key;    /* 受付中の最初の押下。未入力は '\0' */
    int strike_steps;   /* 受け手の1更新分の回転差分。着弾時に固定 */
} Field;

typedef struct {
    EventType type;
    Player player;     /* EV_HIT, EV_MISS のときだけ参照 */
} Event;

/* A が実装。入力は0回以上、移動は1更新につき1回 */
void field_serve(Field *f, Mode mode, Player receiver);
void field_input(Field *f, const Input *in);
Event field_step(Field *f);
void draw_field(const Field *f);
void draw_text(int x, int y, const char *text);
void draw_number(int x, int y, int value);

/* B が実装 */
void versus_init(void);
Action versus_update(Event event);
void versus_draw(const Field *f, int finished);

/* C が実装 */
void solo_init(void);
Action solo_update(Event event);
void solo_draw(const Field *f, int finished);
#endif
