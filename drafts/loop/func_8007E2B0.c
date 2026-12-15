/* claude-sonnet-5-5, round 1 of 4: size differs: retail 640, built 668 (151 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int *func_8007DF28(int);

void func_8007E2B0(int op, void *a1, int a2, int a3, int a4)
{
    int *p;
    int *s0 = (int *)a3;
    int *s1 = (int *)a2;
    unsigned w;

    switch (op) {
    case 0:
        p = func_8007DF28(6);
        p[5] = a4;
        w = p[0];
        w = (w & ~0xF) | 6;
        w = (w & ~0x70) | 0x20;
        w = w & ~0x180;
        w &= 0xFFFF01FF;
        w |= ((int)a1 & 0x7F) << 9;
        p[0] = w;
        ((short *)p)[1] = s0[0] >> 6;
        ((short *)p)[2] = s0[1] >> 6;
        ((short *)p)[3] = s0[2] >> 6;
        p[2] = ((s1[0] >> 12) << 12) | (((unsigned short *)s1)[8] >> 2 & 0xFFF);
        p[3] = ((s1[1] >> 12) << 12) | (((unsigned short *)s1)[9] >> 2 & 0xFFF);
        p[4] = ((s1[2] >> 12) << 12) | (((unsigned short *)s1)[10] >> 2 & 0xFFF);
        break;
    case 1:
        p = func_8007DF28(1);
        w = p[0];
        w = (w & ~0xF) | 1;
        w = (w & ~0x70) | 0x20;
        w = (w & ~0x180) | 0x80;
        w &= 0xFFFF01FF;
        w |= ((int)a1 & 0x7F) << 9;
        p[0] = w;
        break;
    case 2:
        p = func_8007DF28(4);
        w = p[0];
        w = (w & ~0xF) | 4;
        w = (w & ~0x70) | 0x20;
        w = (w & ~0x180) | 0x100;
        w &= 0xFFFF01FF;
        w |= ((int)a1 & 0x7F) << 9;
        p[0] = w;
        ((short *)p)[1] = (short)a2;
        p[1] = ((s0[0] >> 12) << 12) | (((unsigned short *)s0)[8] >> 2 & 0xFFF);
        p[2] = ((s0[1] >> 12) << 12) | (((unsigned short *)s0)[9] >> 2 & 0xFFF);
        p[3] = ((s0[2] >> 12) << 12) | (((unsigned short *)s0)[10] >> 2 & 0xFFF);
        break;
    case 3:
        p = func_8007DF28(1);
        w = p[0];
        w = (w & ~0xF) | 1;
        w = (w & ~0x70) | 0x1A0;
        w &= 0xFFFF01FF;
        w |= ((int)a1 & 0x7F) << 9;
        p[0] = w;
        break;
    }
}
