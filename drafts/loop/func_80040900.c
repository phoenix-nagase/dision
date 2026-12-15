/* z-ai/glm-5.3-flash, round 1 of 4: 20 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern unsigned char D_800B1234[];
extern char D_800BCFBC[];
extern int *D_800BCFB8;

void func_80040900(int idx, int a1, int a2)
{
    unsigned char *p = &D_800B1234[idx * 4];

    if (p[2] != 0)
    {
        char *r;
        int n = *(int *)((char *)D_800BCFB8 + 0x10);

        r = D_800BCFBC + 0x1008 + n * 20;
        *(unsigned char *)(r + 0x5) = 0x83;
        *(unsigned char *)(r + 0x4) = 0;
        *(unsigned char *)(r + 0x6) = 0;
        *(short *)(r + 0x8) = a1 + 2;
        *(short *)(r + 0xA) = a2;
        *(unsigned char *)(r + 0xC) = p[0];
        *(unsigned char *)(r + 0xD) = p[1];
        *(short *)(r + 0x10) = p[2];
        *(short *)(r + 0x12) = p[3];
        *(int *)((char *)D_800BCFB8 + 0x10) = n + 1;
    }
}
