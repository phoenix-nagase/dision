/* claude-sonnet-5-5, round 1 of 2: 10 word(s) differ */
#include "common.h"
#include "ace3/functions.h"

extern u8 D_800C6D80[];

u8 func_800464B0(s32 a0) {
    u8 *base;
    u8 *p;
    u8 *q;
    u8 b;

    if (a0 == 0xFF) {
        return 0xFF;
    }
    base = D_800C6D80;
    p = base + a0 * 4;
    b = p[1];
    p[1] = 0xFF;
    if (b != 0xFF) {
        q = base + b * 4;
        if (q[2] == a0) {
            q[2] = 0xFF;
        } else if (q[3] == a0) {
            q[3] = 0xFF;
        }
    }
    return 0xFF;
}
