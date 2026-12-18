#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

/* Used by this file alone; defined in another (a common in commons.c). */
Unk800BCFD8 D_800BCFD8;
u8 D_800BCEC8;
Unk800BCFD4 D_800BCFD4;
unsigned char D_800BCEC9;
short D_800BCECA;
short D_800BCECC;
short D_800BCECE;
int *D_800BCFE0;
int D_800BCFE4;
int D_800BCFD0;
short D_800BCFD6;
int *D_800BCFC4;
int D_800BCFC8;
extern Unk800C7170 D_800C7170;
int *D_800BCFB8;
int D_800BCFBC;
int *D_800BCFA8;
int D_800BCFAC;
extern Unk800C67A0 *D_800C67A0[0x40];
extern Unk800C7180 D_800C7180;
extern Unk800B149C D_800B149C[];
extern Unk800C6EA0 D_800C6EA0;
extern Unk800B10CC D_800B1234[];
extern Unk800B10CC D_800B10DC[];
extern s32 D_800C6ECC;
int D_800BCF98;
extern s8 D_800B14F8[][8];
Unk800BCFB0 *D_800BCFB0;
extern u8 D_800B1054[];
Unk800BCEB4 *D_800BCEB4;
u8 D_800BCFA0[4];
u8 D_800BCFA3;
extern Unk800BD080 *D_800BD080;
extern char D_800C7160[];
extern Unk800B1074 D_800B1074[];
extern Unk800B1074 D_800B107C[];
extern Unk800B1074 D_800B1084[];
extern u16 D_800104AC[];

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_800399D4);

void func_8003A008(void)
{
    Unk800C6D60 *p;

    D_800C6D60.f0 = 0;
    p = &D_800C6D60;
    p->fE = 0xFF;
    p->f12 = 0xFF;
    p->f13 = 0xFF;
    p->fF = 0;
    p->f6 = 0;
    D_800C6EA0.f28 = 0xC80;
    func_80063AF0();
    func_8005E2C0();
    func_8003B924();
    func_8003ECBC();
    func_80041120();
    func_80042938();
}

void func_8003A07C(void)
{
    Unk800C6D60 *p = &D_800C6D60;
    p->f9 = 0xFF;
    p->fF = 0;
    p->f6 = 0;
    p->f8 = 0;
    p->fA = 0;
    p->fB = 0;
    p->fC = 0x83;
    p->fD = 0;
    p->f11 = 0;
}

void func_8003A0B4(Unk80063E4C *arg0)
{
    func_8003A12C(arg0);
    func_8003A68C(arg0);
    func_800413FC(arg0);
    func_8003C5B0(arg0);
    func_8003EFE0(arg0);
    func_80063E4C(arg0);
    func_8005E31C(arg0);
    if (D_800BCE54->f4 & 0x800)
        func_80042B20(arg0);
}

void func_8003A12C(Unk80063E4C *arg0)
{
    Unk800C6D60 *p = &D_800C6D60;

    if (arg0->f0 & 7)
        p->f6 = 0xF;
    if (D_800C6ECC & 2) {
        p->fF = 1;
    } else if (p->f6 > 0) {
        p->fF = 2;
        p->f6--;
    } else {
        p->fF = 0;
    }
    if (p->fF == 1) {
        p->fB = 0x83;
        p->fC = 0;
        p->fD = 0;
        p->f8 = 0xFF;
        p->f9 = 0;
        p->fA = 0;
        p->f11 = 1;
    } else if (p->fF == 2 && p->f0 % 6 < 4) {
        p->fB = 0x43;
        p->fC = 0;
        p->fD = 0;
        p->f8 = 0x83;
        p->f9 = 0;
        p->fA = 0;
        p->f11 = 1;
    } else {
        p->fC = 0x83;
        p->fB = 0;
        p->fD = 0;
        p->f8 = 0;
        p->f9 = 0xFF;
        p->fA = 0;
        p->f11 = 0;
    }
}

void func_8003A23C(Unk8003A23C *arg0)
{
    Unk800C6EA0 *q;

    func_8003AA60();
    func_8003ADB4();
    arg0->f10 = func_8003A444();
    arg0->f14 = func_8003A598();
    q = &D_800C6EA0;
    q->f20 = arg0->f4;
    if (func_8003A5C0() == 0)
        q->f24 = arg0->f8;
    else
        q->f24 = arg0->fC;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003A2B8);

s32 func_8003A444(void)
{
    Unk800C6D60 *p = &D_800C6D60;
    s32 v = p->f13;

    if (v == 0xFF) {
        if (p->fE != 0xFF) {
            v = p->fE;
        } else if (D_800BCE60->input.fC & 0x2000) {
            v = func_8003A4E8();
        }
    }
    if (!(D_800BCE60->input.buttons & 0x2000))
        v = D_800C6D60.fE;
    D_800C6D60.f13 = v;
    if (v == 0xFF)
        return -1;
    return v;
}

s32 func_8003A4E8(void)
{
    s32 best = 0x1000000;
    s32 ret = 0xFF;
    s32 i;

    for (i = 2; i < 0x20; i++) {
        if (!(~D_800BCE5C[i]->f0 & 0xC000) && (D_800C6FD0[i] & 0x800000) && D_800C6ED0[i] != 0 && D_800C6ED0[i]->f4 < best) {
            best = D_800C6ED0[i]->f4;
            ret = i;
        }
    }
    return ret;
}

s32 func_8003A598(void)
{
    Unk800C6D60 *p = &D_800C6D60;
    if (p->f12 == 0xFF)
        return -1;
    return p->f12;
}

s32 func_8003A5C0(void)
{
    s32 i = D_800C6D60.fE;

    if (i == 0xFF)
        return 0;
    if (D_800BCE5C[i]->f48 == 0x51)
        return 0;
    if (D_800C6FD0[i] & 0x400)
        return 0;
    return 1;
}

s32 func_8003A624(void)
{
    return -1;
}

s32 func_8003A62C(void)
{
    s32 i = D_800C6D60.f12;
    s32 v;

    if (D_800BCE60->f38C == 0x16) {
        if (i != 0xFF) {
            v = D_800C6FD0[i];
            if ((v & 0x100) && (~v & 0x400))
                return 0xB;
        }
    }
    return -1;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003A68C);

void func_8003AA60(void)
{
    s32 v;
    s32 fl;
    s32 k;

    v = D_800C6D60.fE;
    if (v != 0xFF) {
        fl = D_800C6FD0[v];
        if ((~fl & 1) || (~D_800C6ED0[v]->f0 & 1) || (fl & 0x40000))
            D_800C6D60.fE = func_800464B0(0);
    }
    if (D_800BCE54->f4 & 4) {
        if (D_800BCE60->f38C == 3 && D_800BCE54->f8 == 0) {
            k = 2;
            if (D_800C6D60.fE != k) {
                D_800C6D60.fE = k;
                func_800464B0(0);
                func_800463B8(0, k);
            }
        } else {
            func_8003ABEC();
            func_8003AC8C();
        }
    } else if (D_800BCE54->f4 & 0x800) {
        k = D_800B1054[D_800BCEA8];
        if (k != D_800C6D60.fE) {
            D_800C6D60.fE = k;
            func_800464B0(0);
            func_800463B8(0, k);
        }
    } else {
        D_800C6D60.fE = 0xFF;
        func_800464B0(0);
        func_800463B8(0, 0xFF);
    }
}

s32 func_8003ABEC(void)
{
    Unk800C6D60 *p;
    s32 r;
    s32 dir;
    s32 flags = D_800BCE60->input.fC;

    if (flags & 0x200000) {
        dir = 0;
    } else if (flags & 0x400000) {
        dir = 1;
    } else {
        return 0;
    }
    p = &D_800C6D60;
    r = func_8003AFC0(p->fE, dir, 0);
    if (r == 0xFF)
        return 0;
    if (r == p->fE)
        return 0;
    p->fE = r;
    func_800464B0(0);
    func_800463B8(0, r);
    return 0;
}

s32 func_8003AC8C(void)
{
    Unk800C6D60 *p = &D_800C6D60;
    Unk800C6D60 *q;
    Unk800C6ED0 *e;
    s32 v;

    if (p->fE != 0xFF) {
        e = D_800C6ED0[p->fE];
        if ((e->f0 & 2) || (e->f20 & 0x20000)) {
            D_800BCF98 = 0;
            return 0;
        }
        D_800BCF98++;
    }
    v = func_8003AFC0(0xFF, 0, 1);
    if (v == 0xFF)
        return 0;
    q = &D_800C6D60;
    if (v != q->fE) {
        if (q->fE == 0xFF || (D_800BCF98 >= 0x1F && D_800C6ED0[v]->f1E >= 0x1F)) {
            q->fE = v;
            func_800464B0(0);
            func_800463B8(0, v);
            D_800BCF98 = 0;
        }
    }
}

void func_8003ADB4(void)
{
    Unk800BCEB4 *b = D_800BCEB4;
    Unk800C6EA0 *q;
    Unk800C6D60 *c;
    Unk800BD080 *r;
    void *s2;
    char *e;
    VECTOR v;
    s32 d;
    s32 m;

    D_800C6D60.f0 = b->f14;
    q = &D_800C6EA0;
    c = &D_800C6D60;
    c->f4 = b->f1C;
    q->f2C &= ~2;
    if (!(~D_800BCE54->f4 & 4)) {
        if (*(s32 *)&D_800BCE54->fC == 0)
            func_8002ED08(D_800BCFA0, 3, 3, 0x400, 0x10);
        r = D_800BD080;
        if (r->f0 & 1) {
            s2 = (void *)(r->f8 * 164 + (s32)r + 0xE4);
            e = (char *)D_800BCE5C[0];
            func_8002E6DC(D_800C7160, (s32 *)D_800BCE54->f28 + 1, (VECTOR *)s2);
            func_8002ED2C(D_800C7160, D_800BCFA0);
            if (D_800BCFA3 != 0xFF) {
                func_8002E67C(D_800BCFA3);
                func_8002E8DC(D_800BCFA3, D_800C7160);
            }
            d = func_80083DFC(s2, e + 8);
            if (d < 0x2000) {
                func_80044F94(s2, e + 8, &v);
                if (v.vz >= 0) {
                    if (func_80045090((int *)&v) < 0x600 || d < 0x800) {
                        q->f2C |= 2;
                        m = d >> 9;
                        if (m < 2)
                            m = 2;
                        if (D_800C6D60.f0 % m == 0)
                            func_8002DBE0(0x2C);
                    }
                }
            }
        }
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003AFC0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003B2E4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003B34C);

s32 func_8003B758(s32 arg0)
{
    s32 v;

    if (arg0 > 0x1000)
        return 2;
    arg0 = 0x1000 - arg0;
    arg0 = arg0 * arg0 >> 12;
    v = arg0 * 3 >> 9;
    if (v < 2)
        v = 2;
    if (v >= 0x19)
        v = 0x18;
    return v;
}

void func_8003B7B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, SPRT *arg4, s32 arg5)
{
    Unk800B1074 *t;
    s32 ten;

    if (arg3 == 0) {
        t = D_800B1074;
    } else if (arg3 == 1) {
        t = D_800B107C;
    } else {
        t = D_800B1084;
    }
    if (arg5 == 0) {
        arg4->r0 = 0;
        arg4->g0 = 0x83;
        arg4->b0 = 0;
    } else if (arg5 == 1) {
        arg4->r0 = 0x83;
        arg4->g0 = 0;
        arg4->b0 = 0;
    } else if (arg5 == 2) {
        arg4->r0 = 0x83;
        arg4->g0 = 0x83;
        arg4->b0 = 0;
    } else if (arg5 == 3) {
        arg4->r0 = 0x83;
        arg4->g0 = 0x83;
        arg4->b0 = 0x83;
    }
    ten = 10;
    if (arg0 == ten) {
        arg4->y0 = arg2 + 3;
        arg4->w = 4;
        arg4->x0 = arg1;
        arg4->h = 3;
        arg4->u0 = 0;
        arg4->v0 = 0;
    } else if (arg0 == 11) {
        arg4->y0 = arg2 + 2;
        arg4->w = 6;
        arg4->h = 2;
        arg4->x0 = arg1;
        arg4->u0 = 0x2C;
        arg4->v0 = ten;
    } else if (arg0 == -1) {
        arg4->w = 4;
        arg4->x0 = arg1;
        arg4->y0 = arg2;
        arg4->h = 6;
        arg4->u0 = 0x28;
        arg4->v0 = 6;
    } else {
        arg4->x0 = arg1;
        arg4->y0 = arg2;
        arg4->w = t->f4;
        arg4->h = t->f3;
        arg4->u0 = t->f0 + arg0 * t->f4;
        arg4->v0 = t->f1;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003B924);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003C250);

void func_8003C5B0(Unk80063E4C *arg0)
{
    func_8003C650();
    func_8003D08C(arg0);
    func_8003D138();
    func_8003D280();
    func_8003D458();
    func_8003D5C0(arg0);
    func_8003D9C8();
    func_8003DE5C();
    func_8003C690();
    if (D_800BCE60->f95A == 0 && (D_800BCE60->input.buttons & 0x8000)) {
        func_8003E69C();
        func_8003CB90();
    }
}

void func_8003C650(void)
{
    int *p = D_800BCFA8;
    Unk800BCE60 *q = D_800BCE60;
    int *r;
    int t;

    p[5] = 0;
    p[4] = 0;
    p[3] = 0;
    p[2] = 0;
    p[6] = 0;
    t = *(int *)((char *)q + 4);
    r = p + t;
    D_800BCFAC = *r;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003C690);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003CB90);

void func_8003D08C(Unk80063E4C *arg0)
{
    s32 *out;
    s32 *p;
    u16 *q;

    p = *(s32 **)((char *)arg0 + 4);
    out = (s32 *)0x1F800100;
    out[0] = p[0] >> 12;

    p = *(s32 **)((char *)arg0 + 4);
    out[1] = p[2] >> 12;

    q = *(u16 **)((char *)arg0 + 8);
    out[2] = ((s16)D_800104AC[q[1] & 0x3FFF]) >> 2;

    q = *(u16 **)((char *)arg0 + 8);
    out[3] = ((s16)D_800104AC[(q[1] & 0x3FFF) + 0x1000]) >> 2;

    q = *(u16 **)((char *)arg0 + 8);
    out[4] = *(s16 *)(q + 1);
    D_800BCFB0 = (Unk800BCFB0 *)((s32)out);
}

void func_8003D138(void)
{
    s32 i = 2;
    s32 dx;
    s32 dz;
    s32 m = -1; /* FAKE(var): -1 held in a saved register for the whole loop; the store is written twice to the same end */
    Unk800BCE4C *e;
    Unk800C6A60 *p;

    for (; i < 0x40; i++) {
        p = &D_800C6A60[i];
        e = D_800BCE5C[i];
        if (!(D_800C6FD0[i] & 0x2000)) {
            p->f8 = m;
        } else if (e->f0 & 0x40) {
            p->f8 = m;
        } else {
            dx = (e->f8.vx >> 12) - D_800BCFB0->f0;
            dz = D_800BCFB0->f4 - (e->f8.vz >> 12);
            if (((dx < 0) ? -dx : dx) < 0x4000 && ((dz < 0) ? -dz : dz) < 0x4000) {
                p->f8 = SquareRoot0(dx * dx + dz * dz);
            } else {
                dx >>= 4;
                dz >>= 4;
                p->f8 = SquareRoot0(dx * dx + dz * dz) << 4;
            }
        }
    }
}

void func_8003D280(void)
{
    s32 id = D_800C6D60.fE;
    s32 dist = 0x40000;
    s32 i;
    s32 d;

    if (D_800BCE60->input.buttons & 0x8000) {
        if (id != 0xFF && (D_800C6FD0[id] & 0x100) && D_800C6A60[id].f8 != -1) {
            dist = D_800C6A60[id].f8;
        } else {
            for (i = 2; i < 0x40; i++) {
                if (!(~D_800C6FD0[i] & 0x100) && D_800C6A60[i].f8 != -1 && D_800C6A60[i].f8 < dist)
                    dist = D_800C6A60[i].f8;
            }
        }
        dist += dist >> 2;
    } else {
        if (id != 0xFF) {
            if (D_800C6A60[id].f8 != -1)
                dist = D_800C6A60[id].f8;
        } else {
            for (i = 2; i < 0x20; i++) {
                if (D_800C6A60[i].f8 != -1 && D_800C6A60[i].f8 < dist)
                    dist = D_800C6A60[i].f8;
            }
        }
        if (dist < 0x3000)
            dist = 0x4000;
        else if (dist < 0x6000)
            dist = 0x8000;
        else
            dist = 0x10000;
    }
    d = D_800C6D60.f1C;
    dist = (d + dist) >> 1;
    if (dist & 1) {
        if (d < dist)
            dist++;
        else
            dist--;
    }
    if (dist < 0x2000)
        dist = 0x2000;
    if (dist > 0x40000)
        dist = 0x40000;
    D_800C6D60.f1C = dist;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003D458);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003D5C0);

void func_8003D9C8(void)
{
    func_8003DA08();
    if (D_800C6D60.f1C <= 0x8000)
        func_8003DCF0();
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003DA08);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003DCF0);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_800399D4", D_80023DEC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003DE5C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003DFF8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003E274);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003E69C);

int func_8003EC0C(void *st, short *out, unsigned short *in)
{
    int r1, r2, s, d;

    r1 = (*(int *)st >> 23) + 0x80;
    r2 = (-((int *)st)[2] >> 23) + 0x80;
    if (r1 >= 0x100) r1 = 0xFF;
    if (r1 < 0) r1 = 0;
    if (r2 >= 0x100) r2 = 0xFF;
    if (r2 < 0) r2 = 0;
    out[0] = r1 - in[0];
    out[1] = r2 - in[1];
    s = out[0];
    if (s < 0) return -1;
    d = out[1];
    if (d < 0) return -1;
    if (s >= 0x80) return -1;
    if (d >= 0x80) return -1;
    return 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003ECBC);

void func_8003EF40(void)
{
    if (D_800BCE60->f3AA == 5 || D_800BCE60->f3AA == 6 || D_800BCE60->f3AA == 9
        || (func_8003A5C0() == 1 && (D_800BCE60->f3AB == 5 || D_800BCE60->f3AB == 6 || D_800BCE60->f3AB == 9))) {
        D_800C6D60.f10 = 1;
    } else {
        D_800C6D60.f10 = 0;
    }
    func_8003F2CC();
    func_80040A24();
}

void func_8003EFE0(Unk80063E4C *arg0)
{
    func_8003F018();
    func_8003F520();
    func_80040E70();
    func_8003F054();
}

void func_8003F018(void)
{
    int *p = D_800BCFB8;
    Unk800BCE60 *q = D_800BCE60;
    int *r;
    int t;

    p[5] = 0;
    p[4] = 0;
    p[3] = 0;
    p[2] = 0;
    t = *(int *)((char *)q + 4);
    r = p + t;
    D_800BCFBC = *r;
}

void func_8003F054(void)
{
    u_long *ot = D_800BCE54->f10;
    s32 i;

    for (i = 0; i < D_800BCFB8[2]; i++)
        addPrim(ot, &((Unk800BCFBC *)D_800BCFBC)->f8[i]);
    for (i = 0; i < D_800BCFB8[3]; i++)
        addPrim(ot, &((Unk800BCFBC *)D_800BCFBC)->f408[i]);
    for (i = 0; i < D_800BCFB8[4]; i++)
        addPrim(ot, &((Unk800BCFBC *)D_800BCFBC)->f1008[i]);
    for (i = 0; i < D_800BCFB8[5]; i++)
        addPrim(ot, &((Unk800BCFBC *)D_800BCFBC)->f1508[i]);
    addPrim(ot, D_800BCFBC);
}

void func_8003F284(void)
{
    s32 i;

    for (i = 0; i < 0x40; i++) {
        Unk800C67A0 *p = D_800C67A0[i];
        if (p != 0) {
            p->f0 = 0;
            p->f1 = 0;
            p->f6 = 0;
            p->f8 = 0;
            p->fA = 0;
        }
    }
}

void func_8003F2CC(void)
{
    Unk800C6D60 *c;
    Unk800C6D60 *d;
    u8 *u;
    Unk800C67A0 *o;
    Unk800C6ED0 *e;
    s32 i;

    c = &D_800C6D60;
    c->f12 = 0xFF;
    i = 2;
    d = c;
    u = &D_800BCEC9;
    for (; i < 0x40; i++) {
        o = D_800C67A0[i];
        e = D_800C6ED0[i];
        if (o == 0)
            continue;
        o->f0 = 0;
        if (e == 0)
            continue;
        if (~*(s32 *)D_800BCE5C[i] & 0x4000)
            continue;
        if (!(D_800C6FD0[i] & 0x1000))
            continue;
        if (o->f2 == 0)
            continue;
        if (~e->f20 & 0x20000)
            continue;
        if (~*(s32 *)e & 1)
            continue;
        o->f0 = 1;
        if (c->fE == i) {
            o->f0 = 2;
            if (!(~*(s32 *)D_800BCE5C[i] & 0x40))
                continue;
            if (!(*(s32 *)e & 8))
                continue;
            if (!(D_800C6FD0[i] & 0x4000))
                continue;
            if (!(~*(s32 *)D_800BCEB4 & 4))
                continue;
            if (d->f10 != 0)
                continue;
            if (o->f1 == 0 || D_800BCEC9 != i) {
                o->f1 = func_800409D4(i);
            } else if (u[-1] == 2) {
                o->f0 = 3;
                d->f12 = i;
            } else if (u[-1] == 0) {
                o->f1 = 0;
            }
        } else {
            if (o->f1 != 0 && D_800BCEC9 == i)
                o->f1 = func_80040A18(o->f1);
        }
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003F520);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003FA80);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8003FD48);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_800401AC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80040530);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80040740);

void func_8004084C(s32 arg0, s32 arg1, s32 arg2)
{
    Unk800B10CC *t = &D_800B10DC[arg0];
    Unk800BCFBC_1008 *p;

    if (t->f2 != 0) {
        p = &((Unk800BCFBC *)D_800BCFBC)->f1008[D_800BCFB8[4]];
        p->f4 = 0;
        p->f5 = 0x83;
        p->f6 = 0;
        p->f8 = arg1 - t->f2 - 2;
        p->fA = arg2;
        p->fC = t->f0;
        p->fD = t->f1;
        p->f10 = t->f2;
        p->f12 = t->f3;
        D_800BCFB8[4]++;
    }
}

void func_80040900(s32 arg0, s32 arg1, s32 arg2)
{
    Unk800B10CC *t = &D_800B1234[arg0];
    Unk800BCFBC_1008 *p;

    if (t->f2 != 0) {
        p = &((Unk800BCFBC *)D_800BCFBC)->f1008[D_800BCFB8[4]];
        p->f4 = 0;
        p->f5 = 0x83;
        p->f6 = 0;
        p->f8 = arg1 + 2;
        p->fA = arg2;
        p->fC = t->f0;
        p->fD = t->f1;
        p->f10 = t->f2;
        p->f12 = t->f3;
        D_800BCFB8[4]++;
    }
}

void func_800409AC(void)
{
    D_800BCECC = 0xA0;
    D_800BCECE = 0x78;
    D_800BCEC8 = 0;
    D_800BCEC9 = 0;
    D_800BCECA = 0x40;
}

s32 func_800409D4(s32 arg0)
{
    if (D_800BCEC8 == 0) {
        D_800BCEC8 = 1;
        D_800BCECC = 0xA0;
        D_800BCECE = 0x78;
        D_800BCEC9 = arg0;
        D_800BCECA = 2;
        return 1;
    } else {
        return 0;
    }
}

s32 func_80040A18(s32 arg0)
{
    D_800BCEC8 = 0;
    return 0xFF;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80040A24);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80040E70);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80041120);

void func_800413FC(Unk80063E4C *arg0)
{
    func_800414A4();
    if ((D_800BCE54->f4 & 4) && (~D_800BCE60->f0 & 0x20000000))
        func_80042544(arg0);
    if (D_800BCE54->f4 & 0x2C00)
        func_800428F8();
    func_80041794(D_800BCFD6);
    func_80041ADC();
    func_800414D8();
}

void func_800414A4(void)
{
    int *p = D_800BCFC4;
    Unk800BCE60 *q = D_800BCE60;
    int *r;
    int t;

    p[3] = 0;
    p[2] = 0;
    t = *(int *)((char *)q + 4);
    r = p + t;
    D_800BCFC8 = *r;
}

void func_800414D8(void)
{
    u_long *ot = D_800BCE54->f10;
    char *p = (char *)D_800BCFC8;

    addPrim(ot, p);
    if (D_800BCFD4.f0) {
        addPrim(ot, p + 0x14);
        addPrim(ot, p + 0x28);
        addPrim(ot, p + 0x48);
        addPrim(ot, p + 0x58);
        addPrim(ot, p + 0x38);
        addPrim(ot, p + 0x60);
    }
}

void func_80041640(void)
{
    D_800BCFD4.f0 = 0;
    D_800BCFD0 = 0;
    D_800BCFD6 = 0;
}

void func_80041654(void)
{
    if (D_800BCFD4.f0 != 2)
        D_800BCFD4.f0 = 1;
}

u8 func_80041670(void)
{
    return D_800BCFD4.f0;
}

void func_8004167C(void)
{
    if (D_800BCFD4.f0 == 2)
        D_800BCFD4.f0 = 3;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80041698);

void func_80041794(s32 arg0)
{
    Unk800BCFAC_C0C *r;
    Unk800BCFE4_C00 *q;
    s32 a;
    s32 b;
    s32 t;

    r = (Unk800BCFAC_C0C *)D_800BCFC8;
    r->f4 = D_800C6D60.fB;
    r->f5 = D_800C6D60.fC;
    b = 0x140 - arg0;
    r->f6 = D_800C6D60.fD;
    r->f8 = 0x10F - arg0;
    r->fA = 0xE;
    r->fC = (arg0 != 0) ? 0x78 : 0xAA;
    r = (Unk800BCFAC_C0C *)(D_800BCFC8 + 0x14);
    r->f4 = D_800C6D60.fB;
    r->f5 = D_800C6D60.fC;
    r->f6 = D_800C6D60.fD;
    r->f8 = b;
    r->fA = 0xE;
    t = 0;
    if (arg0 >= 0xF)
        t = arg0 - 0xE;
    a = 0x14E - arg0;
    q = (Unk800BCFE4_C00 *)(D_800BCFC8 + 0x28);
    q->f8 = a;
    q->fA = 0xE;
    q->fC = t;
    q->fE = 3;
    q->f4 = D_800C6D60.f8;
    q->f5 = D_800C6D60.f9;
    q->f6 = D_800C6D60.fA;
    q = (Unk800BCFE4_C00 *)(D_800BCFC8 + 0x38);
    q->f4 = 0;
    q->f5 = 0;
    q->f6 = 0;
    q->f8 = 0x149 - arg0;
    q->fA = 0x11;
    q->fC = t + 5;
    q->fE = 0x22;
    q = (Unk800BCFE4_C00 *)(D_800BCFC8 + 0x48);
    q->f8 = a;
    q->fA = 0x33;
    q->fC = t;
    q->fE = 3;
    q->f4 = D_800C6D60.f8;
    q->f5 = D_800C6D60.f9;
    q->f6 = D_800C6D60.fA;
}

void func_80041900(void)
{
    D_800C7170.f3 = 0xFF;
    D_800C7170.f4 = 0xFF;
    D_800C7170.f2 = 0;
    D_800C7170.f0 = 0;
}

s32 func_80041920(s32 arg0, s32 arg1, s32 arg2)
{
    Unk800C7170 *p;

    if (arg0 == 0) {
        func_8004197C(1);
    } else {
        p = &D_800C7170;
        arg0--;
        if (p->f3 != arg0) {
            p->f2 = 1;
            D_800C7170.f0 = 0;
            p->f8 = arg1;
            p->fA = arg2;
            p->f3 = arg0;
        }
    }
}

void func_8004197C(s32 arg0)
{
    Unk800C7170 *p = &D_800C7170;
    s32 v = p->f2;

    D_800C7170.f0 = 0;
    if (v != 0) {
        if (arg0 == 1)
            p->f2 = 3;
        else
            p->f2 = 0;
        D_800C7170.f3 = 0xFF;
    }
}

s32 func_800419C0(void)
{
    Unk800C7170 *p;
    s32 v;

    if (D_800BCE60->f0 & 0x20000000)
        return 0;
    p = &D_800C7170;
    switch (p->f2) {
    case 0:
        return 0;
    case 1:
        v = p->f0;
        if (v == 0) {
            p->f6 = 0x2B;
            p->f7 = 6;
        } else if (v == 1) {
            p->f6 = 0xC;
            p->f7 = 0x29;
        } else if (v == 2) {
            p->f6 = 0x15;
            p->f7 = 0x14;
        } else if (v == 3) {
            p->f6 = 0x2B;
            p->f7 = 0x29;
            p->f2 = 2;
        }
        D_800C7170.f0++;
        break;
    case 2:
        break;
    case 3:
        p->f6 = 0x2B;
        p->f7 >>= 2;
        if (p->f7 == 0)
            p->f2 = 0;
        break;
    }
    return 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80041ADC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80041F88);

void func_80042524(void)
{
    D_800C7180.f0 = -1;
    D_800C7180.f4 = 0;
    D_800C7180.f8.f0 = 0;
    D_800C7180.fC.f0 = 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80042544);

void func_8004287C(s32 arg0)
{
    Unk800C7180 *p = &D_800C7180;
    Unk800C7180_8 *q;
    Unk800B149C *t;
    s32 v, v2;

    if (D_800C7180.f0 == -1 || arg0 < D_800C7180.f0) {
        t = &D_800B149C[arg0];
        D_800C7180.f0 = arg0;
        p->f4 = t->f0;
        p->f8.f0 = 1;
        v = t->f2;
        q = &p->f8;
        q->f2 = 0;
        q->f1 = v;
        p->fC.f0 = 1;
        v2 = t->f3;
        q = &p->fC;
        q->f2 = 0;
        q->f1 = v2;
    }
}

void func_800428EC(void)
{
    D_800BCFD8.f0 = 0;
}

void func_800428F8(void)
{
    func_80041F88(&D_800BCFD8);
}

void func_8004291C(s32 arg0)
{
    Unk800BCFD8 *p;

    D_800BCFD8.f0 = 1;
    p = &D_800BCFD8;
    p->f1 = arg0 + 12;
    p->f2 = 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80042938);

void func_80042B20(Unk80063E4C *arg0)
{
    Unk800B1FC4 *r = &D_800B1FC4[D_800BCEA8];
    u8 m;

    func_80042BF4();
    if (!(func_8006CB30() & 0x240)) {
        m = r->f0;
        if (m == 0 || m == 1) {
            func_80042D98(arg0);
        } else if (m == 2 || m == 3) {
            func_8004357C(arg0);
        } else if (m == 5 || m == 6) {
            func_80043BF0(arg0);
        } else if (m == 4) {
            func_80043BF8(arg0);
        }
    }
    func_80042C2C();
}

void func_80042BF4(void)
{
    int *p = D_800BCFE0;
    Unk800BCE60 *q = D_800BCE60;
    int *r;
    int t;

    p[4] = 0;
    p[3] = 0;
    p[2] = 0;
    t = *(int *)((char *)q + 4);
    r = p + t;
    D_800BCFE4 = *r;
}

void func_80042C2C(void)
{
    u_long *ot = D_800BCE54->f10;
    s32 i;

    for (i = 0; i < D_800BCFE0[2]; i++)
        addPrim(ot, &((Unk800BCFE4 *)D_800BCFE4)[i]);
    for (i = 0; i < D_800BCFE0[3]; i++)
        addPrim(ot, &((Unk800BCFE4_0C00 *)D_800BCFE4)->fC00[i]);
    for (i = 0; i < D_800BCFE0[4]; i++)
        addPrim(ot, &((Unk800BCFE4_1400s *)D_800BCFE4)->f1400[i]);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80042D98);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8004357C);

void func_80043BF0(Unk80063E4C *arg0)
{
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80043BF8);

void func_80043E0C(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Unk800BCFE4 *p = &((Unk800BCFE4 *)D_800BCFE4)[D_800BCFE0[2]];
    s32 t = *(s32 *)&D_800BCE54->fC; /* FAKE(var): read as a word before the stores; in place it is read as a byte after them */
    /* FAKE(var): the three words go through a walking pointer; as members
       their stores sink below the reload of the count. */
    s32 *q;

    p->f4 = 0;
    p->f6 = 0;
    p->f5 = ((t + arg3) & 0xF) << 4;
    q = p->f8;
    *q++ = arg0;
    *q++ = arg1;
    *q = arg2;
    D_800BCFE0[2]++;
}

void func_80043E74(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Unk800BCFE4 *p = &((Unk800BCFE4 *)D_800BCFE4)[D_800BCFE0[2]];
    s32 *q;

    p->f4 = 0;
    p->f5 = 0xFF;
    p->f6 = 0;
    q = p->f8;
    *q++ = arg0;
    *q++ = arg1;
    *q = arg3;
    D_800BCFE0[2]++;
    p++;
    p->f4 = 0;
    p->f5 = 0xFF;
    p->f6 = 0;
    q = p->f8;
    *q++ = arg0;
    *q++ = arg2;
    *q = arg3;
    D_800BCFE0[2]++;
}

void func_80043EFC(s32 arg0, s16 arg1, s16 arg2)
{
    s8 *t = D_800B14F8[arg0];
    Unk800BCFE4_1400 *p = (Unk800BCFE4_1400 *)(D_800BCFE4 + 0x1400 + D_800BCFE0[4] * 20);
    Unk800BCFE4_C00 *q;

    p->f8 = arg1;
    p->fA = arg2;
    p->fC = arg1 + t[0];
    p->fE = arg2 + t[1];
    p->f10 = arg1 + t[2];
    p->f12 = arg2 + t[3];
    D_800BCFE0[4]++;
    q = (Unk800BCFE4_C00 *)(D_800BCFE4 + 0xC00 + D_800BCFE0[3] * 16);
    q->f4 = 0;
    q->f5 = 0xFF;
    q->f6 = 0;
    q->f8 = arg1 + t[4];
    q->fA = arg2 + t[5];
    q->fC = arg1 + t[6];
    q->fE = arg2 + t[7];
    D_800BCFE0[3]++;
}

s32 func_80044034(s32 arg0)
{
    Unk800BCE4C *e = D_800BCE5C[arg0];
    Unk800BCEC0 *p = &D_800BCEC0[arg0];

    p->f80.vz = -e->f18.vz;
    if (p->f80.vz != 0)
        return 1;
    p->f80.vx = -e->f18.vx;
    return p->f80.vx != 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8004409C);

s32 func_80044188(s32 arg0, VECTOR *arg1, s16 arg2, SVECTOR *arg3)
{
    Unk800BCE4C *e = D_800BCE5C[arg0];
    Unk800BCEC0 *p = &D_800BCEC0[arg0];

    if (arg2 < 0x80)
        return 0;
    arg3->vx = func_80030D54(-arg1->vy, arg1->vz);
    arg3->vy = func_80030D54(arg1->vx, arg1->vz);
    if (arg2 < 0x300) {
        arg3->vz = -e->f18.vz;
    } else if (arg2 >= 0x1FFF) {
        arg3->vz = 0;
    } else {
        arg3->vz = func_80030D54(arg1->vx, -arg1->vy);
        if (arg3->vx < 0) {
            if (arg3->vx >= -0x3FF) {
                if (arg3->vy < 0x200) {
                    if (arg3->vy >= -0x1FF)
                        arg3->vz += 0x2000;
                }
            }
        }
        arg3->vz &= 0x3FFF;
        arg3->vx &= 0x3FFF;
        if (arg3->vz >= 0x2000)
            arg3->vz -= 0x4000;
        if (arg3->vx >= 0x2000)
            arg3->vx -= 0x4000;
    }
    p->f80.vz = arg3->vz;
    if ((u16)(arg3->vz + 0x7F) < 0xFF) {
        p->f80.vx = arg3->vx;
        if ((u16)(arg3->vx + 0x7F) < 0xFF)
            p->f80.vy = arg3->vy;
    }
    return 1;
}

s32 func_80044360(s32 arg0, VECTOR *arg1)
{
    Unk800BCE4C *e = D_800BCE5C[arg0];
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    s32 ang;
    s32 lim;

    p->f80.vz = -e->f18.vz;
    if (p->f80.vz != 0)
        return 1;
    ang = func_80030D54(-((arg1->vy - e->f8.vy) >> 12), 0x800);
    lim = D_800BCEF8[arg0].f14->f16;
    if (lim == 0)
        lim = 0xE38;
    if (ang > lim)
        ang = lim;
    lim = -lim;
    if (ang < lim)
        ang = lim;
    if (ang > 0 && ang < 8)
        ang = 8;
    if (ang < 0 && ang > -8)
        ang = -8;
    p->f80.vx = ang - e->f18.vx;
    return 1;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80044474);

void func_8004463C(unsigned short *a0)
{
    if ((short)a0[0] >= 0x1001) {
        a0[0] = 0x2000 - (short)a0[0];
        a0[1] = a0[1] + 0x2000;
        a0[2] = a0[2] + 0x2000;
    }
    if ((short)a0[0] < -0x1000) {
        a0[0] = -0x2000 - (short)a0[0];
        a0[1] = a0[1] + 0x2000;
        a0[2] = a0[2] + 0x2000;
    }
    if ((short)a0[1] >= 0x2000) {
        a0[1] = a0[1] - 0x4000;
    }
    if ((short)a0[1] < -0x2000) {
        a0[1] = a0[1] + 0x4000;
    }
    if ((short)a0[2] >= 0x2000) {
        a0[2] = a0[2] - 0x4000;
    }
    if ((short)a0[2] < -0x2000) {
        a0[2] = a0[2] + 0x4000;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_8004470C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800399D4", func_80044884);

s32 func_800449DC(s32 arg0, s32 arg1)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    Unk800BCF24 *e = D_800BCEF8[arg0].f14;

    if (arg1 == 0) {
        p->f6 = 0;
    } else if (arg1 > 0) {
        if (arg1 < e->f1E)
            p->f6 = arg1;
        else
            p->f6 = e->f1E;
    } else {
        if (-e->f1E >= arg1)
            p->f6 = -e->f1E;
        else
            p->f6 = arg1;
    }
    return p->f6;
}

void func_80044A6C(s32 arg0)
{
    Unk800BCE4C *e = D_800BCE5C[arg0];
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    Unk800C6ED0 *q = D_800C6ED0[arg0];
    s32 v;

    if (q != 0 && q->f4 < 0x4000) {
        if (p->f80.vx >= 0x800)
            e->f5 |= 8;
        {
            s32 w = p->f80.vz;
            if (w < 0)
                w = -w;
            if (w >= 0x1000)
                e->f5 |= 8;
        }
        if (p->f80.vx == 0 && p->f80.vz == 0)
            e->f5 &= ~8;
    } else {
        e->f5 &= ~8;
    }
    v = func_80044884(arg0, p->f80.vx);
    if (v != 0) {
        e->f30.vx = v;
        e->f54 |= 0x800000;
        p->f80.vx -= v;
    }
    v = func_8004470C(arg0, p->f80.vz);
    if (v != 0) {
        e->f18.vz += v;
        p->f80.vz -= v;
    }
    v = func_800449DC(arg0, p->f80.vy);
    if (v != 0) {
        e->f30.vy = v;
        e->f54 |= 0x800000;
        p->f80.vy -= v;
    }
    func_8004463C((unsigned short *)&e->f18);
}
