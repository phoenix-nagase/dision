/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 120, built 152 (33 word(s) differ word by word) */
#include "common.h"
#include "ovl1/structs.h"

extern void *D_800DDA48;

int func_800D3CE8(void)
{
    char *p;

    p = *(char *volatile *)&D_800DDA48;
    p[0x34C] = 1;
    p = *(char *volatile *)&D_800DDA48;
    *(int *)(p + 0x28) = 1;
    p = *(char *volatile *)&D_800DDA48;
    p[0x348] = 0;
    p = *(char *volatile *)&D_800DDA48;
    p[0x34A] = 0;
    p = *(char *volatile *)&D_800DDA48;
    p[0x350] = 0;
    p = *(char *volatile *)&D_800DDA48;
    *(short *)(p + 0x30) = 0;
    p = *(char *volatile *)&D_800DDA48;
    p[0x34D] = 1;
    p = *(char *volatile *)&D_800DDA48;
    p[0x349] = 0;
    p = *(char *volatile *)&D_800DDA48;
    p[0x34B] = 0;
    p = *(char *volatile *)&D_800DDA48;
    p[0x351] = 0;
    p = *(char *volatile *)&D_800DDA48;
    *(short *)(p + 0x32) = 0;
    p = *(char *volatile *)&D_800DDA48;
    *(int *)(p + 0x354) = 0;
    return 1;
}
