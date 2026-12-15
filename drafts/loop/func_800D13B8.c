/* claude-sonnet-5-5, round 6 of 7: 7 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern int func_800D713C(int, int, int, int);

void func_800D13B8(void) {
    int r;

    r = func_800D713C(D_800DD9D0->f5A, D_800DD9D0->f5D, 6, 1);
    if (r == -1) {
        D_800DD9D0->f4E = D_800DD9D0->f4E + 1;
        func_800DA9A8(1, 0x28);
        func_800DA828(0x20056);
        func_800DA49C(0x23);
        func_800DC028(0);
    }
    if (r == 1) {
        *(s32 *)((char *)D_800DD9D0 + 0x88) = 0x78;
        D_800DD9D0->f4E = D_800DD9D0->f4E + 2;
        func_800DA1B8();
        *(s16 *)((char *)D_800BCE60 + 0x954) = 2;
        *(s16 *)((char *)D_800DD9D0 + 0x10) = 0;
        func_800DA49C(0x24);
    }
}
