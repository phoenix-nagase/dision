/* claude-sonnet-5-5, round 2 of 2: 29 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern char D_800104AC[];
extern char D_80023610[];
extern int D_800B0AD0[];
extern int func_800346C0();
extern int func_80034360();
extern int func_8003563C();

int func_8003545C(int a0, int a1)
{
    int s0;
    int v;
    int t;
    int r;
    int *p;

    s0 = ((short)*(unsigned short *)(D_800104AC + ((*(int *)((char *)D_800BCE60 + 0x28) << 10) & 0x7C00)) >> 3) + 0x800;
    s0 = (s0 * 9) >> 8;
    v = func_800346C0(a0, a1, 0x35);
    p = D_800B0AD0;
    v = func_80034360(0x10, 0x1C, a0, v, p, s0);
    p += 2;
    v = func_80034360(0x2D, 0x1C, a0, v, p, s0);
    r = func_800346C0(a0, v, 0x35);
    t = *(int *)((char *)D_800BCE54 + 0xC);
    if (t >= 0x5B) {
        t = (t - 0x5A) << 2;
        if (t > 0x40)
            t = 0x40;
        r = func_8003563C(a0, r, 0x30, 0xD4, t << 8, D_80023610);
    }
    return r;
}
