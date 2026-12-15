/* claude-sonnet-5-5, round 3 of 6: size differs: retail 700, built 684 (173 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int D_800BCE14;
extern short D_800104AC[];

int func_80074BA8(char *a, char *b, short *c, char *d)
{
    int st;
    int t0, s0, idx, p, q, n, v, x, y, z, r;

    c[0] = 0;
    c[1] = 0;
    c[2] = 0;
    c[3] = 0x800;
    c[4] = 0;
    c[5] = 0;
    *(int *)(c + 6) = 0;

    st = *(int *)(b + 8);
    switch (st) {
    case 1:
        n = *(int *)(b + 0xC) + 1;
        *(int *)(b + 0xC) = n;
        if (n >= 0x1F) {
            *(int *)(b + 0xC) = 0;
            *(int *)(b + 8) = 2;
        }
        break;
    case 0:
        t0 = 0xFFD26000;
        if (D_800BCE14 == 0)
            t0 = 0xFFCC2000;
        s0 = *(short *)(d + 0x12);
        idx = s0 & 0x3FFF;
        p = (short)D_800104AC[idx] >> 2;
        q = (short)D_800104AC[idx + 0x1000] >> 2;
        *(int *)(a + 8) = p * -0x780 + *(int *)d;
        *(int *)(a + 0xC) = t0 + *(int *)(d + 4);
        *(int *)(a + 0x10) = q * -0x780 + *(int *)(d + 8);
        r = rsin(-0x13E);
        *(int *)(a + 0x3C) = (short)(-r) << 4;
        *(short *)(a + 0x18) = -0x111;
        *(int *)(a + 0x38) = p << 4;
        *(int *)(a + 0x40) = q << 4;
        *(short *)(a + 0x1A) = s0;
        *(short *)(a + 0x1C) = 0;
        *(int *)(b + 0x48) = 0x10000;
        *(int *)(b + 0xC) = 0;
        *(int *)(b + 8) = 1;
        break;
    case 2:
        n = *(int *)(b + 0xC);
        if (n < 0x4C)
            v = (n << 12) / 0x4C;
        else
            v = 0x1000;
        x = (rsin((v >> 1) + 0x400) >> 1) + 0x800;
        y = -(x * 182) / 4096;
        z = -(x * 409) / 4096;
        r = rsin(y - 0x88);
        *(short *)(a + 0x18) = z + 0x88;
        *(int *)(a + 0x3C) = (-r * 0x10000) >> 12;
        n = *(int *)(b + 0xC);
        if (n >= 0x79)
            return 1;
        if (*(int *)(b + 0x10) & 9)
            return 1;
        *(int *)(b + 0xC) = n + 1;
        break;
    }
    func_80031BB4((VECTOR *)(a + 0x38), (SVECTOR *)(b + 0x40));
    func_8006EE38((Unk8007599C_A *)a, (Unk8007599C_B *)b);
    return 0;
}
