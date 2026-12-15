/* z-ai/glm-5.3-flash, round 3 of 6: 1 word(s) differ */
#include "common.h"

extern int *D_80112DF0;

typedef struct { int w[4]; } S_800E30A4;

void func_800E30A4(int idx)
{
    S_800E30A4 *src;
    S_800E30A4 *dst;
    S_800E30A4 *end;

    src = (S_800E30A4 *)*(int *)((char *)(D_80112DF0 + idx) + 0x2EC);
    dst = (S_800E30A4 *)*(int *)((char *)D_80112DF0 + 0x2F8);
    end = src + 0x48;
    do {
        *dst = *src;
        src++;
        dst++;
    } while (src != end);
}
