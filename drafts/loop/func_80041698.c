/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 252, built 272 (65 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

u8 D_800BCFD4;
s16 D_800BCFD6;

extern void func_8002DB4C(int);

int func_80041698(void)
{
    int v;

    if (*(int *)D_800BCE60 & 0x20000000) {
        return 0;
    }

    switch (D_800BCFD4) {
    case 1:
        if (D_800BCFD6 == 0) {
            func_8002DB4C(0x3E);
        }
        v = *(u16 *)&D_800BCFD6 + 0x10;
        *(u16 *)&D_800BCFD6 = v;
        if ((short)v < 0xC8) {
            return 0;
        }
        D_800BCFD4 = 2;
        D_800BCFD6 = 0xC8;
        *(u32 *)((char *)&D_800BCFD4 - 4) = 0;
        return 0;
    case 2:
        return 0;
    case 3:
        if (D_800BCFD6 == 0xC8) {
            func_8002DB4C(0x36);
        }
        v = *(u16 *)&D_800BCFD6 - 0x20;
        *(u16 *)&D_800BCFD6 = v;
        if ((short)v > 0) {
            return 0;
        }
        D_800BCFD6 = 0;
        D_800BCFD4 = 0;
        return 0;
    }
    return 0;
}
