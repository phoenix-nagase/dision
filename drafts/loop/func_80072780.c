/* claude-sonnet-5-5, round 1 of 4: size differs: retail 440, built 468 (116 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern Unk800BD094 *D_800BD094;
extern short *D_800BD088;
extern short *D_800BD08C;
extern short *D_800BD090;
extern int *D_800BD098;

void func_80072780(Unk800BCE4C *a0)
{
    MATRIX m;
    SVECTOR sv;
    VECTOR v;
    Unk800BCE4C *s1;
    char *s0;
    short *p8c;
    short *p90;
    short *p88;

    s1 = *D_800BCE5C;
    s0 = (char *)D_800BD094;
    s1->f0 |= 0x1C000;
    p88 = D_800BD088;
    p8c = D_800BD08C;
    p90 = D_800BD090;
    *(short *)(s0 + 0x30) = 0;
    *(short *)(s0 + 0x32) = 0;
    *(short *)(s0 + 0x34) = 0;
    *(short *)(s0 + 0x38) = 0;
    *(short *)(s0 + 0x3A) = 0;
    *(short *)(s0 + 0x3C) = 0;
    *(short *)(s0 + 0x4C) = 0x1000;
    p8c[2] = 0;
    p8c[3] = 0;
    p8c[4] = 0;
    p8c[5] = 0;
    p8c[6] = 0;
    p8c[7] = 0x1000;
    p90[0] = 0;
    p90[1] = 0;
    p90[2] = 0;
    p90[3] = 0;
    p90[4] = 0;
    *(int *)(p90 + 6) = 0;
    p88[0] = 0;
    p88[1] = 0;
    p88[2] = 0;
    p88[3] = 0;
    s1->f8 = a0->f8;
    s1->f18 = a0->f18;
    *(int *)(s0 + 0x48) = 0x21000;
    sv.vx = 0;
    sv.vy = 0;
    sv.vz = 0x1080;
    func_80030778(&s1->f18, &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(&sv);
    gte_rtv0();
    gte_stlvnl(&v);
    v.vx <<= 5;
    v.vy <<= 5;
    v.vz <<= 5;
    s1->f20.vx = v.vx;
    s1->f20.vy = v.vy;
    s1->f20.vz = v.vz;
    ((Unk800BD094 *)D_800BD094)->f0 = 0;
    *(int *)((char *)0 + 0) = 0;
    func_8006EE38((Unk8007599C_A *)s1, (Unk8007599C_B *)s0);
}
