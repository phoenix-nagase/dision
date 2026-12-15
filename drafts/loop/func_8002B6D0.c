/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 72, built 88 (22 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int *D_800BCBB4;

void func_8002B6D0(void)
{
    int **pp;
    int *p;
    u8 *dst;
    int step;
    int i;

    pp = (int **)D_800BCBB4;
    p = *pp;
    dst = (u8 *)p[4];
    if (p[3] > 0) {
        step = p[0] * 4;
        for (i = 0; i < (*pp)[3]; i++) {
            *dst = 0;
            dst += step;
        }
    }
}
