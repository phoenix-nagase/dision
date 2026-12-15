/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 144, built 140 (27 word(s) differ word by word) */
#include "common.h"

extern int D_800BCE54[];
extern char D_800BCF90[];
extern long func_800877FC();
extern long func_8007FDB4();
extern void func_80089C40();

void func_80089974(int a0, int a1, int a2)
{
    int *p;

    func_800877FC(a0);
    if (D_800BCE54[0] & 2)
    {
        p = (int *)func_8007FDB4((int)(D_800BCF90 + 0x36C4), 1, 5);
        if (p != 0)
        {
            p[0] = 0x3840000;
            p[1] = a0;
            p[2] = a1;
            p[3] = a2;
            p[4] = (int)func_80089C40;
        }
    }
}
