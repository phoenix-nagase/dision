/* z-ai/glm-5.3-flash, round 5 of 7: size differs: retail 232, built 244 (59 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern int *D_800BCB98;

int *func_800278A8(int *src, int *out0)
{
    int *p = src;
    int *out = out0;
    int n = *D_800BCB98;
    int *q = D_800BCB98 + 1;
    int i = 0;
    int *dst;

    if (n > 0) {
        dst = out0 + 4;
        do {
            dst[-3] = 0x64808080;
            dst[-2] = q[0];
            dst[-1] = q[1];
            q += 2;
            dst[0] = 0x60006;
            *out = *p | 0x4000000;
            *p = (int)out & 0xFFFFFF;
            i++;
            dst += 5;
            out += 5;
        } while (i < n);
    }

    ((char *)out)[3] = 1;
    out[1] = 0xE1000015;
    *out = (*out & 0xFF000000) | (*p & 0xFFFFFF);
    *p = (*p & 0xFF000000) | ((int)out & 0xFFFFFF);
    *D_800BCB98 = 0;
    return out + 2;
}
