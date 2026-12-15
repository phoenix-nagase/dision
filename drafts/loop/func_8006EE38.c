/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 248, built 236 (60 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char D_800BCE0C[];
extern int func_80030D54(int y, int x);

typedef struct { long x, y; } Vec2;

void func_8006EE38(SVECTOR *arg0, char *arg1)
{
    MATRIX m1;
    MATRIX m2;
    long lvl[3];
    Vec2 v;

    v = *(Vec2 *)D_800BCE0C;
    func_800308F0(arg0 + 0x18, &m1);
    func_80030778((SVECTOR *)(arg1 + 0x40), &m2);
    MulMatrix(&m1, &m2);
    gte_SetRotMatrix(&m1);
    gte_ldv0(&v);
    gte_mvmva(1, 0, 0, 3, 0);
    gte_stlvl(lvl);
    *(short *)(arg1 + 0x38) = func_80030D54(-lvl[1], lvl[2]);
    *(short *)(arg1 + 0x3A) = func_80030D54(lvl[0], lvl[2]);
    *(short *)(arg1 + 0x3C) = 0;
}
