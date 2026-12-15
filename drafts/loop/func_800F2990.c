/* z-ai/glm-5.3-flash, round 3 of 6: 7 word(s) differ */
#include "common.h"

extern int func_800DEE84(int);
extern int func_80027538(int);
extern char *volatile D_80112DC4;
extern int D_80112DB0;

void func_800F2990(void)
{
    int arg;

    if (func_800DEE84(1) == 0)
    {
        D_80112DC4[0x7C] = 3;
        D_80112DC4[0x7D] = 3;
        arg = D_80112DB0;
        *(short *)(D_80112DC4 + 0x1C6) = 6;
        func_80027538(arg);
    }
}
