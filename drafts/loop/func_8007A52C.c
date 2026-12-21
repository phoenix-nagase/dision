/* claude-sonnet-5-5, round 2 of 5: 17 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

int func_80079AE8(Unk8007A260_A *a);
void func_800799D4(Unk8007A260_A *a, int b, int c, s32 *d);

int func_8007A52C(Unk8007A260_A *a0, s32 *st, int n)
{
    int r = 0;
    int v;
    s32 *p;

    switch (st[0]) {
    case 0:
        st[7] = 0;
        st[0] = 1;
        if (n > 0) {
            st[8] = n;
        } else {
            st[8] = 0x1C2;
        }
        st[10] = func_80079AE8(a0);
        if (!(st[10] > 0x29FFF)) {
            st[10] = 0x2A000;
        }
    case 1:
        v = st[8] >> 1;
        p = st + 1;
        func_800799D4(a0, st[10], -(((st[7] - v) * 480) / v), p);
        st[1] = st[1] - (a0->fC[0] << 6);
        st[2] = st[2] - (a0->fC[1] << 6);
        st[3] = st[3] - (a0->fC[2] << 6);
        func_8007A060(a0, p, p);
        st[7] = st[7] + 1;
        if (st[7] < st[8]) {
            return r;
        }
        if (n > 0) {
            r = 1;
        } else {
            st[0] = 0;
        }
        return r;
    }
    return r;
}
