/* z-ai/glm-5.3-flash, round 3 of 6: 6 word(s) differ */
#include "common.h"

extern struct S_800BCF90 { int pad[0x395]; short f394C; short f394E; } *D_800BCF90;

void func_8007F9CC(short a0, short a1)
{
    D_800BCF90->pad[0x394] = 1;
    D_800BCF90->f394C = a0;
    D_800BCF90->f394E = a1;
}
