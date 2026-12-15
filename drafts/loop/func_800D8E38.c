/* claude-opus-5-5, round 2 of 2: 12 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern void func_800A8440(RECT *, void *);

void func_800D8E38(s32 *a0, s32 *a1, s32 *a2)
{
    RECT rect;
    s32 v;
    int i;

    rect.x = 0x1B0;
    rect.y = 0x38;
    rect.w = 0x10;
    rect.h = 8;
    v = func_80027410(0x10000);
    if (*a0 == 0x1A7A6C55) {
        func_800AFD08(a0, v);
        a0 = (s32 *)v;
        func_800271A0(v);
    } else {
        func_800271A0((s32)a0);
    }
    for (i = 0; i < 8; i++) {
        a1[i] = a0[i + 5];
        a2[i] = 0xCE73CE73;
    }
    func_800A8440(&rect, a2);
    func_800A8194(0);
    func_80027538(v);
}
