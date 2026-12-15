#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern Unk800BD080 *D_800BD080;
extern Unk800C68E0 D_800C68E0[];
extern s32 D_800C6D7C;

void func_8003DCF0(void)
{
    s32 d = D_800C6D7C;
    s32 i = 0;
    s32 dx;
    s32 dz;
    s32 x;
    s32 y;
    Unk800BD080_C8 *e;
    Unk800C68E0 *q;

    for (; i < 0x20; i++) {
        q = &D_800C68E0[i];
        q->f0 = 0;
        if (!((1 << i) & ~D_800BD080->f1548)) {
            e = (Unk800BD080_C8 *)((char *)D_800BD080 + 0xC8) + i;
            dx = (e->f1C >> 12) - D_800BCFB0->f0;
            dz = D_800BCFB0->f4 - (e->f24 >> 12);
            x = (((dx * D_800BCFB0->fC + dz * D_800BCFB0->f8) >> 12) << 5) / d;
            y = (((-dx * D_800BCFB0->f8 + dz * D_800BCFB0->fC) >> 12) << 5) / d;
            if (x > -0x20 && x <= 0x1F && y > -0x20 && y <= 0x1F) {
                q->f7 = y + 0x2E;
                q->f6 = x + 0x2C;
                q->f1 = 2;
                q->f2 = 0;
                q->f0 |= 1;
            }
        }
    }
}
