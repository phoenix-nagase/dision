/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 140, built 196 (49 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

/* Handwritten GTE helper: the cop2 instructions (ctc2/mtc2/dpcs/swc2) come
   from the project's GTE intrinsics; the surrounding code is plain C. */

int func_80093C90(u32 *t0, u32 *a1, int a2)
{
    u32 *a3 = a1;
    u32 *a0;
    int t1;
    u32 v0;
    u32 a2c;
    u32 a1c;

    if (a2 == 0) {
        return (int)a3;
    }

    t1 = 0x30;
    ctc2(t1, 21);
    t1 = 0;
    ctc2(t1, 22);
    ctc2(t1, 23);
    mtc2(0x6203135F, 6);
    v0 = 0x1000 - a2;
    mtc2(v0, 8);

    a0 = a3;
    a3 = a3 + 4;
    dpcs();
    a2c = 0xFF88FF60;
    a1c = 0x0F00140;
    v0 = *t0 | 0x3000000;
    *t0 = v0;
    v0 = ((u32)a0 << 8) >> 8;
    *t0 = v0;
    a0[2] = a2c;
    a0[3] = a1c;
    swc2(22, a0 + 1);
    return (int)a3;
}
