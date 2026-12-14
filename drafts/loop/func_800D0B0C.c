/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 240, built 192 (59 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern Unk800DD9D0 *D_800DD9D0;
extern void func_800DA9A8(s32, s32);
extern void func_800DA49C(s32);

void func_800D0B0C(void)
{
    int r;

    r = func_800D6604(*(u8 *)((char *)D_800DD9D0 + 0x5A), 1);
    if (r == -1) {
        *(u16 *)((char *)D_800DD9D0 + 0x4E) += 2;
        func_800DA9A8(1, 0x23);
        func_800DA828(0x20056);
        func_800DA49C(0x20);
        func_800DA9A8(4, 0x15);
    } else if (r == 2) {
        *(u16 *)((char *)D_800DD9D0 + 0x4E) += 2;
        func_800DA9A8(1, 0x25);
        func_800DA828(0x20056);
        func_800DA49C(0x20);
        func_800DA9A8(4, 0x15);
    } else if (r == 1) {
        *(u16 *)((char *)D_800DD9D0 + 0x4E) += 1;
    }
}
