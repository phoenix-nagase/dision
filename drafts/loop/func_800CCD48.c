/* z-ai/glm-5.3-flash, round 5 of 7: size differs: retail 240, built 248 (44 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern void func_800CCB38();
extern void func_8002DB4C();
extern void func_800DA9A8();
extern Unk800BCE48 * volatile D_800BCE48; /* pointer variable re-read each use */
extern Unk800DD9D0 *D_800DD9D0;

void func_800CCD48(void)
{
    int i;

    func_800CCB38(*(s32 *)((char *)D_800BCE60 + 0x8), *(s32 *)((char *)D_800DD9D0 + 0x8));
    if (*(s32 *)((char *)D_800BCE60 + 0x12C) & 0x40)
    {
        D_800DD9D0->f48;
        *(s16 *)((char *)D_800DD9D0 + 0xC) = 2;
        *(s16 *)((char *)D_800DD9D0 + 0xE) = 0;
        *(s16 *)((char *)D_800DD9D0 + 0x10) = 0;
        *(u8 *)((char *)D_800BCE48 + 0x10) = 0;
        *(s32 *)D_800BCE48 |= 8;
        *(u8 *)((char *)D_800BCE48 + 0x11) = 0x70;
        *(u8 *)((char *)D_800BCE48 + 0x12) = 0x78;
        func_8002DB4C(0x58);
        for (i = 1; i < 0x38; i++)
            func_800DA9A8(i, 0);
        *(s32 *)((char *)D_800DD9D0 + 0x78) = 0;
    }
    else
    {
        *(s32 *)((char *)D_800DD9D0 + 0x78) = *(s32 *)((char *)D_800DD9D0 + 0x78) + 1;
    }
}
