/* claude-sonnet-5-5, round 2 of 5: size differs: retail 772, built 764 (182 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern Unk800BD094 *D_800BD094;
extern void func_8007599C(Unk8007599C_A *a0, Unk8007599C_B *a1, s32 a2);

s32 func_80075B04(Unk8007599C_A *a0, Unk8007599C_B *a1, s16 *a2, s16 *a3, s32 a4, s32 a5)
{
    s32 *b = (s32 *)a1;
    SVECTOR rot;
    VECTOR out;
    MATRIX m;
    s32 t;

    switch (b[2]) {
    case 0:
        func_8007599C(a0, a1, a4);
        b[0x12] = 0;
        ((s32 *)a0)[0xE] = 0;
        ((s32 *)a0)[0xF] = 0;
        ((s32 *)a0)[0x10] = 0;
        ((s16 *)a1)[0x18] = 0;
        ((s16 *)a1)[0x19] = 0;
        ((s16 *)a1)[0x1A] = 0;
        ((s16 *)a1)[0x1C] = 0;
        ((s16 *)a1)[0x1D] = 0;
        ((s16 *)a1)[0x1E] = 0;
        ((s16 *)a1)[0x26] = 0;
        a2[2] = 0; a2[3] = 0; a2[4] = 0; a2[5] = 0; a2[6] = 0;
        a2[7] = -0x1000;
        a3[0] = 0; a3[1] = 0; a3[2] = 0;
        a3[3] = -0x1000;
        a3[4] = 0;
        b[3] = 0;
        b[2] = 1;
        break;
    case 1:
        a2[7] = (b[3] << 13) / 90 - 0x1000;
        if (a2[7] > 0x1000) a2[7] = 0x1000;
        a3[3] = a2[7];
        b[3]++;
        if (b[3] >= 0x5B) {
            b[2] = 2;
            b[3] = 0;
            if (D_800BD094->f52 >= 0) func_8002DDA8(D_800BD094->f52);
            D_800BD094->f52 = func_8002DB4C(0x5C);
        }
        break;
    case 2:
        t = a5 ? 0x30C : 0x11C;
        b[0x12] += t;
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = t;
        func_80030778((SVECTOR *)((char *)a0 + 0x18), &m);
        gte_SetRotMatrix(&m);
        gte_ldv0(&rot);
        gte_rtv0();
        gte_stlvnl(&out);
        ((s32 *)a0)[0xE] += out.vx;
        ((s32 *)a0)[0xF] += out.vy;
        ((s32 *)a0)[0x10] += out.vz;
        ((s32 *)a0)[2] += ((s32 *)a0)[0xE];
        ((s32 *)a0)[3] += ((s32 *)a0)[0xF];
        ((s32 *)a0)[4] += ((s32 *)a0)[0x10];
        if (b[0x12] > 0xF000) {
            b[2] = 3;
            b[3] = 0;
            if (D_800BD094->f52 >= 0) func_8002DDA8(D_800BD094->f52);
        }
        break;
    case 3:
        return 1;
    }
    func_8006EE38(a0, a1);
    return 0;
}
