/* claude-sonnet-5-5, round 1 of 2: 10 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern u8 D_800B0BD0[];

void func_80036130(void) {
    u8 *p;
    u8 *t;

    ((u8 *)D_800BCE60)[0x3A6]++;

    p = (u8 *)D_800BCE60;
    p[0x3A6] = p[0x3A6] % 37;

    p = (u8 *)D_800BCE60;
    t = D_800B0BD0 + p[0x3A6] * 4;
    *(s16 *)(p + 0x38C) = t[2];
    *(s16 *)(p + 0x38E) = t[3];
}
