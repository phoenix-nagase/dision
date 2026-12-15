/* z-ai/glm-5.3-flash, round 3 of 6: 47 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BD080;

int func_8006AF58(int arg1, int arg2, int arg3)
{
    char *p;
    int *q;
    short *r;
    int idx, v, t0, bit;

    p = D_800BD080;
    idx = *(int *)(p + 0x154C);
    if (idx >= 8)
        return 0;

    q = (int *)(p + 0x33D0);
    v = *q;
    t0 = 0;
    if (v == -1) {
        do {
            q++;
            if (t0 >= 0x80)
                return 0;
            v = *q;
            t0 += 0x20;
        } while (v == -1);
        t0 -= 0x20;
    }

    bit = 0;
    if (v & 1) {
        do {
            bit++;
        } while (v & (1 << bit));
        bit--;
    }

    *q |= 1 << bit;

    p = D_800BD080;
    idx = *(int *)(p + 0x154C);
    r = (short *)(p + (idx << 4) + 0x1550);
    *(int *)(p + 0x154C) = idx + 1;
    r[0] = bit + t0;
    r[1] = 0;
    *(int *)(r + 2) = arg1;
    *(int *)(r + 4) = arg2;
    *(int *)(r + 6) = arg3;
}
