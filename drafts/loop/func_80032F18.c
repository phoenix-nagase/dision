/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 36, built 44 (11 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"

extern int *D_800BCE50;
extern int *D_800BCE54;

void func_80032F18(int a0, int a1)
{
    int *p = D_800BCE54;
    D_800BCE50[0x1C] = a0;
    D_800BCE50[0x1D] = a1;
    *p |= 0x20000000;
}
