/* claude-sonnet-5-5, round 2 of 5: size differs: retail 784, built 808 (192 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern short D_800104AC[];
void func_8003B7B0();

void func_8005C680(s32 *arg0, u_long *arg1, void *arg2)
{
    u8 *a = (u8 *)arg0;
    u8 *b = (u8 *)arg2;
    u32 *p = (u32 *)(b + 0x14);
    int x = 0x40;
    int i = 0;
    int t = (arg0[2] * 28) >> 12;
    int q;
    int ang, ang2;
    int c, s, r;
    u8 *d, *e;
    int y;

    do {
        q = t / 10;
        func_8003B7B0(t - q * 10, x, 0x89, 1, p, *(short *)(a + 0x24));
        t = q;
        *p = (*p & 0xFF000000) | (*arg1 & 0xFFFFFF);
        *arg1 = (*arg1 & 0xFF000000) | ((u32)p & 0xFFFFFF);
        if (t == 0)
            break;
        x -= 10;
        i++;
        p += 5;
    } while (i < 4);

    x = 0x14;
    d = b + 0x7C;
    e = b + 0x64;
    b[4] = a[0x20];
    b[5] = a[0x21];
    b[6] = a[0x22];
    ang = (arg0[2] << 2) & 0x3FFF;
    d[4] = a[0x1C];
    e[4] = a[0x1C];
    c = D_800104AC[(ang - 0x600) & 0x3FFF];
    s = D_800104AC[((ang - 0x600) & 0x3FFF) + 0x1000];
    r = (c * 41) >> 16;
    *(short *)(e + 8) = r + x;
    *(short *)(d + 8) = x - r;
    r = -((s * 41) >> 16);
    *(short *)(e + 0xA) = r + 0x89;
    *(short *)(d + 0xA) = 0x89 - r;
    c = D_800104AC[ang];
    r = (c * 41) >> 16;
    *(short *)(e + 0xC) = r + x;
    *(short *)(d + 0xC) = x - r;
    s = D_800104AC[ang + 0x1000];
    r = -((s * 41) >> 16);
    *(short *)(e + 0xE) = r + 0x89;
    *(short *)(d + 0xE) = 0x89 - r;
    ang2 = (ang + 0x600) & 0x3FFF;
    d[5] = a[0x1D];
    e[5] = a[0x1D];
    c = D_800104AC[ang2];
    d[6] = a[0x1E];
    e[6] = a[0x1E];
    *(short *)(d + 0x10) = x;
    *(short *)(e + 0x10) = x;
    *(short *)(d + 0x12) = 0x89;
    *(short *)(e + 0x12) = 0x89;
    r = (c * 41) >> 16;
    *(short *)(e + 0x14) = r + x;
    *(short *)(d + 0x14) = x - r;
    s = D_800104AC[ang2 + 0x1000];
    r = -((s * 41) >> 16);
    *(short *)(e + 0x16) = r + 0x89;
    *(short *)(d + 0x16) = 0x89 - r;

    *(u32 *)b = (*(u32 *)b & 0xFF000000) | (*arg1 & 0xFFFFFF);
    *arg1 = (*arg1 & 0xFF000000) | ((u32)e & 0xFFFFFF);
}
