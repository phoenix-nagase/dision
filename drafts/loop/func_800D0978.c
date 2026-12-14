/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 152, built 156 (12 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern struct {
    char pad0[0x4C];
    s16 f4C;
    u16 f4E;
    char pad52[0xA];
    u8 f5A;
} *D_800DD9D0;

int func_800D0978(void)
{
    int ret;

    ret = func_800D6F04(D_800DD9D0->f5A, -1, 1);
    if (ret == -1) {
        D_800DD9D0->f4E = D_800DD9D0->f4E + 1;
        func_800DA9A8(1, 0x23);
        func_800DA49C(0x20);
        func_800DA828(0x20016);
    }
    if (ret == 1) {
        D_800DD9D0->f4C = 0x10;
        D_800DD9D0->f4E = 0;
        return 0x10;
    }
    return 1;
}
