/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 188, built 156 (39 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern volatile char D_800BCE48[];
extern volatile char D_800BCBE0[];

void func_800369C8(void)
{
    int t;

    t = *(volatile int *)D_800BCE48;
    D_800BCE48[0x10] = 0;
    *(volatile int *)D_800BCE48 = t | 8;

    D_800BCE48[0x11] = 0xC;
    D_800BCE48[0x12] = 0;

    *(volatile int *)(D_800BCBE0 + 0x10) = (int)0xF8000000;
    *(volatile int *)(D_800BCBE0 + 0x14) = 0xA00000;
    *(volatile int *)(D_800BCBE0 + 0x1C) = 0xC7;
    *(volatile int *)(D_800BCBE0 + 0x20) = 4;
    D_800BCBE0[0x28] = 0;
    *(volatile int *)(D_800BCBE0 + 0x38) = 0;
    *(volatile int *)(D_800BCBE0 + 0xC) = 0;
    *(volatile int *)(D_800BCBE0 + 0x18) = 0;
    *(volatile int *)(D_800BCBE0 + 0x24) = 0;
    *(volatile int *)(D_800BCBE0 + 0x34) = 0x2C3B2;
    *(volatile short *)(D_800BCBE0 + 0x32) = 0;
    D_800BCBE0[0x29] = 0xFF;
    D_800BCBE0[0x2A] = 0;
    D_800BCBE0[0x2C] = 0;
    D_800BCBE0[0x2D] = 0x83;
    D_800BCBE0[0x2E] = 0;
    *(volatile short *)(D_800BCBE0 + 0x30) = 0;
}
