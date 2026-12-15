/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 144, built 140 (27 word(s) differ word by word) */
#include "common.h"

extern void func_80087520();
extern int *func_8007FDB4(int, int, int);
extern void func_80089C40();
extern short D_800BCE54;
extern char D_800BCF90[];

void func_80089A94(int a0, int a1, int a2)
{
    int *p;
    func_80087520(a0, a1, a2);
    if (*(volatile short *)&D_800BCE54 & 2)
    {
        p = func_8007FDB4((int)&D_800BCF90[0x36C4], 1, 5);
        if (p != 0)
        {
            *(int *)p = 0x23280000;
            p[1] = a0;
            p[2] = a1;
            p[3] = a2;
            p[4] = (int)func_80089C40;
        }
    }
}
