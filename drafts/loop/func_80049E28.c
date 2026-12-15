/* z-ai/glm-5.3-flash, round 2 of 5: 10 word(s) differ */
#include "common.h"
#include "ace3/variables.h"

extern char D_800BCEC0[];
extern int func_80044034(void);

void func_80049E28(int a0)
{
    unsigned char *p = (unsigned char *)D_800BCEC0 + a0 * 184;

    switch (p[0x64]) {
    case 0:
        if (func_80044034() == 0)
            p[0x64] = 1;
        break;
    case 1:
        break;
    case 2:
        p[0x63] = 0xFF;
        break;
    default:
        p[0x64] = 0;
        break;
    }
}
