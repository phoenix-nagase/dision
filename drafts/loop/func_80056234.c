/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 88, built 84 (22 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern void *D_800BD020[2];

void func_80056234(char arg0, short arg1)
{
    int i;
    unsigned char *p;
    short *q;

    for (i = 0; i < 4; i++) {
        p = (unsigned char *)D_800BD020[0] + i;
        if (p[0x14] != 0xFF)
            continue;
        q = (short *)D_800BD020[0] + i;
        p[0x14] = arg0;
        q[6] = arg1;
        q[2] = 0;
        return;
    }
}
