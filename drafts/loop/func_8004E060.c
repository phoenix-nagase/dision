/* z-ai/glm-5.3-flash, round 5 of 7: size differs: retail 156, built 164 (41 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern unsigned char D_800B1FC4[];
extern int D_800BCEA8;
extern char *D_800BCEF8;
extern char *D_800BCEC0;

void func_8004E060(void)
{
    unsigned char *p;
    unsigned char *a0;
    int i;
    int c;
    int t;
    int v;

    p = D_800B1FC4 + D_800BCEA8 * 4;
    for (i = 0; i < 2; i++) {
        c = p[i + 2];
        if (c == 0) {
            continue;
        }
        v = c * 184;
        t = *(unsigned char *)(D_800BCEF8 + c * 64 + 0x30);
        a0 = (unsigned char *)D_800BCEC0 + v;
        a0[0x1D] = 0;
        a0[0x1E] = 0;
        *(int *)(a0 + 0x38) = 0;
        a0[0x3D] = 0xFF;
        a0[0x3C] = 0xFF;
        *(int *)(a0 + 0x00) |= 0x200000;
        a0[0x1C] = t;
    }
}
