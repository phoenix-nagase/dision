/* z-ai/glm-5.3-flash, round 1 of 4: 7 word(s) differ */
#include "common.h"

extern int D_80112DDC;

void func_800D911C(void)
{
    u8 *p;
    int t;
    int i;

    for (i = 0; i < 4; i++) {
        *(u8 *)(D_80112DDC + i + 0xEC) = 0x88;
        *(u8 *)(D_80112DDC + i + 0xF0) = 0x80;
        *(u8 *)(D_80112DDC + i + 0xF4) = 0x10;
        *(u8 *)(D_80112DDC + i + 0xF8) = 0xF0;
    }
    *(u8 *)(D_80112DDC + 0x11A) = 0xF0;
    *(u8 *)(D_80112DDC + 0x11B) = 0x6E;
    *(u8 *)(D_80112DDC + 0x11C) = 0;
    *(u8 *)(D_80112DDC + 0x11E) = 0xF0;
    *(u8 *)(D_80112DDC + 0x11F) = 0x6E;
    *(u8 *)(D_80112DDC + 0x120) = 0;
    p = (u8 *)D_80112DDC;
    p[0x121] = 0;
    p[0x11D] = 0;
    p = (u8 *)D_80112DDC;
    t = p[1];
    p[0xFC] = 0;
    p[1] = t + 1;
}
