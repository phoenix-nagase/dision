/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 32, built 36 (7 word(s) differ word by word) */
#include "common.h"

extern int D_801CEDFC;
extern int D_801CEDF8;

void setRC2wait(int a0)
{
    int v = *(volatile unsigned short *)0x1F801120;
    D_801CEDFC = a0;
    D_801CEDF8 = v;
}
