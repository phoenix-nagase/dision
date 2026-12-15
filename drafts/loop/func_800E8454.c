/* z-ai/glm-5.3-flash, round 1 of 4: 2 word(s) differ */
#include "common.h"

extern char *D_80112DF8;
extern char *D_80112DC0;

void func_800E8454(void)
{
    char *p;

    if (func_800E267C(*(unsigned char *)(D_80112DF8 + 4)) == 1) {
        func_800DEDF0(1, 0xC01);
        func_800DECA8(1, 0);
        p = *(char **)D_80112DC0;
        p[0x5C] = 0x31;
        (*(unsigned char *)(D_80112DF8 + 1))++;
    } else {
        *(char *)D_80112DF8 = 7;
    }
}
