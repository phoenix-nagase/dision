/* z-ai/glm-5.3-flash, round 3 of 6: 38 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"

extern char D_800DD9D0[];
extern int func_800D6814(int arg, int arg2);
extern int func_800DA9A8(int arg, int arg2);
extern int func_800DA49C(int arg);

void func_800D248C(void)
{
    int r;
    int v;

    r = func_800D6814(*(u8 *)(*(volatile char **)&D_800DD9D0 + 0x5A), 1);
    if (r == -1) {
        v = *(u16 *)(*(volatile char **)&D_800DD9D0 + 0x4E) + 1;
        *(u16 *)(*(volatile char **)&D_800DD9D0 + 0x4E) = v;
        func_800DA9A8(1, 0xE);
        func_800DA49C(6);
        *(u8 *)(*(volatile char **)&D_800DD9D0 + 0xD0) = 1;
        r = 2;
    }
    if (r == 2) {
        v = *(u16 *)(*(volatile char **)&D_800DD9D0 + 0x4E) + 1;
        *(u16 *)(*(volatile char **)&D_800DD9D0 + 0x4E) = v;
        func_800DA9A8(1, 8);
        func_800DA49C(6);
        *(u8 *)(*(volatile char **)&D_800DD9D0 + 0xD0) = 1;
        r = 1;
    }
    if (r == 1) {
        *(u16 *)(*(volatile char **)&D_800DD9D0 + 0x4C) = 7;
        *(u16 *)(*(volatile char **)&D_800DD9D0 + 0x4E) = 0;
    }
}
