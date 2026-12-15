/* z-ai/glm-5.3-flash, round 6 of 7: 8 word(s) differ */
#include "common.h"

extern void func_80087520(void);
extern int *func_8007FDB4(char *, int, int);
extern void func_80089CD8(void);
extern int *D_800BCE54[2];
extern char *D_800BCF90[2];

void func_80089A04(void *a0, void *a1, void *a2)
{
    int *p;

    func_80087520();
    if (((int)*D_800BCE54) & 2)
    {
        p = func_8007FDB4(D_800BCF90[0] + 0x36C4, 1, 5);
        if (p)
        {
            p[0] = 0x03840000;
            p[1] = (int)a0;
            p[2] = (int)a1;
            p[3] = (int)a2;
            p[4] = (int)func_80089CD8;
        }
    }
}
