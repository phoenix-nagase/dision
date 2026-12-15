/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 100, built 112 (24 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern u8 *D_800BCEC0;
extern int **D_800BCE5C;

int func_8004FD38(int idx)
{
    u8 *p = D_800BCEC0 + idx * 184;
    int *q = D_800BCE5C[idx];

    if (p[0x3E] == 0)
    {
        p[0x3E] = 1;
        q[3] = q[3] - 0x01000000;
        p[0x63] = 0x1A;
    }
    p[0x61] = 9;
    return 9;
}
