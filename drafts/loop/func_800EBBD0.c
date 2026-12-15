/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 108, built 104 (22 word(s) differ word by word) */
#include "common.h"

extern char *D_80112DA8;
extern char *D_80112DC4;
extern char *D_800BCE48;
extern char *D_80112DF8;

void func_800EBBD0(void)
{
    char *bce;
    char *a0;

    if (*(int *)(D_80112DA8 + 0x14) != 0)
        return;

    bce = D_800BCE48;
    a0 = D_80112DC4;
    *(unsigned short *)(a0 + 0x86) = *(unsigned short *)(a0 + 0x86) + 1;

    if (*(unsigned char *)(bce + 0x10) == 0x8F)
        *(char *)(D_80112DF8 + 7) = 0x20;
    else
        *(char *)(D_80112DF8 + 7) = 1;
}
