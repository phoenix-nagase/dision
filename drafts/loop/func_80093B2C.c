/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 152, built 116 (38 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

int func_80093B2C(u32 *a0, u32 *a1, u32 *a2, int a3)
{
    int t;

    if (a3 == 0)
        return (int)a1;

    t = 1;
    if (a3 < 0) {
        a3 = -a3;
        t = 2;
    }

    a3 = 0x1000 - a3;

    *a1 = *a0 | 0x4000000;
    *a0 = (u32)((u32)a1 & 0xFFFFFF);

    *(u32 *)(a1 + 1) = 0xE1000200 | ((t & 3) << 5);

    *(a1 + 3) = a2[0];
    *(a1 + 4) = a2[1];
    *(a1 + 2) = 0; /* swc2 $22 in target (handwritten) */

    return (int)(a1 + 5);
}
