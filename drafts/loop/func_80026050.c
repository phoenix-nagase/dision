/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 112, built 116 (19 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"

extern char D_800BCE58[];
Unk800BCE60 *D_800BCE60;

void func_80026050(void)
{
    int *s = (int *)D_800BCE60;
    int x = s[1] ^ 1;
    int *p = (int *)D_800BCE58 + x * 1029;

    s[1] = x;
    s[2] = (int)(p + 3);
    s[3] = (int)(p + 2);
    s[4] = (int)(p + 4);
    s[5] = (int)(p + 5);
    ClearOTagR((u_long *)(p + 2), 3);
}
