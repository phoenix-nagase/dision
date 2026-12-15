/* claude-sonnet-5-5, round 7 of 7: 5 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern s32 func_800D5A38(s32);

void func_800D0E54(void) {
    s32 r;
    s32 b;
    r = func_800D3D90(D_800DD9D0->f5A);
    if (r == 2 || r == 6) {
        D_800DD9D0->f4C = 9;
        D_800DD9D0->f4E = 0;
        func_800DC028(0);
        return;
    }
    if (*(s32 *)((char *)D_800BCE60 + 0x130) & 2) {
        u8 t = D_800DD9D0->f5D;
        if (t < 2) {
            D_800DD9D0->f5D = t + 1;
        } else {
            D_800DD9D0->f5D = 0;
        }
        func_8002DB4C(0x3D);
    }
    if (*(s32 *)((char *)D_800BCE60 + 0x130) & 1) {
        u8 t = D_800DD9D0->f5D;
        u8 n = t - 1;
        if (t == 0) {
            n = 2;
        }
        D_800DD9D0->f5D = n;
        func_8002DB4C(0x3D);
    }
    if (D_800DD9D0->f5D == 0) {
        func_800DA9A8(6, 0);
    } else {
        func_800DA9A8(6, 1);
    }
    if (D_800DD9D0->f5D == 1) {
        func_800DA9A8(7, 0);
    } else {
        func_800DA9A8(7, 1);
    }
    if (D_800DD9D0->f5D == 2) {
        func_800DA9A8(8, 0);
    } else {
        func_800DA9A8(8, 1);
    }
    b = *(s32 *)((char *)D_800BCE60 + 0x12C);
    if (b & 0x40) {
        if (func_800D5A38(D_800DD9D0->f5D)) {
            D_800DD9D0->f4C = 0x11;
        } else {
            D_800DD9D0->f4C = 0x12;
            D_800DD9D0->padD2[0] = 1;
        }
        D_800DD9D0->f4E = 0;
        func_8002DB4C(0x59);
    } else if (b & 0x20) {
        D_800DD9D0->f4C = 0xB;
        D_800DD9D0->f4E = 0;
        func_800DC028(0);
        func_8002DB4C(0x3B);
    }
}
