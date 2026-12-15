/* claude-sonnet-5-5, round 3 of 6: size differs: retail 552, built 532 (124 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char D_800104AC[];

u_long *func_8005EDC8(u_long *ot, u_long *p, char *r, int n)
{
    u8 *c;
    int c0, c1, c2;
    int s4;
    int k, i, j;
    unsigned short *tbl = (unsigned short *)D_800104AC;

    c = (u8 *)D_800BCE54->f244.f0 + 8;
    c0 = c[0] << 4;
    c1 = c[1] << 4;
    c2 = c[2] << 4;
    s4 = *(s32 *)((char *)D_800BCE60 + 0x28);
    for (k = 0; k < n; k++, r += 0xC) {
        int b, w, t, sn, t8, v, lo, hi;
        s16 *t3;

        b = *(s16 *)(r + 6);
        gte_ldtr(r[8] << 4, r[9] << 4, r[10] << 4);
        t = (s4 << *(s16 *)(r + 2)) + *(s16 *)(r + 4);
        sn = (s16)tbl[t & 0x3FFF] >> 3;
        gte_lddp(sn + 0x800);
        gte_intpl();
        t3 = *(s16 **)((char *)D_800BCE54 + 0x288);
        v = *(u16 *)r;
        t8 = b & 0x8000;
        lo = (v & 0xF) + 0x140;
        hi = ((s16)v >> 4) + 0x100;
        v = (hi << 16) | lo;
        gte_ldtr(c0, c1, c2);
        j = 0;
        i = 0;
        do {
            u_long *o;
            u32 col;
            gte_lddp(i);
            gte_dpcs();
            o = (u_long *)((char *)ot + (*t3 << 2));
            col = 0;
            p[0] = 0x05000000;
            p[4] = col | t8;
            p[1] = 0xA0000000;
            p[2] = v;
            p[3] = 0x10001;
            p[5] = 0x01000000;
            j++;
            i += 0x100;
            t3++;
            p[0] = (p[0] & 0xFF000000) | (*o & 0xFFFFFF);
            *o = (*o & 0xFF000000) | ((u32)p & 0xFFFFFF);
            p += 6;
        } while (j < 16);
    }
    return p;
}
