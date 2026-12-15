/* claude-sonnet-5-5, round 2 of 5: size differs: retail 796, built 716 (198 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern u8 *D_800BD054;

u8 *func_800598BC(u8 *base, u8 *p, u32 *ot)
{
    u8 *s;
    u8 *rec;
    int d, w, i, q, t2, t4, t6, t5, t3, v1, a1, sel;
    u32 col;
    u8 *t0;
    s = D_800BD054;
    rec = base + (s[0x9F] * 35 + s[0x10] * 7) * 2;
    d = *(s16 *)(rec + 0x16) - *(s16 *)(rec + 0x14);
    d = d - 1;
    w = (*(int *)(base + 0xC) << 7) / d;
    t4 = 0;
    t6 = 0;
    sel = base[0x9F] ^ 1;
    if ((short)w > 0x80)
        w = 0x80;
    i = 0;
    if ((w << 16) < 0)
        w = 0;
    w = (short)w;
    col = ((w << 16) | (w << 8) | w) | 0x66000000;
    t0 = p + 4;
    do {
        q = i / 4;
        t2 = 0x2E;
        if (q != 3) {
            t2 = 0x46;
            if (q == 4)
                t2 = 0x18;
        }
        if (sel == 0) {
            t6 = 0xBC;
            if (i < 0x10)
                t6 = 0xAC;
            if (base[0xA2 + i])
                t4 = 0x4670;
            else
                t4 = 0x4630;
        } else if (sel == 1) {
            t6 = 0xBE;
            if (i < 0x10)
                t6 = 0xAE;
            if (base[0xB6 + i])
                t4 = 0x46F0;
            else
                t4 = 0x46B0;
        }
        q = i / 4;
        t5 = (i - q * 4) * 0x40;
        t3 = 0x20 | t5;
        if (q == 3) {
            v1 = 100 + 0xD2;
            a1 = 0xD2;
        } else if (q == 4) {
            v1 = 100 | 0x100;
            a1 = 0;
        } else {
            a1 = t2 * (i / 4);
            v1 = 100 + a1;
        }
        i++;
        ((u32 *)t0)[1] = (v1 << 16) | (short)t3;
        ((u32 *)t0)[0] = col;
        ((u32 *)t0)[2] = (t4 << 16) | ((a1 & 0xFF) << 8) | (t5 & 0xFF);
        ((u32 *)t0)[3] = (t2 << 16) | 0x40;
        t0[3] |= 2;
        t0 += 0x14;
        *(u32 *)p = ot[2] | 0x4000000;
        ot[2] = (u32)p & 0xFFFFFF;
        p += 0x14;
        t0[-1] = 1;
        *(u32 *)t0 = t6 | 0xE1000200;
        t0 += 8;
        *(u32 *)p = (*(u32 *)p & 0xFF000000) | (ot[2] & 0xFFFFFF);
        ot[2] = (ot[2] & 0xFF000000) | ((u32)p & 0xFFFFFF);
        p += 8;
    } while (i < 0x14);
    return p;
}
