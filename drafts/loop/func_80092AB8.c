/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 76, built 84 (21 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern void *D_800BCF90;

void func_80092AB8(void)
{
    int *p;
    int i;
    int v;
    int w;

    p = (int *)D_800BCF90;
    for (i = 0; i < 3; i++) {
        v = p[0x423];
        w = p[0x180];
        p[0x423] = 0;
        p[0x180] = w & ~v;
        p++;
    }
    p = (int *)D_800BCF90;
    p[0xCF0] = 0;
    p[0xE59] = 0;
    p[0xECA] = 0;
}
