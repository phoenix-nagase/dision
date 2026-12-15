/* z-ai/glm-5.3-flash, round 2 of 5: 16 word(s) differ */
#include "common.h"

extern void *D_800BCE54;
extern void *D_800BCE5C;
int func_80083DFC();
void func_80083CA4();
void func_80083C3C();

void func_80089CD8(int a0, int a1)
{
    int x;

    if (a0 & 7)
        return;
    x = (a0 >> 3) & 1;
    if (*(int *)D_800BCE54 & 2)
    {
        int s1 = a1 + 4;
        if (func_80083DFC(s1, (int)D_800BCE5C + 8) > 0x7FFF)
            return;
        func_80083CA4(s1, x, 2);
    }
    else
    {
        func_80083C3C(a1 + 4, x, 2);
    }
}
