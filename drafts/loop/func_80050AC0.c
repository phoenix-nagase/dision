/* z-ai/glm-5.3-flash, round 2 of 5: 44 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern char D_800BCEC0[];
extern char D_800104AC[];

void func_80050AC0(int a0)
{
    char *p;
    int s0;

    p = D_800BCEC0 + a0 * 0xB8;
    p[0x3F] = p[0x1F];
    if (p[0x3D] == 2)
        return;
    s0 = p[0x1C];
    p[0x3D] = 2;
    if (s0 == 2) {
        *(int *)(p + 0x44) = 0;
        *(int *)(p + 0x48) = ((rand() & 0x1FF) - 0x100) << 7;
        *(int *)(p + 0x4C) = 0x1000000;
    } else if (s0 == 4) {
        s0 = (a0 & 0xF) << 10;
        *(int *)(p + 0x44) = *(short *)(D_800104AC + s0 * 2) << 7;
        *(int *)(p + 0x48) = ((rand() & 0x1FF) - 0x100) << 7;
        s0 += 0x1000;
        *(int *)(p + 0x4C) = *(short *)(D_800104AC + s0 * 2) << 7;
    }
}
