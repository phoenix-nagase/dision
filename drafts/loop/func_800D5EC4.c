/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 168, built 172 (32 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

s32 func_800D5EC4(u8 arg0)
{
    s32 fd;

    if (func_800D3D60() == 0)
    {
        return 0;
    }

    fd = func_800AF3D8(D_800DDA48->f2B4[arg0], 0x20200);
    D_800DDA48->f3C = fd;

    if (fd == -1)
    {
        func_800AF418(-1);
        func_800D3CE8();
        return -1;
    }

    func_800AF418(fd);
    func_800D3CE8();
    return 1;
}
