/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 56, built 64 (12 word(s) differ word by word) */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern int *D_80112DF0;
extern int D_8010B06C[];

int func_800E44E0(int arg)
{
    unsigned char c = arg;
    int *p = D_80112DF0;
    return D_8010B06C[*(unsigned char *)(*(int *)((char *)p[c] + 0x2FC) + 0x113)];
}
