/* claude-sonnet-5-5, round 2 of 5: size differs: retail 496, built 564 (136 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern s32 *D_800BD074;
extern char *D_800BD078;

typedef struct { char b[4]; } Raw4;

void func_8006447C(Unk80063E4C *arg0, s32 arg1) {
    MATRIX m1;
    MATRIX m2;
    SVECTOR rot;
    SVECTOR pos;
    Raw4 sxy;
    long p;
    long flag;
    s16 *q;
    char *prim;

    m1.t[2] = 0;
    m1.t[1] = 0;
    m1.t[0] = 0;
    SetTransMatrix(&m1);
    pos.vx = 0;
    pos.vy = 0;
    pos.vz = 0x100;
    func_800308F0(*(SVECTOR **)((char *)arg0 + 0x10), &m1);
    SetRotMatrix(&m1);
    *(s32 *)((char *)&D_800C6D60 + 0x18) = RotTransPers(&pos, (int *)&sxy, &p, &flag);
    *(Raw4 *)((char *)&D_800C6D60 + 0x14) = sxy;
    q = *(s16 **)((char *)arg0 + 0xC);
    rot.vx = -q[0];
    rot.vy = -*(s16 *)((char *)*(s16 **)((char *)arg0 + 0xC) + 2);
    rot.vz = 0;
    if (rot.vx == 0 && rot.vy == 0) {
        return;
    }
    func_800308F0(&rot, &m2);
    MulMatrix2(&m2, &m1);
    SetRotMatrix(&m1);
    if (RotTransPers(&pos, (int *)&sxy, &p, &flag) > 0) {
        prim = D_800BD078 + (D_800BD074[5] << 4) + 0x3D8;
        prim[4] = D_800C6D60.f8;
        prim[5] = D_800C6D60.f9;
        prim[6] = D_800C6D60.fA;
        *(s16 *)(prim + 8) = *(u16 *)&sxy.b[0] - 2;
        *(s16 *)(prim + 0xC) = *(u16 *)&sxy.b[0] + 2;
        *(s16 *)(prim + 0xE) = *(u16 *)&sxy.b[2];
        *(s16 *)(prim + 0xA) = *(u16 *)&sxy.b[2];
        D_800BD074[5] = D_800BD074[5] + 1;
        prim += 0x10;
        prim[4] = D_800C6D60.f8;
        prim[5] = D_800C6D60.f9;
        prim[6] = D_800C6D60.fA;
        *(s16 *)(prim + 0xC) = *(u16 *)&sxy.b[0];
        *(s16 *)(prim + 8) = *(u16 *)&sxy.b[0];
        *(s16 *)(prim + 0xA) = *(u16 *)&sxy.b[2] - 3;
        *(s16 *)(prim + 0xE) = *(u16 *)&sxy.b[2];
        D_800BD074[5] = D_800BD074[5] + 1;
    }
}
