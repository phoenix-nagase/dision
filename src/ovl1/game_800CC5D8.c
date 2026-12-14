#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

/* Used by this file alone; defined in another. */
extern Unk800BCE48 *D_800BCE48;
extern Unk800BCE50 *D_800BCE50;
extern Unk800DD9DC *D_800DD9DC;
extern char D_800DCE68[];
extern Unk800DDA18 *D_800DDA18;
extern void (**D_800DCB10[])(void);
extern char D_800DCB30[];
extern char D_800DCCC8[];
extern char D_800CBFEC[];

s32 func_800CC5D8(void)
{
    s16 i;

    D_800BCE60->f95C.f2 = 0;
    D_800BCE60->f95C.f3 = 0;
    D_800BCE60->f95C.f10 &= ~8;
    D_800BCE60->f38C = D_800BCE60->f390;
    D_800BCE60->f38E = D_800BCE60->f392;
    D_800DD9D0 = (Unk800DD9D0 *)func_80027410(sizeof(Unk800DD9D0));
    for (i = 0; i < 2; i++) {
        D_800DD9D0->f0[i] = (void *)func_80027410(0x2000);
    }
    func_800DA25C();
    D_800DD9D0->fC = 1;
    D_800DD9D0->fE = 0;
    D_800DD9D0->f44 = 0;
    D_800DD9D0->f12 = 0;
    D_800DD9D0->f40 = 0;
    D_800DD9D0->f78 = 0;
    D_800DD9D0->f58 = 0;
    D_800DD9D0->f59 = 0;
    D_800DD9D0->f5A = 0;
    D_800DD9D0->f5D = 0;
    D_800DD9D0->f5F = 0;
    D_800DD9D0->f60 = 0;
    D_800DD9D0->f5E = 0;
    D_800DD9D0->f64 = D_800DCB30;
    D_800DD9D0->f68 = D_800DCCC8;
    D_800DD9D0->f5C = 0;
    D_800DD9D0->f5B = 0;
    D_800DD9D0->fD0 = 0;
    D_800DD9D0->fD1 = 1;
    D_800BCE60->f95C.f15 = 0;
    func_800D4F0C();
    func_800D5550();
    D_800DD9D0->f18 = 0;
    func_800D80C0();
    func_800CD1A0();
    return 0x04000000;
}

s32 func_800CC764(void)
{
    u_long *ot = D_800BCE60->f8;

    D_800DD9D0->f44++;
    D_800DD9D0->f8 = D_800DD9D0->f0[D_800BCE60->f4];
    func_800DC9EC(ot + 1);
    func_800D81F0(func_800DA6FC() + 1);
    func_800D7C40(0x32, 0x12C);
    func_800D7C60(0x40, 0x40, 0x40);
    if (D_800DD9D0->f18 != 0) {
        func_800D5F6C();
    }
    func_800DCAA4();
    if (D_800DCB10[D_800DD9D0->fC] != 0) {
        D_800DCB10[D_800DD9D0->fC][D_800DD9D0->fE]();
    }
    if (D_800DD9D0->f78 > 600) {
        if (D_800DD9D0->f18 != 0) {
            func_800D58B0();
        }
        D_800BCE60->f3A0 = 4;
        D_800BCE60->f3A8 = 0;
        return 0x60000005;
    }
    if (D_800DD9D0->f58 != 0) {
        func_8002C6A8(0, 0);
        if (D_800DD9D0->f18 != 0) {
            func_800D58B0();
        }
        if (D_800BCE60->f95C.f10 & 0x10) {
            D_800BCE60->f954 = 0;
        } else {
            D_800BCE60->f954 = 2;
        }
        D_800BCE48->f0 |= 4;
        return 0x60000003;
    }
    return 0;
}

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CC938);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CCB38);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CCC90);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CCD48);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CCE38);

s32 func_800CCE98(void)
{
    s32 t;

    D_800BCE48->f4 = 1;
    D_800BCE48->f0 |= 9;
    D_800BCE48->f14 = 0;
    D_800BCE48->f10 = 0;
    D_800BCE48->f11 = 0;
    D_800BCE48->f12 = 0;
    func_8002C6A8(0, 0);
    func_800DC810();
    D_800DD9DC->f24 = func_80027338(D_800DCE68);
    if (D_800BCE60->f95C.f10 & 2) {
        func_800DA828(1);
    } else {
        func_800DA828(0);
    }
    func_800D80C0();
    D_800BCE50->f60 = 0x70;
    t = func_80027410(func_8002C63C(&D_800BCE50->f60, 1));
    D_800BCE60->f44 = 1;
    func_8002C82C(&D_800BCE50->f60, 1, t, D_8009B904);
    D_800DD9D0->f48 = 0x78;
    return 0x04000000;
}

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CCFA4);

s32 func_800CD07C(void)
{
    D_800DD9D0->f48--;
    if (D_800BCE60->f44 == 0) {
        if (!(D_800BCE60->f95C.f10 & 2) || (D_800BCE60->f12C & 0x10) || D_800DD9D0->f48 < 0) {
            return func_800CCFA4();
        }
    }
    func_800D81F0(D_800BCE60->f8);
    func_800D7D08(7);
    func_800D7C88(-1);
    func_800D7CE4(1, 1, 1);
    func_800D7CD4(1);
    func_800D7C60(0x18, 0xB8, 0xD0);
    if (D_800BCE60->f95C.f10 & 2) {
        func_800D7C40(0xE9, 0x91);
        func_800D8AA0(D_800CBFEC);
    }
    func_800DC9EC(D_800BCE60->f8);
    func_800DCAA4();
    return 0;
}

void func_800CD1A0(void)
{
    s16 i;
    s16 j;
    SPRT *p;
    DR_MODE *m;

    D_800DDA18 = (Unk800DDA18 *)func_80027410(sizeof(Unk800DDA18));
    D_800DDA18->f18 = 0;
    D_800DDA18->f1C = 0;
    D_800DDA18->f20 = 0;
    for (i = 0; i < 2; i++) {
        D_800DDA18->f0[i] = (SPRT *)func_80027410(1000 * sizeof(SPRT));
        D_800DDA18->fC[i] = (DR_MODE *)func_80027410(100 * sizeof(DR_MODE));
        p = D_800DDA18->f0[i];
        for (j = 0; j < 1000; j++) {
            setSprt(p);
            p->w = 8;
            p->h = 14;
            p->clut = getClut(640, 262);
            p++;
        }
        m = D_800DDA18->fC[i];
        for (j = 0; j < 100; j++) {
            func_800AC7F8(m, 0, 0, getTPage(0, 0, 704, 256), 0);
            m++;
        }
    }
}

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CD2F0);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CD8C8);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CD914);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CD930);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CD968);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CD978);

void func_800CD9A8(void)
{
    GQuad q;
    s32 pad[4]; /* FAKE(pad): frame size */
    u_long *ot;
    Unk800DD9D0_7C *p;

    D_800DD9D0->fE = 1;
    D_800DD9D0->f48 = 0;
    D_800DD9D0->f5E = 0;
    if (D_800DD9D0->f18 == 0) {
        func_800D56E0();
        func_800D3CE8();
    }
    D_800DD9D0->f18 = 1;
    func_800DA838(1, 1, 0, 0x3C);
    func_800DA838(3, 1, 0, 0x3C);
    func_800DA838(0xF, 1, 0, 0x3C);
    ot = func_800DA6FC();
    q.x0 = 0x10A;
    q.y0 = 0x1C;
    q.x1 = 0x137;
    q.y1 = 0x1C;
    q.x2 = 0x10A;
    q.y2 = 0x94;
    q.x3 = 0x137;
    q.y3 = 0x94;
    q.semi = 0;
    q.r0 = 0;
    q.g0 = 0x70;
    q.b0 = 0x78;
    q.r1 = 0;
    q.g1 = 0x70;
    q.b1 = 0x78;
    q.r2 = 0;
    q.g2 = 0x70;
    q.b2 = 0x78;
    q.r3 = 0;
    q.g3 = 0x70;
    q.b3 = 0x78;
    D_800DD9D0->f8 = func_800D94C4(&q, D_800DD9D0->f8, ot + 14);
    if (D_800BCE60->f124 & 0x10) {
        func_800DA9A8(5, 1);
    } else {
        func_800DA9A8(5, 0);
    }
    func_800DA828(0xBE);
    func_800DA9A8(4, 1);
    D_800DD9D0->f7C.f0 = 0x83D;
    p = &D_800DD9D0->f7C;
    p->f2 = 0;
    p->f4 = 0;
    p->f6 = 0;
    p->f8 = 0;
    func_800DA49C(2);
    D_800DD9D0->fD1 = 1;
    func_800DA9A8(0x10, 2);
}

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CDB64);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CE24C);

void func_800CE290(void)
{
    s32 r;
    s32 s;

    r = D_800DD914[D_800DD9D0->fE0]();
    if (r & 1) {
        D_800DD9D0->fE0++;
    }
    if (r & 2) {
        D_800DD9D0->f58 = 1;
        return;
    }
    if (r & 4) {
        D_800DD9D0->fE0 = 1;
    }
    s = func_800DA4DC();
    if (D_800DD9D0->fE0 >= 2) {
        func_800DA828(0x400036);
        func_800DA9A8(4, 4);
    }
    if (s == 1) {
        func_800DA9A8(1, 0x49);
    }
    if (s == 2) {
        func_800DA9A8(1, 0x46);
    }
    if (s == 3) {
        func_800DA9A8(1, 0x47);
    }
    if (s == 4) {
        func_800DA9A8(1, 0x65);
    }
    if (s == 5) {
        func_800DA9A8(1, 0x66);
    }
    if (s == 6) {
        func_800DA9A8(1, 0);
    }
}

void func_800CE3F4(void)
{
    s32 i;
    Unk800BCE60_95C *q = &D_800BCE60->f95C;

    q->f0 = 0;
    q->f1 = 6;
    q->f2 = 0;
    for (i = 0; i < 0x3C; i++) {
        q->f68[i] = 0x8CA0;
        q->fE0[i] = 0x8CA0;
        q->f158[i] = 0x8CA0;
        q->f1D0[i] = 0x8CA0;
        q->f248[i] = 0x8CA0;
    }
    for (i = 0; i < 0x3C; i++) {
        q->f2C0[i] = 0;
        q->f2FC[i] = 0;
        q->f338[i] = 0;
        q->f374[i] = 0;
        q->f3B0[i] = 0;
    }
    for (i = 0; i < 0x3C; i++) {
        q->f3EC[i] = 0;
    }
    for (i = 0; i < 0xB4; i++) {
        q->f43C[i] = 0;
    }
    for (i = 0; i < 0x3C; i++) {
        q->f4F0[i] = 0;
        q->f5E0[i] = 0;
    }
    q->f6D0 = 0;
    q->f6D4 = 0;
    q->f6D8 = 0;
    for (i = 0; i < 0x40; i++) {
        q->f18[i] = 0;
    }
    for (i = 0; i < 0x10; i++) {
        q->f58[i] = 0;
    }
    D_800BCE60->f95C.f10 &= ~0x10;
}

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CE518);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CE5AC);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CEB20);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CEB90);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CEC70);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CECF8);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CEECC);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CEF44);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CF004);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CF06C);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CF750);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CF7B4);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CFA34);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CFA94);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CFB2C);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CFBD0);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CFC38);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CFC94);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CFD28);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CFD60);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CFDCC);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CFEA4);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800CFF90);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D0074);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D02DC);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D0384);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D0460);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D0548);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D061C);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D0668);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D06D4);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D076C);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D0848);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D08DC);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D0978);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D0A10);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D0AEC);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D0B0C);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D0BFC);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D0CEC);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D0DC8);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D0E54);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D1080);

void func_800D1108(void)
{
    s32 r = func_800D3D90(D_800DD9D0->f5A);

    if (r == 2 || r == 6) {
        D_800DD9D0->f4C = 9;
        D_800DD9D0->f4E = 0;
        func_800DC028(0);
        return;
    }
    if (D_800DD9D0->f5D == 0) {
        func_800DA9A8(6, 0);
    } else {
        func_800DA9A8(6, 1);
    }
    if (D_800DD9D0->f5D == 1) {
        func_800DA9A8(7, 0);
    } else {
        func_800DA9A8(7, 1);
    }
    if (D_800DD9D0->f5D == 2) {
        func_800DA9A8(8, 0);
    } else {
        func_800DA9A8(8, 1);
    }
    if (D_800BCE60->f12C & 0x40) {
        D_800DD9D0->f4C = 0x12;
        D_800DD9D0->f4E = 0;
        func_800DA838(D_800DD9D0->f5D + 6, 0, 0, 0);
        func_8002DB4C(0x59);
    } else if (D_800BCE60->f12C & 0x20) {
        D_800DD9D0->f4C = 0x10;
        D_800DD9D0->f4E = 0;
        func_800DA838(D_800DD9D0->f5D + 6, 0, 0, 0);
        func_8002DB4C(0x3B);
    }
    D_800DD9D0->f48++;
}

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D12A4);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D1300);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D13B8);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D1488);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D1554);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D15C4);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D1618);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D16D4);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D1738);

INCLUDE_ASM("asm/jpn1/ovl1/nonmatchings/game_800CC5D8", func_800D1798);
