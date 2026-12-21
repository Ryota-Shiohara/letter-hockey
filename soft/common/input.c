#include "internal.h"

/* raw.key は現在押されているキー。回転量は前回走査からの差分。 */
Input input_edges(const Input *raw, char held[2]) {
    Input out = *raw;
    for (int p = P1; p <= P2; ++p) {
        if (raw->key[p] == held[p]) out.key[p] = 0;
        held[p] = raw->key[p];
    }
    return out;
}
