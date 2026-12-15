/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 200, built 228 (55 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

void func_80094F50(u8 *a0, int a1)
{
    int t;

    gte_ldrgb(a0);
    if (a1 > -0xA0E8) {
        t = (-0x80E8 - a1) >> 1;
    } else {
        t = 0x1000 - ((-0xA0E8 - a1) >> 3);
    }
    gte_SetIR0(t);

    t = a0[0] - 0x60;
    if (t < 0) gte_SetFC1(0); else gte_SetFC1(t << 4);
    t = a0[1] - 0x60;
    if (t < 0) gte_SetFC2(0); else gte_SetFC2(t << 4);
    t = a0[2] - 0x20;
    if (t < 0) gte_SetFC3(0); else gte_SetFC3(t << 4);

    gte_dpcs();
    gte_stmac1(a0);
}
