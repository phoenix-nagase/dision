/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: size differs: retail 252, built 256 (31 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

u8 D_800BCFD4;
s16 D_800BCFD6;

int func_80041698(void)
{
    if (*(int *)D_800BCE60 & 0x20000000) {
        return 0;
    }
    if (D_800BCFD4 == 1) goto case1;
    if (D_800BCFD4 < 2) return 0;
    if (D_800BCFD4 == 2) goto after;
    if (D_800BCFD4 == 3) goto case3;
    return 0;

case1:
    if (D_800BCFD6 == 0) {
        func_8002DB4C(0x3E);
    }
    D_800BCFD6 += 0x10;
    if (D_800BCFD6 < 0xC8) {
        return 0;
    }
    D_800BCFD4 = 2;
    D_800BCFD6 = 0xC8;
    *(int *)((char *)&D_800BCFD4 - 4) = 0;
    goto after;

case3:
    if (D_800BCFD6 == 0xC8) {
        func_8002DB4C(0x36);
    }
    D_800BCFD6 -= 0x20;
    if (D_800BCFD6 > 0) {
        return 0;
    }
    D_800BCFD6 = 0;
    D_800BCFD4 = 0;
    goto after;

after:
    return 0;
}
