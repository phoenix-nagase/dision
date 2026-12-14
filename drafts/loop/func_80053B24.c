/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 56, built 60 (11 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"

extern int *D_800BCEFC;

void func_80053B24(int a, int b)
{
    int *p = D_800BCEFC;
    int *pa = p + a * 5;
    int *pb = p + b * 5;
    int t = pa[6];
    pa[6] = pb[6];
    pb[6] = t;
}
