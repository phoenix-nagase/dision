#include "common.h"
#include "ovl2/structs.h"
extern short *D_80112DB0;
typedef struct { short f0, f2; unsigned short f4, f6; unsigned short f8, fA, fC, fE; } R10;
void func_800ED190(void)
{
    Unk80112DB0 *g = (Unk80112DB0 *)D_80112DB0;
    R10 *r = g->f14;
    char *d;
    char *p;
    int i, flag, v;
    int off;
    g->f14 = r + 1;
    d = (char *)g + (r->f0 << 5) + 0x1450;
    *(unsigned short *)(d + 0x18) = r->f8;
    *(unsigned short *)(d + 0x1A) = r->fA;
    *(unsigned short *)(d + 0x1C) = r->fC;
    *(unsigned short *)(d + 0x1E) = r->fE;
    if (r->f2 == -1) {
        flag = 0;
        v = flag;
    } else {
        flag = 1;
        v = 0;
        if ((unsigned short)r->f2 < 4)
            v = r->f2;
    }
    off = 0xF4C;
    i = 0;
    do {
        p = (char *)D_80112DB0 + off + r->f0 * 0x28;
        p[3] = 9;
        p[7] = 0x2C;
        if (flag)
            p[7] = 0x2E;
        else
            p[7] = 0x2C;
        p[4] = ((u8 *)r)[4];
        p[5] = ((u8 *)r)[5];
        *(short *)(p + 0x16) = ((v & 3) << 5) | 0x11D;
        *(short *)(p + 0xE) = 0;
        p[6] = ((u8 *)r)[6];
        off += 0x280;
    } while (++i < 2);
}
