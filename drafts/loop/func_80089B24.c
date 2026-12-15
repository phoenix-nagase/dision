/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 144, built 148 (28 word(s) differ word by word) */
#include "common.h"

extern char D_800BCF90[];
extern int *D_800BCE54;
extern void func_80087C18();
extern int *func_8007FDB4();
extern void func_80089CD8();

void func_80089B24(void *a0, void *a1, void *a2)
{
    int *p;

    func_80087C18(a0);
    if (*(int *)D_800BCE54 & 2)
    {
        p = func_8007FDB4(D_800BCF90 + 0x36C4, 1, 5);
        if (p != 0)
        {
            p[0] = 0x15180000;
            p[1] = (int)a0;
            p[2] = (int)a1;
            p[3] = (int)a2;
            p[4] = (int)func_80089CD8;
        }
    }
}
