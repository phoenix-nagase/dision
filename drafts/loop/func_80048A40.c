/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 64, built 68 (10 word(s) differ word by word) */
#include "common.h"
#include "ace3/variables.h"

extern int func_80054DBC(void);
extern void *D_800BCEB4;

void func_80048A40(void)
{
    char *s0;

    s0 = (char *)D_800BCE60 + 0x3B8;
    s0[0xB] = func_80054DBC();
    *(unsigned short *)(s0 + 2) = *(unsigned short *)((char *)D_800BCEB4 + 0xC);
}
