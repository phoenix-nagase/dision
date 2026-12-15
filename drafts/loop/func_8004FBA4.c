/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 96, built 100 (21 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern unsigned char D_800BCEC0[];

void func_8004FBA4(int i)
{
    unsigned char *p = D_800BCEC0 + i * 184;

    if (p[0x3E] == 0) {
        p[0x3E] = 1;
        p[0x63] = 0x1F;
    } else {
        if ((*(u32 *)p & 0x400000) == 0)
            p[0x3D] = 0xFF;
    }
}
