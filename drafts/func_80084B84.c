#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

Unk800BCF90 *D_800BCF90;
Unk800BCEB0 *D_800BCEB0;


void func_80084B84(s16 *h)
{
    s32 *w;
    s32 i;
    s32 r;
    s32 x, y, z;

    for (i = 0; i < 0x210; i++) {
        r = rand();
        if (rand() & 1)
            r = -r;
        h[i] = r;
    }
    w = (s32 *)(h + 0x210);
    for (i = 0; i < 0x6A; i++) {
        x = ((rand() & 0x7FF) + (rand() & 0x7FF) + (rand() & 0x7FF) + (rand() & 0x7FF)) >> 2;
        y = ((rand() & 0x7FF) + (rand() & 0x7FF) + (rand() & 0x7FF) + (rand() & 0x7FF)) >> 2;
        z = ((rand() & 0x7FF) + (rand() & 0x7FF) + (rand() & 0x7FF) + (rand() & 0x7FF)) >> 2;
        w[i] = ((x - 0x400) & 0x7FF) | (((y - 0x400) & 0x7FE) << 10) | ((z - 0x400) << 21);
    }
}
