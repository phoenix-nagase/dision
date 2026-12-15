/* claude-sonnet-5-5, round 1 of 2: size differs: retail 284, built 288 (32 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BCF90;
extern void func_80088748();

void func_80088968(int a0, int a1, int a2)
{
    int i;
    int s2 = a1 + 0xC8000;
    int s0 = a2;
    s32 *p;

    for (i = 0; i < 2; i++) {
        func_80087584(a0, s2 + 0xC8000, s0);
        func_8008721C(a0 + 0xFF8F8000, s2, s0);
        func_8008721C(a0 + 0x708000, s2, s0);
        s0 += 0xFFA24000;
    }
    p = (s32 *)func_8007FDB4((s32 *)(D_800BCF90 + 0x36C4), 1, 5);
    if (p != 0) {
        p[0] = 0x61FFFF;
        p[1] = a0;
        p[2] = a1;
        p[3] = a2;
        p[4] = (s32)func_80088748;
    }
}
