/* claude-sonnet-5-5, round 2 of 2: 1 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

char *D_800BCF90;

void func_8008812C(int a0, unsigned short *a1)
{
    int t;

    t = ((0x18 - a0) * 0xA00) / 12;
    if (t < 0x100) {
        a1[0] = a1[1];
    } else {
        D_800BCE54->f14 = func_80093C90(D_800BCE54->f10 + 2, D_800BCE54->f14, t);
        *(int *)(D_800BCF90 + 0x5C8) = 1;
    }
}
