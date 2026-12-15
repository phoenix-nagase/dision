/* claude-sonnet-5-5, round 1 of 4: size differs: retail 584, built 580 (118 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void func_80089504(s32, s32, s32);
extern char *D_800BCF90;

void func_80081D4C(void *a0, void *a1)
{
    s32 *src = a0;
    s32 *v = a1;
    s32 x = src[0];
    s32 y = src[1];
    s32 z = src[2];
    int i;
    int vx, vy, vz, base;
    s32 *p;
    char *q;

    if (*(int *)D_800BCE54 & 0x100) {
        func_80089504(x, y, z);
        return;
    }
    p = (s32 *)func_8007FDB4((s32 *)(D_800BCF90 + 0x600), 3, 7);
    if (p) {
        p[0] = 0xFFFFF;
        p[1] = x;
        p[2] = y;
        p[3] = z;
        ((s16 *)p)[0xB] = 0;
        p[6] = 0x1900100;
    }
    p = (s32 *)func_8007FDB4((s32 *)(D_800BCF90 + 0x33C0), 1, 6);
    if (p) {
        p[0] = 0xC0000;
        p[1] = x;
        p[2] = y;
        p[3] = z;
        p[5] = 0x2BC0000;
    }
    i = 0;
    vy = -v[1] >> 12;
    vz = -v[2] >> 12;
    vx = -v[0] >> 12;
    base = (vx & 0x3F) + 0x258;
    while (i < 20) {
        s16 *h;
        int r, a3;
        q = (char *)func_8007FDB4((s32 *)(D_800BCF90 + 0x1098), 10, 7);
        if (!q)
            return;
        h = (s16 *)q;
        h[0] = 0;
        h[1] = i + 20;
        r = rand();
        a3 = (r >> 8) | (r << 7);
        h[8] = vx + (((a3 & 0xFF) - 0x80) << 1);
        h[9] = vy + ((((r >> 2) & 0x1FE)) - 0x120);
        h[10] = vz + ((((r >> 6) & 0xFF) - 0x80) << 1);
        ((s32 *)q)[1] = x + (((r & 0xFF) - 0x80) << 8);
        ((s32 *)q)[2] = y + ((((r >> 3) & 0xFF) - 0x80) << 8);
        ((s32 *)q)[3] = z + ((((r >> 6) & 0xFF) - 0x80) << 8);
        if (i < 6) {
            h[11] = 0x8A;
            h[12] = 0x1804;
            h[13] = base;
        } else {
            h[11] = 0x188;
            h[12] = 0;
            h[13] = (i >> 1) + 0x12;
        }
        i++;
    }
}
