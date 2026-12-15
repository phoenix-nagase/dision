/* z-ai/glm-5.3-flash, round 3 of 6: 11 word(s) differ */
#include "common.h"

extern unsigned char D_800C6D80[];

int func_800464B0(int a0) {
    unsigned char v = 0xFF;
    unsigned char *base = D_800C6D80;
    unsigned char b;
    unsigned char *q;

    if (a0 == v) {
        return v;
    }
    b = base[a0 * 4 + 1];
    base[a0 * 4 + 1] = v;
    if (b != v) {
        q = &base[b * 4];
        if (q[2] == a0) {
            q[2] = v;
        } else if (q[3] == a0) {
            q[3] = v;
        }
    }
    return v;
}
