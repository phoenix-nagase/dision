/* claude-sonnet-5-5, round 1 of 4: size differs: retail 248, built 252 (42 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char D_800BCE0C[];

typedef struct { char c[8]; } Raw8;

void func_8006EE38(Unk8007599C_A *a0, Unk8007599C_B *a1)
{
    MATRIX m1;
    MATRIX m2;
    long lvl[3];
    Raw8 v;

    v = *(Raw8 *)D_800BCE0C;
    func_800308F0((SVECTOR *)&a0->f18, &m1);
    func_80030778((SVECTOR *)&a1->f40, &m2);
    MulMatrix(&m1, &m2);
    gte_SetRotMatrix(&m1);
    gte_ldv0(&v);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stlvl(lvl);
    *(short *)((char *)a1 + 0x38) = func_80030D54(-lvl[1], lvl[2]);
    *(short *)((char *)a1 + 0x3A) = func_80030D54(lvl[0], lvl[2]);
    *(short *)((char *)a1 + 0x3C) = 0;
}
