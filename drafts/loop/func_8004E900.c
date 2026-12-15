/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 76, built 80 (19 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern char D_800BCEFC[];
extern int D_800BCE5C[];

void func_8004E900(int idx)
{
    int *p = (int *)&D_800BCEFC[idx * 40];
    int *w = &D_800BCE5C[idx];

    if (*(unsigned char *)(p[2] + 2) != 0xFF) {
        *w = *w | 0x10000;
    }
}
