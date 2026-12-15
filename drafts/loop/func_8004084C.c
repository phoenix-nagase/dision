/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 180, built 184 (36 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern unsigned char D_800B10DC[];
extern char *D_800BCFB8;
extern char D_800BCFBC[];

void func_8004084C(int idx, short a1, short a2)
{
    volatile unsigned char *p = D_800B10DC + idx * 4;

    if (p[2] != 0) {
        int n = *(volatile int *)(D_800BCFB8 + 0x10);
        char *v = D_800BCFBC + n * 20 + 0x1008;

        v[4] = 0;
        v[5] = 0x83;
        v[6] = 0;
        *(short *)(v + 0xA) = a2;
        *(short *)(v + 0x8) = a1 - p[2] - 2;
        v[0xC] = p[0];
        v[0xD] = p[1];
        *(short *)(v + 0x10) = p[2];
        *(short *)(v + 0x12) = p[3];
        *(volatile int *)(D_800BCFB8 + 0x10) = n + 1;
    }
}
