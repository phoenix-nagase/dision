#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern Unk80024718 D_80023DEC;
extern Unk800C68E0 D_800C68E0[];
extern Unk800C6A60 D_800C6A60[];
void func_8003DFF8(void *arg0);
void func_8003E274(Unk80024718 *arg0);
extern s32 D_800C6D7C;

void func_8003DE5C(void)
{
    s32 i;
    Unk80024718 tbl;

    for (i = 2; i < 0x40; i++) {
        if (!(~D_800C6FD0[i] & 0x2000) && D_800C6A60[i].f2 == 0)
            func_8003DFF8(&D_800C6A60[i]);
    }
    for (i = 2; i < 0x40; i++) {
        if (!(~D_800C6FD0[i] & 0x2000) && D_800C6A60[i].f2 != 0)
            func_8003DFF8(&D_800C6A60[i]);
    }
    if (D_800C6D7C <= 0x8000) {
        for (i = 0; i < 0x20; i++)
            func_8003DFF8(&D_800C68E0[i]);
    }
    if ((D_800BCE60->f38C == 0x12 || D_800BCE60->f38C == 0x25) && D_800BCE54->f8 == 1) {
        tbl = D_80023DEC;
        func_8003E274(&tbl);
    }
}
