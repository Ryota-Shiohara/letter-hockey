#ifndef LETTER_HOCKEY_DEVICES_H
#define LETTER_HOCKEY_DEVICES_H

#include "game.h"

/* A: IDは種類ごとに0から付ける。未接続は0を返す。 */
char keypad_read(int device_id);     /* 現在のASCII文字、離していれば0 */
int rotary_enc_read(int device_id);  /* 初回0、以降は差分。時計回りが正、読取間隔は128クリック未満 */

/* Inputと異なり、押しっぱなしのキーも毎回返す。 */
typedef struct {
    int steps[2];
    char key[2];
} RawInput;

RawInput versus_read_input(void);  /* B */
RawInput solo_read_input(void);    /* C */

#endif
