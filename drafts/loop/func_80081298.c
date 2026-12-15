/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 116, built 120 (29 word(s) differ word by word) */
#include "common.h"

extern int *D_800BCE54;

void func_80081298(int a0, int a1, int a2)
{
    int flag;

    flag = a2;
    if (*D_800BCE54 & 0x100)
        flag = 1;
    func_8007ED9C(1, a0, a1);
    *(unsigned char *)(func_80080F70(a0, a1, flag) + 2) = flag;
}
