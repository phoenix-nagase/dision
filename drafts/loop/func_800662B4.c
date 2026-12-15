/* claude-sonnet-5-5, round 2 of 5: size differs: retail 732, built 748 (172 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern u8 D_800BD070[];
extern char D_800C79C8[];
extern int D_800C6EC8;
extern char *D_800BD078;
extern Unk800BCBAC *D_800BD074;

void func_800662B4(void) {
    MATRIX m;
    VECTOR v;
    VECTOR out;
    SVECTOR sv;
    long sxy[2];
    long p;
    long flag;
    Unk800BCE4C *s0;
    Unk800C6ED0 *s1;
    Unk800C6D60 *s2;
    s32 *s3;
    int a0, a2, idx;
    s32 *e;
    char *q;

    s0 = *D_800BCE5C;
    func_80030778(&s0->f18, &m);
    SetRotMatrix(&m);
    v.vx = 0;
    v.vy = 0;
    v.vz = 0x1580000;
    ApplyRotMatrixLV(&v, &out);
    if (~*(s32 *)D_800BCE60 & 0x20000000) {
        D_800BD070[0]++;
    }
    if (D_800BD070[0] >= 0x20) {
        D_800BD070[0] = 0;
    }
    s3 = (s32 *)D_800C79C8;
    a2 = D_800BD070[0];
    e = s3 + a2 * 4;
    e[0] = s0->f8.vx + out.vx + (*(s32 *)((char *)s0 + 0x38) << 5);
    e[1] = s0->f8.vy + out.vy + (*(s32 *)((char *)s0 + 0x3C) << 5);
    e[2] = s0->f8.vz + out.vz + (*(s32 *)((char *)s0 + 0x40) << 5);
    s2 = &D_800C6D60;
    s1 = D_800C6ED0[s2->fE];
    if (s1 == 0) return;
    a0 = (s1->f4 << 5) / D_800C6EC8;
    if (a0 >= 0x20) {
        a0 = 0x1F;
    }
    idx = a0 >> 1;
    idx = (idx & 3) + ((idx & 0xC) << 4);
    D_800BD070[1] = (a2 - a0) & 0x1F;
    func_800308F0((SVECTOR *)((char *)D_800BCE54->f28 + 0x14), &m);
    e = s3 + D_800BD070[1] * 4;
    sv.vx = (e[0] - D_800BCE54->f28->f4) >> 12;
    sv.vy = (e[1] - D_800BCE54->f28->f8) >> 12;
    sv.vz = (e[2] - D_800BCE54->f28->fC) >> 12;
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    RotTransPers(&sv, (int *)sxy, &p, &flag);
    if (flag < 0) return;
    if (!(s1->f0 & 0x20)) return;
    q = D_800BD078 + 0x940;
    q[4] = s2->fB;
    q[5] = s2->fC;
    *(s16 *)(q + 0xE) = idx + 0x7E18;
    q[6] = s2->fD;
    *(s16 *)(q + 8) = ((u16 *)sxy)[0] - 10;
    *(s16 *)(q + 0xA) = ((u16 *)sxy)[1] - 10;
    D_800BD074->f20 = D_800BD074->f20 + 1;
}
