/* claude-sonnet-5-5, round 5 of 7: size differs: retail 744, built 836 (209 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"

extern u_long *D_800BCF90;

void func_80095CB8(Unk1F800000_962B8 *a0, Unk1F80001C *a1, int a2)
{
    u_long *t8;
    u_long *t3;
    u_long *rnd;
    int i;
    int n;
    s32 x, y, z;
    s32 sx, sy;
    s32 r;
    s32 depth;
    u_long *p;
    SVECTOR *v = &a1->f0;
    SVECTOR in;
    s32 *o = (s32 *)a1;
    u8 b;

    if (a2 <= 0) {
        return;
    }
    if (a2 > 0x100) {
        a2 = 0x100;
    }
    gte_SetRotMatrix((MATRIX *)((char *)D_800BCE54 + 0x2C));
    in.vx = 0;
    in.vy = 0;
    in.vz = 0x2000;
    gte_ldv0(&in);
    gte_mvmva(1, 0, 0, 3, 0);
    t8 = a0->f4;
    t3 = t8 + 2;
    *t8 = ((u32)t3 & 0xFFFFFF) | 0x01000000;
    t8[1] = 0xE1000220;
    rnd = D_800BCF90;
    b = *((u8 *)D_800BCE54->f268 + 0x13);
    gte_stMAC1(x);
    gte_stMAC2(y);
    gte_stMAC3(z);
    o[0x158 / 4] = -x;
    o[0x15C / 4] = -y;
    o[0x160 / 4] = -z;
    v->vx = ((-x) & 0x1FFF) - 0x1000;
    v->vy = ((-y) & 0x1FFF) - 0x1000;
    v->vz = ((-z) & 0x1FFF) - 0x1000;
    gte_SetRotMatrix((MATRIX *)((char *)D_800BCE54 + 0x4C));
    n = 0;
    for (i = 0; i < a2; i++) {
        r = *rnd++;
        gte_ldv0(v);
        gte_rtps();
        v->vx = ((u16)o[0x158 / 4] + r & 0x1FFF) - 0x1000;
        v->vy = ((u16)o[0x15C / 4] + (r >> 8) & 0x1FFF) - 0x1000;
        v->vz = ((u16)o[0x160 / 4] + (r >> 16) & 0x1FFF) - 0x1000;
        gte_stSXY2(sx);
        gte_stSZ3(depth);
        if (abs(sx >> 16) < 0x79 && abs((short)sx) < 0xA1) {
            depth = abs(depth - 0x2000);
            if (depth < 0x1001) {
                p = t3 + n * 2 + 1;
                n++;
                p[1] = sx;
                if (n >= 7) {
                    u_long *nx = t3 + 15;
                    *t3 = ((u32)nx & 0xFFFFFF) | 0x0E000000;
                    t3 = nx;
                    n = 0;
                }
                if ((i & 0xF) == 0) {
                    *(u8 *)p = 0;
                }
            }
        }
    }
    if (n != 0) {
        u_long *out = t3 + n * 2 + 1;
        a0->f4 = out;
        *t3 = (n << 25) | ((u32)out & 0xFFFFFF);
    } else if (t8 + 2 != t3) {
        a0->f4 = t3;
    }
}
