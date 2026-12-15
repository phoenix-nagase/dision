/* claude-sonnet-5-5, round 7 of 7: size differs: retail 656, built 640 (156 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

u8 *func_8005A034(int *a0, u8 *a1, u32 *a2)
{
    int three = 3;
    int k = a0[3];
    int a = (k << 1) * three;
    int b = k * three;
    int c = k << 2;
    int x = 100;
    int u = c;
    int clut = 0;
    int t2 = 0;
    int t7, t6;
    volatile int base = 4;
    volatile int n;
    int i;
    int one = 1;
    short w = 0x20;
    short h = 0x100;
    int wh = w + h;
    int bb = b & 0xFF;
    int bn = bb + (~a & 0xFF);
    u32 m1 = 0xFFFFFF;
    u32 m2 = 0xFF000000;
    u8 *p;
    u8 *q = a1;
    u8 mode;

    if ((c & 0xFF) + (short)(0x118 - (k << three)) < 0x100) {
        n = 1;
        t7 = 0x118;
        t6 = 0x18 - (k << three);
    } else {
        n = 2;
        t7 = c + 0x100;
        t6 = ~c;
    }
    p = a1 + 7;
    for (i = 0; i < n; i++) {
        int y;
        if (i == one) {
            int v = base * a0[3];
            u = 0;
            x = v + 0x164;
            t7 = 0x18 - v;
            t6 = t7;
        }
        mode = ((u8 *)a0)[0x9F];
        if (mode == 0) {
            t2 = i ? 0x9C : 0x8C;
            clut = 0x4630;
        } else if (mode == one) {
            t2 = i ? 0x9E : 0x8E;
            clut = 0x46B0;
        }
        y = (short)x;
        *(u32 *)(p + 1) = (y << 16) | w;
        *(u32 *)(p + 5) = (clut << 16) | ((u & 0xFF) << 8) | bb;
        *(u32 *)(p + 9) = (y << 16) | wh;
        *(u32 *)(p + 0xD) = (t2 << 16) | ((u & 0xFF) << 8) | bn;
        *(u32 *)(p + 0x11) = ((y + (short)t7) << 16) | w;
        *(u32 *)(p + 0x15) = (((u & 0xFF) + (t6 & 0xFF)) << 8) | bb;
        p[-4] = 9;
        *(u32 *)(p - 3) = 0x808080;
        *(u32 *)(p + 9) = (y << 16) | wh;
        *(u32 *)(p + 0x19) = ((y + (short)t7) << 16) | wh;
        *(u32 *)(p + 0x1D) = (((u & 0xFF) + (t6 & 0xFF)) << 8) | bn;
        p[0] = 0x2C;
        p += 0x28;
        *(u32 *)q = (*(u32 *)q & m2) | (a2[3] & m1);
        a2[3] = (a2[3] & m2) | ((u32)q & m1);
        q += 0x28;
    }
    return q;
}
