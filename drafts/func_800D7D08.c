#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"
extern Unk800DDA58 *D_800DDA58;
extern u8 D_800DD870[];
extern u8 D_800DD810[];

void func_800D7D08(s32 arg0)
{
    switch (arg0) {
    case 1:
        D_800DDA58->f38 = 6;
        D_800DDA58->f39 = 6;
        {
            Unk800DDA58 *q = D_800DDA58;
            q->f2C = 0x10;
            q->f2E = 2;
            q->f34 = q->f30 = q->f32 = 0x140;
            q->f36 = 0x158;
            q->f3A = 0x20;
            q->f28 = getTPage(0, 0, q->f30, q->f32);
            q->f2A = getClut(q->f34, q->f36);
        }
        D_800DDA58->f3B = 0;
        break;
    case 2:
        D_800DDA58->f38 = 6;
        D_800DDA58->f39 = 6;
        {
            Unk800DDA58 *q = D_800DDA58;
            q->f2E = 2;
            q->f30 = 0x188;
            q->f32 = 0x119;
            q->f2C = 0x20;
            q->f34 = 0x180;
            q->f36 = 0x1FE;
            q->f3A = 0x20;
            q->f28 = getTPage(0, 0, q->f30, q->f32);
            q->f2A = getClut(q->f34, q->f36);
        }
        D_800DDA58->f3B = 0;
        break;
    case 3:
        D_800DDA58->f38 = 0x10;
        D_800DDA58->f39 = 0x15;
        {
            Unk800DDA58 *q = D_800DDA58;
            q->f2C = 0x10;
            q->f30 = 0x300;
            q->f32 = 0x17E;
            q->f34 = 0x190;
            q->f36 = 0x2D;
            q->f2E = 1;
            q->f3A = 0x21;
            q->f28 = getTPage(0, 0, q->f30, q->f32);
            q->f2A = getClut(q->f34, q->f36);
        }
        D_800DDA58->f3B = 1;
        D_800DDA58->f3C = D_800DD870;
        D_800DDA58->f42 = 4;
        break;
    case 4:
        D_800DDA58->f38 = 0x10;
        D_800DDA58->f39 = 0x15;
        {
            Unk800DDA58 *q = D_800DDA58;
            q->f2C = 0x10;
            q->f30 = 0x300;
            q->f32 = 0x100;
            q->f34 = 0x190;
            q->f36 = 0x2D;
            q->f2E = 1;
            q->f3A = 0x21;
            q->f28 = getTPage(0, 0, q->f30, q->f32);
            q->f2A = getClut(q->f34, q->f36);
        }
        D_800DDA58->f3B = 1;
        D_800DDA58->f3C = D_800DD810;
        D_800DDA58->f42 = 4;
        break;
    case 7:
        D_800DDA58->f38 = 6;
        D_800DDA58->f39 = 0xA;
        {
            Unk800DDA58 *q = D_800DDA58;
            q->f2C = 0x19;
            q->f2E = 1;
            q->f30 = q->f32 = 0x180;
            q->f34 = 0x190;
            q->f36 = 0x1FF;
            q->f3A = 0x30;
            q->f28 = getTPage(0, 0, q->f30, q->f32);
            q->f2A = getClut(q->f34, q->f36);
        }
        D_800DDA58->f3B = 0;
        D_800DDA58->f42 = 6;
        D_800DDA58->f40 = 0;
        D_800DDA58->f41 = 0;
        break;
    }
}
