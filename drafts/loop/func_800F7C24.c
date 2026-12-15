/* claude-sonnet-5-5, round 3 of 6: size differs: retail 640, built 644 (155 word(s) differ word by word) */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

extern Ovl2Cam *D_800BCE54;
extern void func_800AC788();

typedef struct { char b[8]; } Ovl2Tmp8;

typedef struct {
    Ovl2Tmp8 r;
} Ovl2Rect;

void func_800F7C24(int t)
{
    unsigned short buf[0x100];
    Ovl2Rect rc;
    int i, j;
    char *p = (char *)D_80112DC4;

    for (i = 0; i < (*(short *)(p + 0xDE) << 4); i++) {
        unsigned short *d = *(unsigned short **)(p + 0xD4);
        unsigned short *s = *(unsigned short **)(p + 0xD0);
        int a = d[i];
        int b = s[i];
        int r0 = a & 0x1F, r1 = (a << 16 >> 21) & 0x1F, r2 = (a << 16 >> 26) & 0x1F;
        int q0 = b & 0x1F, q1 = (b << 16 >> 21) & 0x1F, q2 = (b << 16 >> 26) & 0x1F;
        int c0 = r0 + (q0 - r0) * t / 100;
        int c1 = r1 + (q1 - r1) * t / 100;
        int c2 = r2 + (q2 - r2) * t / 100;
        buf[i] = c0 | (c1 << 5) | (c2 << 10);
    }

    rc.r = *(Ovl2Tmp8 *)((char *)D_80112DC4 + 0xD8);
    ((short *)&rc)[3] = 1;

    for (i = 0; i < *(short *)((char *)D_80112DC4 + 0xDE); i++) {
        int *s0 = (int *)D_800BCE54->f14;
        D_800BCE54->f14 = (int)s0 + 0x44;
        ((short *)&rc)[1] = *(unsigned short *)((char *)D_80112DC4 + 0xDA) + i;
        func_800AC788(s0, &rc);
        for (j = 0; j < 8; j++)
            s0[4 + j] = ((int *)buf)[i * 8 + j];
        *(unsigned *)s0 = (*(unsigned *)s0 & 0xFF000000) | (*(unsigned *)D_800BCE54->f10 & 0xFFFFFF);
        *(unsigned *)D_800BCE54->f10 = (*(unsigned *)D_800BCE54->f10 & 0xFF000000) | ((unsigned)s0 & 0xFFFFFF);
    }
}
