#include "internal.h"

/* raw.key は現在押されているキー。回転量は前回走査からの差分。 */
Input input_edges(const RawInput *raw, char held[2]) {
    Input out = {0};
    for (int p = P1; p <= P2; ++p) {
        out.steps[p] = raw->steps[p];
        if (raw->key[p] != held[p]) out.key[p] = raw->key[p];
        held[p] = raw->key[p];
    }
    return out;
}
