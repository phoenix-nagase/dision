/* claude-sonnet-5-5, round 2 of 5: 10 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern Unk800BCE48 *D_800BCE48;
extern void func_800CCB38(s32, s32);

void func_800CCD48(void)
{
    int i;

    func_800CCB38(*(s32 *)((char *)D_800BCE60 + 0x8), *(s32 *)((char *)D_800DD9D0 + 0x8));
    if (*(s32 *)((char *)D_800BCE60 + 0x12C) & 0x40) {
        D_800DD9D0->fC = 2;
        D_800DD9D0->fE = 0;
        *(s16 *)((char *)D_800DD9D0 + 0x10) = 0;
        {
            char *p = (char *)D_800BCE48;
            u32 t = *(u32 *)p;
            *(u8 *)(p + 0x10) = 0;
            *(u32 *)p = t | 8;
        }
        *((u8 *)D_800BCE48 + 0x11) = 0x70;
        *((u8 *)D_800BCE48 + 0x12) = 0x78;
        func_8002DB4C(0x58);
        i = 1;
        do {
            func_800DA9A8(i, 0);
            i++;
        } while (i < 0x38);
        D_800DD9D0->f78 = 0;
    } else {
        D_800DD9D0->f78 = D_800DD9D0->f78 + 1;
    }
}
