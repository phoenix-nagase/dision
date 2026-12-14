/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 56, built 64 (14 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern unsigned char D_800BCE99;
extern short D_800C6570[];

void func_8002F294(short a0, unsigned char a1)
{
    short *p = &D_800C6570[D_800BCE99];
    p[1] = a0;
    *(unsigned char *)p = a1;
    D_800BCE99 = (D_800BCE99 + 1) & 0x1F;
}
