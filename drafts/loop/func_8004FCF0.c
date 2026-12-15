/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 72, built 80 (15 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern void *D_800BCEC0;

int func_8004FCF0(int idx)
{
    u8 *p = (u8 *)D_800BCEC0 + idx * 184;

    if (p[0x3E]) {
        p[0x61] = 9;
    } else {
        p[0x3E] = 1;
        p[0x63] = 0x19;
        p[0x61] = 9;
    }
    return 9;
}
