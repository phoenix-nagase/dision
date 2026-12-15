/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 224, built 232 (53 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern u8 D_800B03AC[];
extern u8 *D_800BCE88;
extern u8 D_800BCE8C;
extern int D_800BCE90;

int func_8002CC44(int arg, int a1, int a2)
{
    u8 *q;
    u16 v;
    int i;

    for (i = 0; i < 3; i++) {
        D_800BCE88[i + 4] = 0;
        D_800BCE88[i + 7] = 0;
        *(u16 *)(D_800BCE88 + i * 2 + 0xA) = 0;
    }

    if (arg == 0xFF) {
        D_800BCE8C = 0;
        return 0;
    }

    D_800BCE8C = 1;
    q = D_800B03AC + arg * 20;
    *(u32 *)D_800BCE88 = arg;
    *(u32 *)(D_800BCE88 + 0x10) = a1;
    *(u32 *)(D_800BCE88 + 0x14) = a2;
    v = q[2];
    *(u16 *)(D_800BCE88 + 0x18) = v * 4;
    *(u16 *)(D_800BCE88 + 0x1A) = v * 6;
    v = *(u16 *)(q + 0x10);
    D_800BCE90 = -1;
    *(u16 *)(D_800BCE88 + 0x1C) = ((v & 0x3FF) >> 6) | 0x30;
    return 0xFF;
}
