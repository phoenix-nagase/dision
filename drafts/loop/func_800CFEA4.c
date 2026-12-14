/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 236, built 244 (46 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern Unk800DD9D0 *D_800DD9D0;

void func_800CFEA4(void)
{
    int r1;
    int r2;
    short *q;

    r1 = func_800D3D90(0);
    r2 = func_800D3D90(1);

    if ((r1 == 1 || r1 == 6) && (r2 == 1 || r2 == 6)) {
        int t = *(int *)((char *)D_800BCE60 + 0x12C);
        if (t & 0x10) {
            q = (short *)D_800DD9D0;
            q[0x26] = 0x13;
            q[0x27] = 0;
            func_800DA1B8();
            *(short *)((char *)D_800BCE60 + 0x954) = func_800D4140(2);
            *(int *)((char *)D_800BCE60 + 0x968) = func_800D4158();
            func_8002DB4C(0x59);
        } else if (t & 0x20) {
            q = (short *)D_800DD9D0;
            q[0x26] = 7;
            q[0x27] = 0;
            func_8002DB4C(0x3B);
        }
    } else {
        q = (short *)D_800DD9D0;
        q[0x26] = 9;
        q[0x27] = 0;
    }
}
