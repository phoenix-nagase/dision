/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 236, built 224 (50 word(s) differ word by word) */
#include "common.h"

extern int func_80084318(int, int, int, int);

int func_80084474(int a0, int a1, int a2)
{
    int a3;
    int v0;
    int t;

    if (a2 == 0)
        return a1;

    a3 = 1;
    if (a2 < 0)
    {
        a3 = 2;
        a2 = -a2;
    }

    *(u32 *)a1 = ((u32)(a1 + 0x10) & 0xFFFFFF) | 0x03000000;
    *(u32 *)(a1 + 4) = ((a3 << 5) & 0xFFFF) | 0xE1000218;
    *(u32 *)(a1 + 8) = 0xE20C4318;
    *(u32 *)(a1 + 12) = 0;

    t = 0x66838383;   /* mtc2 t0, $6 (handwritten) */
    v0 = 0x1000 - a2; /* mtc2 v0, $8 (handwritten) */

    v0 = func_80084318(0xFF88FF60, 0x46D6, 0xFF88FF60, 0x00F00140);

    *(u32 *)(v0 + 4) = 0xE1000220;
    *(u32 *)v0 = 0x03000000;
    *(u32 *)(v0 + 8) = 0xE2000000;
    *(u32 *)(v0 + 12) = 0;

    *(u16 *)(v0 + 2) = *(u16 *)(a0 + 2);
    *(u16 *)(a0 + 2) = (a1 << 8) >> 16;

    return v0 + 0x10;
}
