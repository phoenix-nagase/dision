/* deepseek/deepseek-v4.1-flash-1214, round 3 of 6: 24 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern u8 *D_800BCF90;

void func_80082C1C(void *arg0, void *arg1)
{
    s32 x, y, z;
    Unk800BCF90_33C0 *p;
    s32 r;

    p = func_8007FDB4((s32 *)(D_800BCF90 + 0x600), 3, 7);
    if (p == 0)
        return;

    x = ((s32 *)arg1)[0];
    y = ((s32 *)arg1)[1];
    ((s32 *)p)[1] = ((s32 *)arg0)[0] - x;
    z = ((s32 *)arg1)[2];
    ((s32 *)p)[2] = ((s32 *)arg0)[1] - y;
    ((s32 *)p)[3] = ((s32 *)arg0)[2] - z;
    ((s16 *)p)[11] = 0x87;

    r = rand();

    ((s16 *)p)[0] = (r & 1) + 4;
    ((s16 *)p)[1] = (r & 3) + 0x28;
    ((s16 *)p)[8] = ((-x >> 6) - 0x40) + (r & 0x7F);
    ((s16 *)p)[9] = ((-y >> 6) - 0x40) + ((r >> 3) & 0x7F);
    ((s16 *)p)[10] = ((-z >> 6) - 0x40) + ((r >> 6) & 0x7F);
    ((s16 *)p)[12] = 0x111;
    ((s16 *)p)[13] = (r & 0x3F) + 0xF0;
}
