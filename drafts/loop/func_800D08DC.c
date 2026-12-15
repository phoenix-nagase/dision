/* claude-sonnet-5-5, round 1 of 4: size differs: retail 156, built 152 (32 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern s32 func_800D6D78(s32, s32);

void func_800D08DC(void) {
    s32 r;

    r = func_800D6D78(D_800DD9D0->f5A, 1);
    if (r == -1) {
        D_800DD9D0->f4E += 2;
        func_800DA9A8(1, 0x23);
        func_800DA49C(0x20);
        func_800DA828(0x20016);
        r = 1;
    }
    if (r == 1) {
        D_800DD9D0->f4E += 1;
    }
}
