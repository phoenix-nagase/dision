/* claude-sonnet-5-5, round 3 of 6: size differs: retail 572, built 272 (141 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"

void func_80090210(int arg0, unsigned arg1, char *arg2) {
    MATRIX *save = (MATRIX *)(arg2 + 0x50);
    MATRIX *m = (MATRIX *)(arg2 + 0x70);
    SVECTOR v;
    if (arg0 < 0 || arg1 >= 6) {
        return;
    }
    gte_ReadRotMatrix(save);
    func_80030778((SVECTOR *)((char *)*D_800BCE5C + 0x18), m);
    gte_SetRotMatrix(m);
    v.vx = -100;
    v.vy = 0xF38;
    v.vz = 0;
    gte_ldv0(&v);
    gte_rtv0();
    gte_stlvnl((char *)D_800BCE54 + 0x78);
    gte_SetRotMatrix(save);
}
