/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 112, built 116 (25 word(s) differ word by word) */
#include "common.h"
#include "ace3/variables.h"

extern int *D_800BCF18;
extern char *D_800BCF0C;
extern int D_800C6FD0[];

void func_8004C2C8(int idx)
{
    D_800BCF18[idx] |= 1;
    D_800C6FD0[D_800BCF0C[idx * 5 + 2]] |= 0x200000;
    D_800C6FD0[D_800BCF0C[idx * 5 + 3]] |= 0x400000;
}
