/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 152, built 156 (35 word(s) differ word by word) */
#include "common.h"

extern void *D_800BCE54;
extern void *D_800BCE5C;
extern int func_80083DFC(void *, void *);
extern void func_80083CA4(void *, int, int);
extern void func_80083C3C(void *, int, int);

void func_80089C40(int a0, void *a1)
{
    int bit;
    void *p;

    if (a0 & 7)
        return;

    bit = (a0 >> 3) & 1;

    if (*(int *)D_800BCE54 & 2)
    {
        p = (char *)a1 + 4;
        if (func_80083DFC(p, *(char **)D_800BCE5C + 8) > 0x7FFF)
            return;
        func_80083CA4(p, bit, 3);
    }
    else
    {
        func_80083C3C((char *)a1 + 4, bit, 3);
    }
}
