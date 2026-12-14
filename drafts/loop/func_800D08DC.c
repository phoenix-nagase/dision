/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 156, built 164 (26 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern Unk800DD9D0 *D_800DD9D0;
extern s32 func_800D6D78(u8, s32);
extern s32 func_800DA9A8(s32, s32);
extern s32 func_800DA49C(s32);

void func_800D08DC(void) {
    s32 r;
    s16 v;

    r = func_800D6D78(*(u8 *)((char *)D_800DD9D0 + 0x5A), 1);
    if (r == -1) {
        v = *(u16 *)((char *)D_800DD9D0 + 0x4E) + 2;
        func_800DA9A8(1, 0x23);
        *(u16 *)((char *)D_800DD9D0 + 0x4E) = v;
        func_800DA49C(0x20);
        func_800DA828(0x20016);
        r = 1;
    }
    if (r == 1) {
        *(u16 *)((char *)D_800DD9D0 + 0x4E) += 1;
    }
}
