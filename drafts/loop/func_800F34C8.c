/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 44, built 48 (12 word(s) differ word by word) */
#include "common.h"

extern volatile int D_80112E00;

void func_800F34C8(char a0, short a1, short a2)
{
    *(volatile char *)(D_80112E00 + 0x290B) = a0;
    *(volatile short *)(D_80112E00 + 0x290C) = a1;
    *(volatile short *)(D_80112E00 + 0x290E) = a2;
}
