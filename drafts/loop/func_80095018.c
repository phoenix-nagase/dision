/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 92, built 148 (37 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

void func_80095018(u_long *a0, int a1, int a2)
{
    if (a2 <= 0) {
        return;
    }
    if (a2 < 0x1000) {
        *a0 = a1;
        return;
    }
    gte_SetCT21((a1 & 0xFF) << 4);
    a1 = a1 >> 8;
    gte_SetCT22((a1 & 0xFF) << 4);
    gte_SetCT23(((a1 >> 4) & 0xFF) << 4);
    gte_ldTRX6(*(s16 *)a0);
    gte_ldFLAG(a2);
    gte_dpcs();
    gte_stCT22(a0);
}
