#include "common.h"
#include "psyq/inline_c.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct { char pad0[4]; s16 f4; } Unk80079F2C_C;
typedef struct {
    Unk80071770 *f0;
    char pad4[8];
    Unk80079F2C_C *fC;
} Unk80079F2C;

void func_80079F2C(Unk80079F2C *arg0, s32 arg1, SVECTOR *arg2, Unk80071770 *arg3)
{
    MATRIX m;
    SVECTOR sv;
    VECTOR out;
    s32 len;
    s32 x, y, z;
    Unk80071770 *base;

    len = (arg0->fC->f4 * arg1) >> 18;
    if (len > 0x7FFF) {
        len = 0x7FFF;
    }
    if (len < -0x8000) {
        len = -0x8000;
    }
    sv.vx = 0;
    sv.vy = 0;
    sv.vz = len;
    func_80030778(arg2, &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(&sv);
    gte_rtv0();
    gte_stlvnl(&out);
    base = arg0->f0;
    x = base->f0.vx + (out.vx << 12);
    y = base->f0.vy + (out.vy << 12);
    z = base->f0.vz + (out.vz << 12);
    arg3->f10.vx = arg2->vx;
    arg3->f10.vy = arg2->vy;
    arg3->f10.vz = arg2->vz;
    arg3->f0.vx = x;
    arg3->f0.vy = y;
    arg3->f0.vz = z;
}
