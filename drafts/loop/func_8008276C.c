/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 116, built 120 (30 word(s) differ word by word) */
#include "common.h"

extern int *D_800BCE54;
extern void *func_8007ECE8(int a0, void *a1);
extern void func_80082594(void *a0, void *a1);

void func_8008276C(void *arg0, void *arg1)
{
    void *s0 = arg0;
    void *s1 = arg1;
    int *p;

    if (*(int *)D_800BCE54 & 0x100)
        return;

    p = (int *)func_8007ECE8(2, s0);
    *p = (*p & ~0xF00) | ((int)s1 & 0xF) << 8;
    func_80082594(s0, s1);
}
