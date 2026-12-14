/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 152, built 156 (10 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"

extern void *D_800DD9D0;
extern int func_800D3D90(unsigned char);
extern void func_8002DB4C(int);

void func_800D21D0(void)
{
    int r;

    r = func_800D3D90(*(u8 *)((char *)D_800DD9D0 + 0x5A));
    if (r == 2 || r == 6)
    {
        *(short *)((char *)D_800DD9D0 + 0x4C) = 0;
        *(short *)((char *)D_800DD9D0 + 0x4E) = 0;
    }
    else
    {
        if (!(*(int *)((char *)D_800BCE60 + 0x12C) & 0x20))
            return;
        *(short *)((char *)D_800DD9D0 + 0x4C) = 0;
        *(short *)((char *)D_800DD9D0 + 0x4E) = 0;
        func_8002DB4C(0x59);
    }
    *(u8 *)((char *)D_800DD9D0 + 0xD0) = 0;
}
