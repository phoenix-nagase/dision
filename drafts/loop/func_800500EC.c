/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 72, built 76 (15 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern char D_800BCEC0[];

void func_800500EC(int idx)
{
    unsigned char *p = (unsigned char *)D_800BCEC0 + idx * 184;
    if (p[0x3E] == 0) {
        p[0x63] = 0x1B;
        p[0x61] = 9;
        p[0x3E] = 1;
    }
}
