#include "internal.h"

/* A担当。端子割り当てが確定するまでは拡張ポートを操作しない。 */
static Input board_sample(void) {
    /* TODO: ENCの差分とKYPDの現在値を取得する。 */
    Input raw = {0};
    return raw;
}

static void board_display_init(void) {
    /* TODO: LCD初期化 */
}

static void board_present(void) {
    /* TODO: pixels をLCDに転送し、転送時間を計測する。 */
}
