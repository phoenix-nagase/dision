#include "common.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct {
    u32 f0_0 : 4;
    u32 f0_4 : 3;
    u32 f0_7 : 2;
    u32 f0_9 : 15;
    u32 f3 : 8;
    struct {
        u32 lo : 20;
        s32 hi : 12;
    } f4[3];
} Unk8007DF28;

Unk8007DF28 *func_8007DF28(s32 arg0);

void func_8007ED9C(s32 arg0, u32 *arg1, s32 *arg2)
{
    Unk8007DF28 *p = func_8007DF28(4);

    p->f0_0 = 4;
    p->f0_4 = 3;
    p->f0_7 = 0;
    p->f3 = arg0;
    {
        u32 x = arg1[0];
        u32 y = arg1[1];
        u32 z = arg1[2];

        p->f4[0].lo = x >> 12;
        p->f4[1].lo = y >> 12;
        p->f4[2].lo = z >> 12;
    }
    {
        s32 x = arg2[0];
        s32 y = arg2[1];
        s32 z = arg2[2];

        p->f4[0].hi = x >> 12;
        p->f4[1].hi = y >> 12;
        p->f4[2].hi = z >> 12;
    }
}
