#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libpress.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/stdio.h"

/* Used by this file alone; defined in another (a common in commons.c). */
s32 D_800BD004;
s32 D_800BD028;
Unk800BCD8C *D_800BCD8C;
unsigned char D_800BCFF0;
unsigned char D_800BCFF1;
int D_800BCFF4;
/* The targets are small-data objects: at -G8 they must be reachable with a
   single $gp-relative instruction, so they need sized declarations (a plain
   `extern` declaration is not placed in small data by this compiler). */
short D_800BCFFC[3];
short D_800BD008;
extern char D_800B23D8[];
extern char D_800B2328[];
Unk800BD048 *D_800BD048;
s32 D_800BD01C;
Unk800BCEC0 *D_800BCEC0;
Unk800BCEAC *D_800BCEAC;
Unk800BD030 *D_800BD030;
Unk800BCEFC *D_800BCEFC;
Unk800BD020 *D_800BD020;
Unk800BCEB4 *D_800BCEB4;
Unk800BCEF8 *D_800BCEF8;
Unk800BCEB0 *D_800BCEB0;
extern Unk800B29F4 *D_800B29F4[];
Unk800BD044 *D_800BD044;
extern RECT D_800BCD98[];
extern u16 *D_800B2334[];
s32 D_800BCEA8;
extern Unk800BCF50 *D_800BCF50;
Unk800BD034 *D_800BD034;
s32 D_800BD024;
Unk800BD030_0 *D_800BD02C;
extern u8 D_800BCE8E;
extern u8 D_800C70D0[];
extern char D_80024370[];
Unk800BCE48 *D_800BCE48;
RECT D_800BD038;
extern char D_80024384[];
extern Unk800C67A0 *D_800C67A0[];
extern s32 D_800BCE80;
s32 D_800BD040;
Unk800BCD94 *D_800BCD94;
extern s16 D_800104AC[];
extern u8 D_800B2024[];
extern s32 D_800B2048[];
extern s32 D_800B2060[];
extern Unk800BCE94 D_800BCE94;
extern char D_800C77E0[];
u8 D_800BCEF0;
Unk800BCEB8 *D_800BCEB8;
extern Unk800C6E90 *D_800C6E90[];
extern char D_800B20A8[];
extern Unk80050FA8 *D_800C7110[];
extern unsigned char D_800B20C8[];
extern unsigned char D_800B20CC[];

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004DC38);

s32 func_8004E060(void)
{
    s32 i;
    Unk800B1FC4 *r = &D_800B1FC4[D_800BCEA8];
    for (i = 0; i < 2; i++) {
        s32 n = r->f2[i];
        if (n != 0) {
            Unk800BCEC0 *p = &D_800BCEC0[n];
            u8 c = D_800BCEF8[n].f30->f0;
            p->f1D = 0;
            p->f1E = 0;
            p->f38 = 0;
            p->f3D = 0xFF;
            p->f3C = 0xFF;
            p->f0 |= 0x200000;
            p->f1C = c;
        }
    }
}

void func_8004E0FC(s32 arg0)
{
    D_800BCE5C[arg0]->f0 |= 0x10000;
}

void func_8004E124(s32 arg0)
{
    Unk800BCE4C *o = D_800BCE5C[arg0];
    Unk800BCF00 *q = D_800BCEF8[arg0].fC;
    Unk800BCF2C *c = D_800BCEF8[arg0].f10;
    s32 *f = &D_800C6FD0[arg0];
    *f |= 1;
    if (q->f1C & 1) {
        *f |= 0x100;
    }
    if (q->f1C & 2) {
        *f |= 0x200;
    }
    if (q->f1C & 4) {
        *f |= 0x80000;
    }
    if (c->f7 != 0) {
        *f |= 0x1000;
    }
    if (c->f8 != 0) {
        *f |= 0x2000;
    }
    if (c->f6 & 2) {
        *f |= 0x4000;
    }
    if (c->f6 & 1) {
        *f |= 0x8000;
    }
    if (c->fA == 0) {
        *f |= 0x10;
    }
    if (c->f3 != 0xFF) {
        *f |= 0x800000;
    }
    if (c->f4 == 0) {
        *f |= 0x400;
    }
    if ((*f & 0x1000) && o->f48 != 0) {
        *f |= 0x800;
    }
    func_8004EBA4(arg0, c);
    func_8004ECC4(arg0, c);
    if (c->f9 == 1) {
        o->f0 |= 0x800;
    } else if (c->f9 == 2) {
        o->f0 |= 0x1000;
    }
    if (c->fC != -1) {
        o->f4A = c->fC;
        o->f0 |= 0x200;
    } else {
        o->f4A = 0;
    }
    if (c->fE != -1) {
        o->f4C = c->fE;
        o->f0 |= 0x400;
    } else {
        o->f4C = 0;
    }
}

void func_8004E3A8(void)
{
    s32 i;
    Unk800BCE4C *o;
    Unk800BCF04 *q;
    Unk800BCF2C *c;
    Unk800BCEFC *r;
    for (i = 0; i < 0x20; i++) {
        o = D_800BCE4C[i];
        o->f0 = i + 0x20;
        D_800C6FD0[i + 0x20] = 0;
    }
    for (i = 0; i < D_800BCEF0; i++) {
        o = D_800BCE4C[i];
        r = &D_800BCEFC[i];
        q = r->f8;
        c = r->fC;
        o->f0 |= 0x4000;
        D_800C67A0[i + 0x20] = func_80027410(0xC);
        D_800C6ED0[i + 0x20] = func_80027410(0x28);
        func_8004D800(i + 0x20);
        if (q->f0 == 0) {
            o->f0 |= 0x40;
        } else if (q->f0 == 1) {
            o->f0 |= 0x80;
        } else if (q->f0 == 2) {
            o->f0 |= 0x100;
        }
        o->f54 = 0;
        o->f5 = 0;
        *(Unk80071770 *)&o->f8 = *(Unk80071770 *)&q->f4; /* FAKE(expr): the position and the angles are copied as one 24-byte record */
        if (q->f2 == 0xFF) {
            o->f4 = 0;
        } else {
            o->f4 = q->f2;
        }
        if (q->f1F == 1) {
            o->f5 |= 2;
        }
        o->f6 = 0;
        o->f48 = q->f1;
        o->f4E = c->f0;
        o->f20.vx = 0;
        o->f20.vy = 0;
        o->f20.vz = 0;
        o->f30.vx = 0;
        o->f30.vy = 0;
        o->f30.vz = 0;
        o->f38.vx = 0;
        o->f38.vy = 0;
        o->f38.vz = 0;
        o->f54 = 0x80000000;
        D_800C6ED0[i + 0x20]->f4 = func_80083DFC(&o->f8, &D_800BCE5C[0]->f8);
        o->f58 = 0;
        o->f59 = 0;
        o->f5A = 0;
        o->f5B = 0xFF;
        o->f5C = 0;
        o->f60 = 0;
        o->f64 = 0;
        o->f68 = 1;
    }
}

void func_8004E620(void)
{
    s32 i;
    u8 v = D_800B2024[D_800BCE54->f8];
    s32 m = v;
    s32 h = v & 0xF0;
    for (i = 0; i < 0x20; i++) {
        Unk800BCE4C *o = D_800BCE5C[i + 0x20];
        if ((~o->f0 & 0x4000) == 0 && o->f4E > 0) {
            Unk800BCF04 *q = D_800BCEFC[i].f8;
            if (q->f1D == m || q->f1D == h) {
                func_8004E900(i);
            }
            if (q->f1E == m || q->f1E == h) {
                func_8004E94C(i);
            }
        }
    }
    if (D_800BCE60->f38C == 0xD && D_800BCE54->f8 == 0) {
        func_80053B5C();
    }
    if (D_800BCE60->f38C == 0x15 && D_800BCE54->f8 == 1) {
        func_80053B78();
    }
    if (D_800BCE60->f38C == 0x2B && D_800BCE54->f8 == 0) {
        func_80053BA0();
    }
    if (D_800BCE60->f38C == 0x37 && D_800BCE54->f8 == 0) {
        func_800539D0();
    }
    func_80051824();
}

s32 func_8004E80C(void)
{
    s32 i;
    Unk800B1FC4 *r = &D_800B1FC4[D_800BCEA8];
    s32 t = 0x10;
    if (r->f0 != 5 && r->f0 != 6) {
        return 0;
    }
    for (i = 0; i < 0x20; i++) {
        Unk800BCE4C *o = D_800BCE5C[i + 0x20];
        if ((~o->f0 & 0x4000) == 0 && o->f4E > 0) {
            s32 c = D_800BCEFC[i].f8->f1D;
            if (c != 0x11) {
                if (c != t) {
                    continue;
                }
            }
            func_8004E900(i);
        }
    }
}

void func_8004E900(s32 arg0)
{
    Unk800BCF04 *q = D_800BCEFC[arg0].f8;
    Unk800BCE4C *p = D_800BCE5C[arg0 + 0x20];
    if (q->f2 != 0xFF) {
        p->f0 |= 0x10000;
    }
}

void func_8004E94C(s32 arg0)
{
    s32 *f = &D_800C6FD0[arg0 + 0x20];
    Unk800BCE4C *o = D_800BCE5C[arg0 + 0x20];
    Unk800BCF04 *q = D_800BCEFC[arg0].f8;
    Unk800BCF2C *c = D_800BCEFC[arg0].fC;
    *f |= 1;
    if (q->f1C & 1) {
        *f |= 0x100;
    }
    if (q->f1C & 2) {
        *f |= 0x200;
    }
    if (c->f7 != 0) {
        *f |= 0x1000;
    }
    if (c->f8 != 0) {
        *f |= 0x2000;
    }
    if (c->f6 & 2) {
        *f |= 0x4000;
    }
    if (c->f6 & 1) {
        *f |= 0x8000;
    }
    if (c->fA == 0) {
        *f |= 0x10;
    }
    if (c->f3 != 0xFF) {
        *f |= 0x800000;
    }
    if (c->f4 == 0) {
        *f |= 0x400;
    }
    if (*f & 0x1000) {
        *f |= 0x800;
    }
    func_8004EBA4(arg0 + 0x20, c);
    func_8004ECC4(arg0 + 0x20, c);
    if (c->f9 == 1) {
        o->f0 |= 0x800;
    } else if (c->f9 == 2) {
        o->f0 |= 0x1000;
    }
    if (c->fC != -1) {
        o->f4A = c->fC;
        o->f0 |= 0x200;
    } else {
        o->f4A = 0;
    }
    if (c->fE != -1) {
        o->f4C = c->fE;
        o->f0 |= 0x400;
    } else {
        o->f4C = 0;
    }
}

s32 func_8004EBA4(s32 arg0, Unk800BCF2C *arg1)
{
    Unk800C67A0 *q = D_800C67A0[arg0];
    Unk800BCE4C *o;
    if (q == 0) {
        return -1;
    }
    o = D_800BCE5C[arg0];
    if (arg1->f7 == 0) {
        q->f2 = 0;
    } else if ((~arg1->f6 & 2) == 0) {
        if (arg1->f4 == 0) {
            q->f2 = 1;
        } else if (arg1->f4 == 1) {
            q->f2 = 2;
        }
    } else {
        q->f2 = 3;
    }
    if (arg1->f5 == 1) {
        q->f2 |= 0x80;
    }
    q->f4 = arg1->f3;
    q->f3 = o->f48;
    if (D_800C6FD0[arg0] & 0x100) {
        q->f5 = 1;
    } else if (o->f0 & 0x40) {
        q->f5 = 3;
    } else if (o->f0 & 0x100) {
        q->f5 = 2;
    } else {
        q->f5 = 0;
    }
}

s32 func_8004ECC4(s32 arg0, Unk800BCF2C *arg1)
{
    Unk800C6A60 *p = &D_800C6A60[arg0];
    if (arg1->f5 == 1) {
        p->f0 |= 0x10;
    }
    if (arg1->f4 == 0) {
        p->f1 = 0;
    } else if (arg1->f4 == 1) {
        p->f1 = 1;
    }
    if (D_800C6FD0[arg0] & 0x100) {
        p->f2 = 1;
    } else if (D_800BCE5C[arg0]->f0 & 0x40) {
        p->f2 = 2;
    } else if (D_800BCE5C[arg0]->f0 & 0x100) {
        p->f2 = 3;
    } else {
        p->f2 = 0;
    }
}

void func_8004ED9C(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    Unk800BCE4C *o = D_800BCE5C[p->f3F];
    if (p->f3E == 0) {
        p->f3E = 1;
    }
    p->f68.f0.vx = o->f8.vx + o->f38.vx;
    p->f68.f0.vy = o->f8.vy + o->f38.vy;
    p->f68.f0.vz = o->f8.vz + o->f38.vz;
    p->f68.f10 = o->f18;
    func_800505DC(arg0, &p->f68.f0);
    p->f63 = 4;
    p->f61 = 4;
}

void func_8004EE68(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    Unk800BCE4C *o = D_800BCE5C[arg0];
    Unk800BCE4C *t = D_800BCE5C[p->f3F];
    if (p->f3E == 0) {
        p->f3E = 1;
    }
    func_800451AC(&t->f8, &p->f44, &p->f68.f0);
    func_800505DC(arg0, &p->f68.f0);
    if (p->f88 < 0x2000) {
        D_800C6FD0[arg0] |= 0x20;
        p->f63 = 0;
    } else {
        p->f63 = 4;
    }
    if ((~o->f0 & 0x40) && p->f3F == 0) {
        p->f61 = 4;
    } else {
        p->f61 = 7;
    }
}

void func_8004EF80(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    Unk800BCE4C *o = D_800BCE5C[p->f3F];
    if (p->f3E == 0) {
        p->f3E = 1;
    }
    func_800451AC(&o->f8, &p->f44, &p->f68.f0);
    func_800505DC(arg0, &p->f68.f0);
    if (p->f88 < 0x2000) {
        p->f63 = 7;
    } else {
        p->f63 = 4;
    }
    p->f61 = 5;
}

void func_8004F034(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    Unk800BCE4C *o = D_800BCE5C[p->f3F];
    if (p->f3E == 0) {
        p->f3E = 1;
    }
    p->f68.f0 = o->f8;
    func_800505DC(arg0, &p->f68.f0);
    p->f63 = 4;
    p->f61 = 6;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004F0C8);

void func_8004F4D8(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    if (p->f3E == 0) {
        p->f3E = 1;
        p->f68.f0 = p->f44;
        func_800505DC(arg0, &p->f68.f0);
        p->f61 = 0;
    }
    if (p->f0 & 0x2000000) {
        p->f63 = 5;
    } else {
        p->f63 = 0;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004F570);

s32 func_8004FB28(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    if (p->f3E == 0) {
        p->f3E = 1;
        p->f63 = 0x1E;
    } else if (p->f0 & 0x400000) {
        p->f3D = 0xFF;
    }
    if (p->f64 == 0) {
        p->f61 = 2;
    } else {
        p->f61 = 0;
    }
}

void func_8004FBA4(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    if (p->f3E == 0) {
        p->f3E = 1;
        p->f63 = 0x1F;
        return;
    }
    if (p->f0 & 0x400000) {
        p->f3D = 0xFF;
    }
}

void func_8004FC04(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    Unk800BCE4C *o = D_800BCE5C[arg0];
    if (p->f3E == 0) {
        s32 k = D_800BCEF8[arg0].f14->f0;
        if (k == 1 || k == 3) {
            p->f63 = 0x2B;
        } else if (o->f48 == 0x1A) {
            p->f63 = 0x2A;
        } else if (o->f48 == 0x2C) {
            p->f63 = 0x28;
        } else {
            p->f63 = rand() % 3 + 0x28;
        }
        p->f3E = 1;
    }
    p->f61 = 9;
}

void func_8004FCF0(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    if (p->f3E == 0) {
        p->f3E = 1;
        p->f63 = 0x19;
    }
    p->f61 = 9;
}

void func_8004FD38(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    Unk800BCE4C *o = D_800BCE5C[arg0];
    if (p->f3E == 0) {
        p->f3E = 1;
        o->f8.vy -= 0x1000000;
        p->f63 = 0x1A;
    }
    p->f61 = 9;
}

s32 func_8004FD9C(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    Unk800BCE4C *o = D_800BCE5C[arg0];
    if (p->f3E == 0) {
        s32 k = 0;
        s32 n = func_80048A80();
        if (n != -1 && D_800BCE5C[n]->f8.vx < 0) {
            k = 3;
        }
        k += rand() % 3;
        o->f8.vx = D_800B2048[k];
        o->f8.vz = D_800B2060[k];
        o->f18.vx = 0x1000;
        o->f18.vy = 0x2000;
        o->f18.vz = 0;
        p->f3E = 1;
    }
    if (p->f3E == 1) {
        p->f61 = 9;
        p->f63 = 0x1A;
        if (o->f8.vy < -0x1400000) {
            p->f3E = 2;
        }
    }
    if (p->f3E == 2) {
        p->f61 = 0;
        p->f63 = 0;
        if (o->f8.vz < -0x20000000) {
            p->f3E = 3;
            p->f68.f0.vx = o->f8.vx;
            p->f68.f0.vy = -0x19000000;
            p->f68.f0.vz = -0x39000000;
        }
    }
    if (p->f3E == 3) {
        p->f61 = 0;
        p->f63 = 5;
        if (o->f8.vy < -0x19000000) {
            p->f3E = 4;
            func_80054EBC(D_800BCEAC->f148[0]);
        }
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004FF88);

void func_800500EC(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    if (p->f3E == 0) {
        p->f63 = 0x1B;
        p->f61 = 9;
        p->f3E = 1;
    }
}

void func_80050134(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    if (p->f3E == 0) {
        p->f80.vx = 0;
        p->f80.vy = 0;
        p->f80.vz = 0;
        p->f3E = 1;
    }
    p->f61 = 8;
    p->f63 = 0;
}

void func_80050184(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    s32 v = p->f3E;
    if (v == 0) {
        s32 m = D_800BCE60->f38C;
        p->f63 = 0x32;
        if (m == 7) {
            p->f40 = 0x96;
        } else if (m == 0x1F) {
            p->f40 = 0x168;
        } else if (m == 0x29) {
            if (arg0 == 2) {
                p->f40 = 0xF0;
            } else {
                p->f40 = 0x1A4;
            }
        } else if (m == 0x32) {
            p->f40 = 0xD2;
        } else {
            p->f40 = 0x28;
        }
        p->f3E = 1;
    } else if (v == 1) {
        if (p->f40 == 0) {
            p->f3E = 2;
        }
    } else if (v == 2) {
        p->f63 = 0x34;
        p->f68.f0.vy = 0;
        p->f68.f0.vx = 0;
        if (D_800BCE60->f38C == 0x1F) {
            p->f68.f0.vz = 0x200000;
        } else {
            p->f68.f0.vz = 0x800000;
        }
        p->f3E = 3;
    } else if (p->f0 & 0x400000) {
        p->f3D = 0xFF;
        D_800BCEF8[arg0].f24 = -1;
    }
    p->f61 = 9;
    if (p->f40 > 0) {
        p->f40--;
    }
}

void func_800502D4(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    s32 v = p->f3E;
    if (v == 0) {
        p->f63 = 0;
        if (D_800BCE54->f4 & 0x800) {
            p->f40++;
        }
        if (p->f40 > 0x96) {
            p->f3E = 1;
        }
    } else if (v == 1) {
        p->f63 = 0xC;
        p->f68.f10.vz = 0x800;
        p->f68.f10.vx = 0x400;
        p->f68.f10.vy = 0;
        p->f3E = 2;
    } else if (v == 2) {
        if (p->f0 & 0x400000) {
            p->f3E = 3;
        }
    } else if (v == 3) {
        p->f63 = 0;
    }
    if (D_800BCE54->f4 & 0x800) {
        Unk800BCF24 *e = (Unk800BCF24 *)D_800C6ED0[arg0];
        if (e->f4 <= 0x1000 || (e->f0 & 2)) {
            if (!(D_800BCEB4->f8 & 0xF)) {
                if (D_800BCE60->f38C == 7) {
                    func_8004291C(7);
                } else if (D_800BCE60->f38C == 0x2C) {
                    func_8004291C(8);
                } else {
                    func_8004291C(6);
                }
            }
            D_800BCEB4->fA = 1;
            D_800BCEB4->f8++;
        } else {
            D_800BCEB4->fA = 0;
            D_800BCEB4->f8--;
        }
    }
    if ((D_800BCE54->f4 & 0x2000) && D_800BCEB4->f2F == 1 && !(*(s32 *)&D_800BCE54->fC & 0xF)) {
        if (D_800BCE60->f38C == 7) {
            func_8004291C(0xF);
        } else if (D_800BCE60->f38C == 0x2C) {
            func_8004291C(0x10);
        } else {
            func_8004291C(0xE);
        }
    }
    p->f61 = 8;
}

void func_80050534(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    s32 v = p->f3E;
    if (v == 0) {
        p->f63 = 0;
        p->f3E = 1;
    } else if (v == 1) {
        p->f63 = 0xC;
        p->f68.f10.vz = -0x800;
        p->f68.f10.vx = 0x800;
        p->f68.f10.vy = 0;
        p->f3E = 2;
    } else if (v == 2) {
        if (p->f0 & 0x400000) {
            p->f3E = 3;
        }
    } else if (v == 3) {
        p->f63 = 0;
    }
    p->f61 = 8;
}

void func_800505DC(s32 arg0, VECTOR *arg1)
{
    s32 v;
    func_80050690(arg0, arg1);
    v = D_800BCEB0->f10 + 0x4000000;
    if (arg1->vx < v) {
        arg1->vx = v;
    }
    v = D_800BCEB0->f14 - 0x4000000;
    if (v < arg1->vx) {
        arg1->vx = v;
    }
    v = D_800BCEB0->f18 + 0x4000000;
    if (arg1->vz < v) {
        arg1->vz = v;
    }
    v = D_800BCEB0->f1C - 0x4000000;
    if (v < arg1->vz) {
        arg1->vz = v;
    }
}

void func_80050690(s32 arg0, VECTOR *arg1)
{
    s32 v;
    v = D_800BCEF8[arg0].f18->f8;
    if (v < arg1->vy) {
        arg1->vy = v;
    }
    v = D_800BCEF8[arg0].f18->f4;
    if (arg1->vy < v) {
        arg1->vy = v;
    }
}

void func_800506F8(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    p->f3D = 0;
    p->f63 = 0;
}

s32 func_80050720(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    s32 k = p->f60;
    if (k == 0xFF) {
        p->f3D = 0;
        p->f3F = k;
        p->f44 = p->f20;
        if (p->f0 & 0x2000000) {
            return 1;
        }
        p->f60 = func_80046124(arg0);
        if (p->f60 == k) {
            return 1;
        }
        p->f3D = 1;
        p->f44.vz = 0;
        p->f44.vy = 0;
        p->f44.vx = 0;
        p->f3F = p->f60;
        return 1;
    }
    if (p->f3C == 0) {
        return 1;
    }
    if (p->f3C == 1) {
        if (!(p->f0 & 0x1000000)) {
            if (p->fA0 < D_800BCEF8[arg0].f1C->f8) {
                p->f3D = 4;
            }
            return 1;
        }
    } else if (p->f3C == 4) {
        if (!(p->f0 & 0x1000000)) {
            if (D_800BCEF8[arg0].f1C->f8 < p->fA0) {
                p->f3D = 1;
            }
            return 1;
        }
    }
    p->f60 = func_800464B0(arg0);
    p->f3D = 0;
    p->f3F = 0xFF;
    p->f44 = p->f20;
    return 1;
}

s32 func_800508D0(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    s32 t = p->f1F;
    s32 k;
    s32 j;
    if (D_800BCE5C[t]->f4E <= 0) {
        p->f1C = 0xFF;
        return 0;
    }
    if (p->f1C == 4 && p->f3C == 2 && (p->f0 & 0x2000000) && p->f3F == t) {
        return 1;
    }
    if (!(p->f0 & 0x1000000)) {
        k = p->f60;
        if (k == 0xFF) {
            if (p->f1C == 2) {
                p->f60 = func_800463B8(arg0, p->f1F);
            }
            j = p->f60;
            if (j == k) {
                p->f60 = func_80046124(arg0);
                if (p->f60 == j) {
                    func_80050AC0(arg0);
                    return 1;
                }
            }
            p->f3D = 1;
            p->f44.vx = 0;
            p->f44.vy = 0;
            p->f44.vz = 0;
            p->f3F = p->f60;
            return 1;
        }
        if (p->f3C == 1) {
            if (p->fA0 < D_800BCEF8[arg0].f1C->f8) {
                p->f3D = 4;
            }
            return 1;
        }
        if (p->f3C == 4) {
            if (D_800BCEF8[arg0].f1C->f8 < p->fA0) {
                p->f3D = 1;
            }
            return 1;
        }
        if (p->f3C == 2) {
            return 1;
        }
    }
    p->f60 = func_800464B0(arg0);
    func_80050AC0(arg0);
    return 1;
}

void func_80050AC0(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    p->f3F = p->f1F;
    if (p->f3D != 2) {
        s32 k = p->f1C;
        p->f3D = 2;
        if (k == 2) {
            p->f44.vx = 0;
            p->f44.vy = ((rand() & 0x1FF) - 0x100) << 7;
            p->f44.vz = 0x1000000;
        } else if (k == 4) {
            s32 y, z;
            p->f44.vx = D_800104AC[((arg0 & 0xF) << 10) & 0x3FFF] << 7;
            y = (rand() & 0x1FF) - 0x100;
            z = D_800104AC[(((arg0 & 0xF) << 10) & 0x3FFF) + 0x1000];
            p->f44.vy = y << 7;
            p->f44.vz = z << 7;
        }
    }
}

s32 func_80050BB4(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    s32 t = p->f1F;
    s32 n;
    if (D_800BCE5C[t]->f4E <= 0) {
        p->f1C = 0xFF;
        return 0;
    }
    p->f3F = t;
    p->f60 = p->f1F;
    D_800C6FD0[arg0] |= 0x10000;
    n = p->f38;
    if (n == 0) {
        p->f3D = 1;
        p->f44.vx = 0;
        p->f44.vy = 0;
        p->f3F = p->f1F;
        if (p->f1D == 0) {
            p->f1D = 1;
            p->f44.vz = *(s32 *)&D_800BCE54->fC << 13;
        } else {
            p->f1D = 0;
            p->f44.vz = (*(s32 *)&D_800BCE54->fC * 2 - 20000) << 12;
        }
        p->f38++;
        return 1;
    }
    if (n == D_800BCEF8[arg0].f18->f14) {
        p->f3D = 0;
        p->f44 = D_800BCE5C[0]->f8;
        p->f38++;
        return 1;
    }
    if (p->f3C == 1) {
        if (p->fA0 < D_800BCEF8[arg0].f1C->f8) {
            p->f3D = 4;
        }
        p->f38++;
        return 1;
    }
    if (p->f3C == 4) {
        if (D_800BCEF8[arg0].f1C->f8 < p->fA0) {
            p->f3D = 1;
        }
        p->f38++;
        return 1;
    }
    if (p->f3C == 0) {
        return 1;
    }
    p->f3D = 1;
    p->f44.vx = 0;
    p->f44.vy = 0;
    p->f3F = p->f1F;
    if (p->f1D == 0) {
        p->f1D = 1;
        p->f44.vz = *(s32 *)&D_800BCE54->fC << 13;
    } else {
        p->f1D = 0;
        p->f44.vz = (*(s32 *)&D_800BCE54->fC * 2 - 20000) << 12;
    }
    p->f38 = 0;
    return 1;
}

s32 func_80050DE8(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    Unk80050FA8 *tbl = D_800C7110[D_800BCEF8[arg0].f30->f2];
    Unk80050FA8 *e;
    Unk800BCE4C *o;
    Unk800BCE4C *pl;
    if (p->f1D == 0) {
        p->f38 = 0;
        p->f1D = 1;
        func_80050FA8(p, &tbl[p->f38]);
        return 1;
    }
    o = D_800BCE5C[arg0];
    pl = D_800BCE5C[0];
    if (o->f48 == 0x2C && pl->f4E < 0) {
        p->f63 = 0x32;
        p->f61 = 9;
        return 0;
    }
    arg0 = p->f0; /* FAKE(var): the flags share the parameter's variable; a local of their own swaps two registers */
    e = &tbl[p->f38];
    if (!(arg0 & 0x400000)) {
        switch (e->f3) {
        case 1:
            if (p->f88 < e->f4) {
                p->f0 = arg0 | 0x400000;
            }
            break;
        case 2:
            if (p->f66 >= e->f4) {
                p->f0 = arg0 | 0x400000;
            }
            break;
        }
        if (!(p->f0 & 0x400000)) {
            goto end; /* FAKE(goto): skips the advance when the step has not ended; an if around the advance re-tests the flag */
        }
    }
    p->f38++;
    func_80050FA8(p, &tbl[p->f38]);
    if (p->f63 == 0xFF) {
        p->f1C = p->f63;
        return 0;
    }
    p->f0 &= ~0x400000;
end:
    p->f3D = 0xD;
    return 1;
}

s32 func_80050FA8(Unk800BCEC0 *arg0, Unk80050FA8 *arg1)
{
    arg0->f63 = arg1->f1;
    arg0->f68 = arg1->f8;
    if (arg0->f63 == 0x32 || arg0->f63 == 0x33) {
        arg0->f61 = 9;
    } else {
        arg0->f61 = 0;
    }
}

s32 func_80051010(s32 arg0)
{
    VECTOR v;
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    Unk800BCE4C *o = D_800BCE5C[arg0];
    Unk800C6E90 *tbl;
    Unk800C6E90 *a;
    Unk800C6E90 *b;
    s32 n;
    s32 f;
    s32 dx;
    s32 dy;
    s32 dz;
    if (D_800BCE60->f38C == 3) {
        o->f5 |= 8;
    }
    tbl = D_800C6E90[D_800BCEF8[arg0].f30->f2];
    n = p->f38 / 8;
    f = p->f38 % 8;
    a = &tbl[n];
    b = &tbl[n + 1];
    if (b->f0 == -1) {
        p->f1C = 0xFF;
        return 0;
    }
    v = o->f8; /* never read again */
    o->f38.vx = (b->f0 - a->f0) * f / 8 + a->f0 - o->f8.vx;
    o->f38.vy = (b->f4 - a->f4) * f / 8 + a->f4 - o->f8.vy;
    o->f38.vz = (b->f8 - a->f8) * f / 8 + a->f8 - o->f8.vz;
    dx = b->fC - a->fC;
    dy = b->fE - a->fE;
    dz = b->f10 - a->f10;
    if ((dy & 0x3FFF) > 0x1C00 && (dy & 0x3FFF) < 0x2400) {
        if (dy > 0) {
            dy -= 0x2000;
        } else {
            dy += 0x2000;
        }
        dx = 0x2000 - b->fC - a->fC;
        dz = b->f10 + a->f10 - 0x2000;
    }
    if (dx >= 0x2000) {
        dx -= 0x4000;
    }
    if (dx < -0x2000) {
        dx += 0x4000;
    }
    if (dy >= 0x2000) {
        dy -= 0x4000;
    }
    if (dy < -0x2000) {
        dy += 0x4000;
    }
    if (dz >= 0x2000) {
        dz -= 0x4000;
    }
    if (dz < -0x2000) {
        dz += 0x4000;
    }
    o->f18.vx = a->fC + dx * f / 8;
    o->f18.vy = a->fE + dy * f / 8;
    o->f18.vz = a->f10 + dz * f / 8;
    p->f3D = 0xD;
    p->f63 = 8;
    p->f61 = 9;
    p->f38++;
    return 1;
}

s32 func_80051304(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    s32 k = D_800BCEF8[arg0].f14->f0;
    if (k == 7) {
        p->f3D = 0xE;
    } else if (k == 8) {
        p->f3D = 0xF;
    } else if (k == 6) {
        if (D_800BCE60->f38C == 0x1C) {
            p->f3D = 0x10;
            p->f3F = p->f1F;
        } else if (D_800BCE60->f38C == 0x24) {
            p->f3D = 0x11;
            p->f3F = p->f1F;
        }
    } else if (D_800BCE60->f38C == 6 || D_800BCE60->f38C == 0x37) {
        p->f3D = 0x12;
        p->f3F = p->f1F;
    }
}

s32 func_800513D8(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    s32 v = p->f3D;
    if (v == 0xFF) {
        p->f1C = v;
        return 0;
    }
}

void func_80051414(void)
{
    s32 i;
    for (i = 0; i < 0x20; i++) {
        if ((~D_800BCE4C[i]->f0 & 0xC000) == 0) {
            func_80051A54(i);
        }
    }
    if (D_800BCE60->f38C != 0x29) {
        func_80051840();
    }
}

void func_80051498(void)
{
    s32 i;
    for (i = 0; i < 0x20; i++) {
        s32 j = i + 0x20;
        Unk800BCE4C *o = D_800BCE4C[i];
        o->f0 &= ~0x8000;
        if ((~o->f0 & 0x4000) == 0) {
            s32 f = D_800C6FD0[j];
            if (f & 1) {
                if (f & 0x10) {
                    o->f0 |= 0x8000;
                } else if (D_800C6ED0[j]->f0 & 0x80) {
                    o->f0 |= 0x8000;
                } else if (D_800BCE5C[j]->f4E <= 0) {
                    o->f0 |= 0x8000;
                }
            } else if (f & 2) {
                o->f0 |= 0x8000;
            }
        }
    }
}

void func_8005157C(void)
{
    s32 i;
    s32 m;
    for (i = 0; i < 0x20; i++) {
        Unk800BCE4C *o = D_800BCE4C[i];
        if ((~o->f0 & 0xC000) == 0 && !(D_800C6FD0[i + 0x20] & 0x400000)) {
            if (o->f54 & 0x80000000) {
                o->f8.vx += o->f38.vx;
                o->f8.vy += o->f38.vy;
                o->f8.vz += o->f38.vz;
            }
            o->f54 &= 0xFF000000;
        }
    }
    m = D_800BCE60->f38C;
    if (m == 8) {
        for (i = 0; i < 0x20; i++) {
            Unk800BCE4C *o = D_800BCE4C[i];
            if ((~o->f0 & 0x4000) == 0 && (~D_800C6FD0[i + 0x20] & 1) == 0 && D_800C6ED0[i + 0x20]->f4 <= 0x3000 && o->f48 == 0x41) {
                func_80083CA4(&o->f8, &D_800BCE60->f28[i], 0);
            }
        }
    }
    if (m == 0x30) {
        for (i = 0; i < 0x20; i++) {
            Unk800BCE4C *o = D_800BCE4C[i];
            if ((~o->f0 & 0x4000) == 0 && (~D_800C6FD0[i + 0x20] & 1) == 0 && D_800C6ED0[i + 0x20]->f4 <= 0x3000 && o->f48 == 0x3E) {
                func_80083CA4(&o->f8, &D_800BCE60->f28[i], 1);
            }
        }
    }
}

void func_800517F4(void)
{
    func_80051498();
    func_80051414();
    func_8005157C();
}

void func_80051824(void)
{
    D_800BCFF0 = 255;
    D_800BCFF1 = 255;
    D_800BCFF4 = 0x100000;
}

void func_80051840(void)
{
    s32 i;
    if (D_800BCFF0 != 0xFF && (~D_800BCE54->f4 & 4)) {
        func_8002DDA8(D_800BCFF0);
        D_800BCFF0 = 0xFF;
    }
    D_800BCFF1 = 0xFF;
    D_800BCFF4 = 0x100000;
    for (i = 0; i < 0x20; i++) {
        Unk800BCE4C *o = D_800BCE4C[i];
        if ((~o->f0 & 0xC000) == 0 && (o->f48 == 0x23 || o->f48 == 0x24 || o->f48 == 0x2B)) {
            Unk800BCF24 *e = (Unk800BCF24 *)D_800C6ED0[i + 0x20];
            if (e != 0 && D_800BCFF4 > e->f4) {
                D_800BCFF1 = i + 0x20;
                D_800BCFF4 = e->f4;
            }
        }
    }
    if (D_800BCFF0 != 0xFF && (D_800BCFF1 == 0xFF || D_800BCFF4 >= 0x2000)) {
        func_8002DDA8(D_800BCFF0);
        D_800BCFF0 = 0xFF;
        return;
    }
    if (D_800BCFF1 != 0xFF) {
        s32 k = D_800BCFF0;
        if (k == 0xFF) {
            if (D_800BCFF4 < 0x2000) {
                D_800BCFF0 = func_8002DCB0(0x5C);
            }
            if (D_800BCFF0 == k) {
                return;
            }
        }
        func_8002E6DC(D_800C77E0, &D_800BCE54->f28->f4, &D_800BCE5C[D_800BCFF1]->f8);
        func_8002E67C(D_800BCFF0);
        func_8002E84C(D_800BCFF0, D_800C77E0, 2);
        func_8002E8DC(D_800BCFF0, D_800C77E0);
        func_8002EC48(D_800BCFF0, (s32 *)D_800C77E0);
    }
}

s32 func_80051A54(s32 arg0)
{
    Unk800BCEFC *r = &D_800BCEFC[arg0];
    s32 i = arg0 + 0x20;
    Unk800BCF20 *q = r->f18;
    if (D_800C6FD0[i] & 0x20000) {
        func_80051BA0(arg0);
    }
    if (~D_800C6FD0[i] & 1) {
        func_80052060(arg0);
        return 0;
    }
    if (q != 0 && q->f1 == 1 && q->f3 != 0) {
        D_800C6FD0[i] |= 0x20000;
    }
    func_800520C8(arg0);
    if (~D_800C6FD0[i] & 1) {
        return 0;
    }
    func_800522B0(arg0);
    if (D_800BCE54->f4 == 4 && r->f10 != 0) {
        func_80052FA8(arg0);
    }
}

s32 func_80051BA0(s32 arg0)
{
    Unk800BCE4C *o = D_800BCE4C[arg0];
    Unk800BCEFC *r = &D_800BCEFC[arg0];
    Unk800BCF20 *q = r->f18;
    s32 i = arg0 + 0x20;
    if (q == 0 && q->f2 == 0) {
        return 0;
    }
    o->f5 |= 4;
    o->f6 = (o->f60 << 12) / q->f4[o->f59] + (o->f59 << 12);
    o->f60 += o->f68;
    if (q->f4[o->f59] < o->f60) {
        o->f60 -= q->f4[o->f59];
        o->f59++;
    } else if (o->f60 < 0) {
        o->f59--;
        if (o->f59 >= 0) {
            o->f60 = q->f4[o->f59];
        }
    }
    if (o->f59 == q->f3 - 1) {
        if (q->f2 == 1) {
            D_800C6FD0[i] &= ~0x20000;
        } else if (q->f2 == 2) {
            D_800C6FD0[i] &= ~0x20000;
            func_80051F88(arg0);
        } else if (q->f2 == 3) {
            o->f59 = 0;
            o->f60 = 0;
        } else {
            s8 n = q->f3 - 2;
            o->f59 = n;
            o->f60 = q->f4[n];
            o->f68 = -1;
        }
    }
    if (o->f59 < 0) {
        if (q->f2 == 4) {
            D_800C6FD0[i] &= ~0x20000;
        }
        if (q->f2 == 5) {
            D_800C6FD0[i] &= ~0x20000;
            func_80051F88(arg0);
        } else {
            o->f59 = 0;
            o->f60 = 0;
            o->f68 = 1;
        }
    }
}

s32 func_80051E34(s32 arg0)
{
    Unk800BCE4C *o = D_800BCE4C[arg0];
    s32 i = arg0 + 0x20;
    Unk800BCF20 *q;
    D_800C6FD0[i] &= ~0x20000;
    o->f6 = 0;
    o->f5 &= ~4;
    o->f54 &= ~0x80000000;
    q = D_800BCEFC[arg0].f18;
    if (q == 0) {
        return 0;
    }
    if (q->fE == 0xFE) {
        func_80051F88(arg0);
    } else if (q->fE != 0xFF) {
        o->f0 |= 0x10000;
        o->f4 = q->fE;
    }
    if (q->fF != 0xFF) {
        func_80048AD4(q->fF);
    }
    if (q->f1 == 3 && q->f3 != 0) {
        D_800C6FD0[i] |= 0x20000;
    }
    func_80052000(arg0);
}

void func_80051F88(s32 arg0)
{
    Unk800BCE4C *o = D_800BCE4C[arg0];
    s32 i;
    o->f0 &= ~0x10000;
    i = arg0 + 0x20;
    o->f0 &= ~0x8000;
    o->f0 &= ~0x400;
    D_800C6FD0[i] = (D_800C6FD0[i] & 0xFF000000) | 4;
    D_800C70D0[i] = 0x96;
}

s32 func_80052000(s32 arg0)
{
    Unk800BCE4C *o = D_800BCE4C[arg0];
    Unk800BCF20 *q = D_800BCEFC[arg0].f18;
    if (q != 0) {
        VECTOR *v = &o->f8;
        s32 n = q->f0;
        if (n != 0) {
            return func_8008130C(v, (n & 0x7F) - 1);
        }
    }
    return 0;
}

void func_80052060(s32 arg0)
{
    Unk800BCEFC *r = &D_800BCEFC[arg0];
    Unk800BCE4C *o = D_800BCE4C[arg0];
    if (r->f14->f0 == 6 && o->f58 == 0) {
        func_80051F88(arg0);
    }
}

s32 func_800520C8(s32 arg0)
{
    Unk800BCE4C *o = D_800BCE4C[arg0];
    s32 i = arg0 + 0x20;
    if (~D_800C6FD0[i] & 1) {
        return 0;
    }
    if (o->f4E <= 0) {
        o->f0 &= ~0x200;
        if (D_800C6FD0[i] & 0x100) {
            D_800BCEB4->f20++;
        }
        if (D_800C6FD0[i] & 0x200) {
            D_800BCEB4->f21++;
        }
        if ((D_800C6FD0[i] & 0x800) && !(o->f50 & 0x3F) && (~o->f0 & 0x40)) {
            if (D_800BCE60->f39D & 1) {
                func_800797FC(o->f0);
            }
            if (D_800BCE60->f38C == 0x16 && o->f48 == 0x46) {
                func_8004CEB0(0x2E);
            } else if (o->f0 & 0x80) {
                func_8004CEB0(7);
            }
        }
        func_80048758(i);
        D_800C6FD0[i] = (D_800C6FD0[i] & 0xFF000000) | 2;
        func_80051E34(arg0);
        if (D_800BCEFC[arg0].f1C != 0) {
            func_80054EBC((u8 *)D_800BCEFC[arg0].f1C);
        }
    }
}

s32 D_800BCFF8;
void func_80076FA4(void);
s32 func_80052D70(VECTOR *, VECTOR *, VECTOR *);
extern VECTOR D_800B2078[];
u_long *func_8008FC9C(u_long *ot, u_long *buf, int a);

/* What Unk800BCEFC.f14 points to, as func_800522B0 reads it: a movement kind and its parameters. */
typedef struct {
    u8 f0;
    char pad1;
    u16 f2;
    s32 f4;
    s32 f8;
    s32 fC[3];
    s32 f18[3];
    s32 f24[3];
} Unk800522B0;

/* PROTO: early exit returns zero, normal path has no result. Caller ignores it. */
s32 func_800522B0(s32 arg0)
{
    Unk800BCEFC *e = &D_800BCEFC[arg0];
    Unk800BCE4C *o = D_800BCE4C[arg0];
    Unk800522B0 *q = (Unk800522B0 *)e->f14;
    VECTOR a;
    VECTOR b;
    VECTOR out;
    VECTOR b5;
    VECTOR out5;
    VECTOR b6;
    VECTOR out6;
    VECTOR v;
    s32 i;
    s32 r;
    s32 best;
    Unk800BCE4C *p;

    if (D_800C6FD0[arg0 + 0x20] & 0x400000) {
        return 0;
    }
    switch (q->f0) {
    case 0:
        o->f38.vx = 0;
        o->f38.vy = 0;
        o->f38.vz = 0;
        break;
    case 1:
        o->f38.vx = (q->f8 * D_800104AC[q->f2 & 0x3FFF]) >> 14;
        o->f38.vy = 0;
        o->f38.vz = (D_800104AC[(q->f2 & 0x3FFF) + 0x1000] * q->f8) >> 14;
        break;
    case 2:
        o->f38.vx = 0;
        o->f38.vy = q->f4;
        o->f38.vz = 0;
        break;
    case 3:
        if (o->f58 == 0 || o->f58 == 3) {
            o->f38.vy -= 0x100;
        } else {
            o->f38.vy += 0x100;
        }
        o->f5C++;
        if (o->f5C == 0x40) {
            o->f58++;
            if (o->f58 == 4) {
                o->f58 = 0;
            }
            o->f5C = 0;
        }
        o->f38.vx = 0;
        o->f38.vz = 0;
        break;
    case 4:
        if (o->f58 == 0) {
            a = o->f8;
            b.vx = q->fC[0];
            b.vy = q->fC[1];
            b.vz = q->fC[2];
        } else if (o->f58 == 1) {
            a = o->f8;
            b.vx = q->f18[0];
            b.vy = q->f18[1];
            b.vz = q->f18[2];
        } else {
            if (o->f58 != 2 && D_800BCE60->f38C == 0x2B) {
                a.vx = q->f18[0];
                a.vy = q->f18[1];
                a.vz = q->f18[2];
            } else {
                a = o->f8;
            }
            b.vx = q->f24[0];
            b.vy = q->f24[1];
            b.vz = q->f24[2];
        }
        {
        s32 r = func_80052D70(&a, &b, &out);
        if (o->f58 < 3 && r < q->f8) {
            o->f58++;
        }
        if (D_800BCE60->f38C == 0x2B && o->f58 == 3 && r == 0) {
            if ((o->f0 & 0x40) && (~D_800BD004 & 0x40)) {
                func_80054EBC(D_800BCEAC->f148[0]);
                D_800BD004 |= 0x40;
            } else if ((o->f0 & 0x80) && (~D_800BD004 & 0x80)) {
                func_80054EBC(D_800BCEAC->f148[1]);
                D_800BD004 |= 0x80;
            }
        }
        o->f38.vx = (q->f8 * out.vx) >> 14;
        o->f38.vy = (q->f8 * out.vy) >> 14;
        o->f38.vz = (q->f8 * out.vz) >> 14;
        }
        break;
    case 5:
        if (o->f58 == 0) {
            b5.vx = q->fC[0];
            b5.vy = q->fC[1];
            b5.vz = q->fC[2];
        } else if (o->f58 == 1) {
            b5.vx = q->f18[0];
            b5.vy = q->f18[1];
            b5.vz = q->f18[2];
        }
        if (func_80052D70(&o->f8, &b5, &out5) < q->f8) {
            if (o->f58 == 0) {
                o->f58 = 1;
            } else {
                o->f58 = 0;
            }
        }
        o->f38.vx = (q->f8 * out5.vx) >> 14;
        o->f38.vy = (q->f8 * out5.vy) >> 14;
        o->f38.vz = (q->f8 * out5.vz) >> 14;
        break;
    case 6:
        o->f5 |= 4;
        if (o->f58 == 0) {
            o->f38.vx = 0;
            o->f38.vy = q->f4;
            o->f38.vz = 0;
            if (o->f8.vy - q->fC[1] >= -0x100000) {
                o->f6 = 0x3000;
            }
            if (o->f8.vy >= q->fC[1]) {
                o->f8.vy = q->fC[1];
                o->f6 = 0x1000;
                o->f58 = 1;
                o->f60 = 0;
            }
        } else if (o->f58 == 1) {
            if (o->f60 < 0x20) {
                o->f6 = 0x2000;
            } else if (o->f60 < 0x40) {
                o->f6 = 0x3000;
            } else {
                o->f58 = 2;
                o->f68 = 0x200;
            }
            o->f60++;
        } else if (o->f58 == 2) {
            if (q->fC[1] < o->f8.vy) {
                o->f8.vy = q->fC[1];
            }
            b6.vx = q->fC[0];
            b6.vy = q->fC[1];
            b6.vz = q->fC[2];
            r = func_80052D70(&o->f8, &b6, &out6);
            if ((~D_800BCEB4->f0 & 0x40) && r == 0) {
                func_80054EBC(D_800BCEAC->f148[0]);
                D_800BCEB4->f0 |= 0x40;
            }
            o->f38.vx = (q->f8 * out6.vx) >> 14;
            o->f38.vy = (q->f8 * out6.vy) >> 14;
            o->f38.vz = (q->f8 * out6.vz) >> 14;
            if ((s16)o->f6 == 0x4000) {
                o->f68 = -0x200;
            } else if ((s16)o->f6 == 0x2000) {
                o->f68 = 0x200;
            }
            o->f6 += o->f68;
        }
        break;
    case 7:
        v.vx = D_800BCE5C[0]->f8.vx >> 12;
        v.vy = D_800BCE5C[0]->f8.vy >> 12;
        v.vz = D_800BCE5C[0]->f8.vz >> 12;
        if (v.vx > -0x5000 && v.vx < -0x4800 && v.vy > -0x400 && v.vz < -0x1800 && v.vz > -0x5800) {
            if (~o->f5 & 4) {
                D_800C6FD0[arg0 + 0x20] |= 0x20000;
            }
        }
        break;
    case 8:
        if (o->f8.vz - D_800BCE5C[0]->f8.vz < q->fC[0]) {
            if (~o->f5 & 4) {
                D_800C6FD0[arg0 + 0x20] |= 0x20000;
            }
        }
        break;
    case 9:
        p = D_800BCE5C[0];
        if (arg0 == 0) {
            best = 0x7FFFFFFF;
            for (i = 0; i < 3; i++) {
                s32 d = func_80083DFC(&D_800B2078[i], &p->f8);
                if (d < best) {
                    best = d;
                    D_800BD008 = i;
                }
                if (D_800BCFFC[i] > 0 && (D_800BCE54->fC & 1)) {
                    D_800BCFFC[i]--;
                }
            }
            if (D_800BCFFC[D_800BD008] > 0 && best < 0x4000) {
                D_800BCFFC[D_800BD008] -= 0x10;
            }
            if (D_800BCFFC[D_800BD008] < 0) {
                D_800BCFFC[D_800BD008] = 0;
            }
            if (D_800BCE54->f4 == 4) {
                if (best < 0x3000) {
                    D_800BCEB4->f0 |= 8;
                    D_800BCE54->f14 = func_8008FC9C(D_800BCE54->f10, D_800BCE54->f14, D_800BCFF8);
                    if (D_800BCFF8 < 0x400) {
                        D_800BCFF8 += 0x10;
                    }
                    if ((D_800BCE54->fC & 0x1F) == 0) {
                        func_80076FA4();
                    }
                } else {
                    D_800BCEB4->f0 &= ~8;
                    D_800BCFF8 -= 0x40;
                    if (D_800BCFF8 < 0) {
                        D_800BCFF8 = 0;
                    }
                    if (D_800BCFF8 > 0) {
                        D_800BCE54->f14 = func_8008FC9C(D_800BCE54->f10, D_800BCE54->f14, D_800BCFF8);
                    }
                }
            }
        }
        o->f5 |= 4;
        o->f4 = D_800BCEFC[arg0].f8->f2 + (3 - (D_800BCFFC[D_800BD008] >> 12)) * 2;
        o->f6 = D_800BCFFC[D_800BD008] & 0xFFF;
        o->f8.vx = D_800B2078[D_800BD008].vx + ((arg0 & 1) << 24) - 0x800000;
        o->f8.vy = D_800B2078[D_800BD008].vy;
        o->f8.vz = D_800B2078[D_800BD008].vz - ((arg0 >> 1) << 24) + 0x800000;
        break;
    }
}

s32 func_80052D70(VECTOR *arg0, VECTOR *arg1, VECTOR *arg2)
{
    VECTOR d;
    VECTOR m;
    s32 sh = 0;
    s32 len;
    d.vx = arg1->vx - arg0->vx;
    d.vy = arg1->vy - arg0->vy;
    d.vz = arg1->vz - arg0->vz;
    m.vx = abs(d.vx);
    m.vy = abs(d.vy);
    m.vz = abs(d.vz);
    if (m.vx < 0x1000 && m.vy < 0x1000 && m.vz < 0x1000) {
        arg2->vx = 0;
        arg2->vy = 0;
        arg2->vz = 0;
        return 0;
    }
    while (1) {
        if (m.vx < 0x4000 && m.vy < 0x4000 && m.vz < 0x4000) {
            break;
        }
        sh++;
        m.vx >>= 1;
        m.vy >>= 1;
        m.vz >>= 1;
    }
    len = SquareRoot0(m.vx * m.vx + m.vy * m.vy + m.vz * m.vz);
    d.vx >>= sh;
    d.vy >>= sh;
    d.vz >>= sh;
    arg2->vx = (d.vx << 14) / len;
    arg2->vy = (d.vy << 14) / len;
    arg2->vz = (d.vz << 14) / len;
    return len << sh;
}

s32 func_80052FA8(s32 arg0)
{
    Unk800BCF28 *c = D_800BCEFC[arg0].f10;
    Unk800BCE4C *o = D_800BCE4C[arg0];
    s32 i;
    s32 k;
    u32 d;
    s32 r;
    if (c->f0 == 0) {
        return 0;
    }
    if (D_800BCE60->f38C == 0xC && o->f48 == 0x36) {
        s32 x = o->f8.vx;
        if (x >= -0x1B000000 && x <= -0x19000000) {
            return 0;
        }
        if (x >= -0x14000000 && x <= -0x10000000) {
            return 0;
        }
        if (x >= -0x7000000 && x <= -0x5000000) {
            return 0;
        }
        if (x >= 0x800000 && x <= 0x3800000) {
            return 0;
        }
    }
    k = o->f5B;
    i = arg0 + 0x20;
    if (k == 0xFF) {
        o->f5B = func_80046124(i);
        if (o->f5B == k) {
            if (o->f0 & 0x80) {
                o->f5B = 0;
            }
            if (o->f5B == k) {
                return 0;
            }
        }
    }
    if (o->f5B == 0) {
        d = D_800C6ED0[i]->f4;
    } else {
        Unk800BCE4C *t = D_800BCE5C[o->f5B];
        if (~D_800C6FD0[o->f5B] & 1) {
            o->f5B = 0xFF;
        }
        d = abs((o->f8.vx - t->f8.vx) >> 12) + abs((o->f8.vy - t->f8.vy) >> 12) + abs((o->f8.vz - t->f8.vz) >> 12);
    }
    if (c->f4 < d) {
        o->f5B = func_800464B0(i);
        return 0;
    }
    if (c->f0 & 0x10) {
        r = func_800535D4(arg0, d);
    } else {
        r = func_80053214(arg0, d);
    }
    if (r != 0) {
        o->f5B = func_800464B0(i);
    }
    return r;
}

s32 func_80053214(s32 arg0, s32 arg1)
{
    VECTOR d;
    Unk800BCF28 *c = D_800BCEFC[arg0].f10;
    Unk800BCE4C *o = D_800BCE4C[arg0];
    Unk800BCE4C *t = D_800BCE5C[o->f5B];
    s32 n;
    s32 spread;
    s32 a;
    o->f6C.f0 = o->f8;
    o->f84 = t->f8;
    n = arg1 / 144;
    o->f84.vx += t->f38.vx * n;
    o->f84.vy += t->f38.vy * n;
    o->f84.vz += t->f38.vz * n;
    o->f84.vy -= (n * 0x29D * n) >> 1;
    d.vx = (o->f84.vx - o->f8.vx) >> 12;
    d.vy = (o->f84.vy - o->f8.vy) >> 12;
    d.vz = (o->f84.vz - o->f8.vz) >> 12;
    func_80031BB4(&d, &o->f6C.f10);
    if (D_800BCE60->f394 == 0 && (o->f0 & 0x80)) {
        spread = 0x258;
    } else if (c->f1 == 0) {
        spread = 0;
    } else if (c->f1 == 1) {
        spread = 0xC8;
    } else {
        spread = 0x258;
    }
    if (spread * 2 != 0) {
        o->f6C.f10.vx += rand() % (spread * 2) - spread;
        o->f6C.f10.vy += rand() % (spread * 2) - spread;
    }
    a = o->f6C.f10.vx - o->f18.vx;
    if (a > 0x1000) {
        a = 0x2000 - a;
    } else if (a < -0x1000) {
        a = -0x2000 - a;
    }
    if (a < c->f8) {
        return 1;
    }
    if (c->fA < a) {
        return 1;
    }
    a = (o->f6C.f10.vy - o->f18.vy) & 0x3FFF;
    if (a < c->fC) {
        a += 0x4000;
    }
    if (c->fE < a) {
        return 1;
    }
    if (o->f5A == 0) {
        if (o->f64 % c->f10 == 0) {
            func_8006B034(o->f0, &o->f6C, D_800B20A8, c->f0 - 1);
        }
        if (o->f64 >= c->f12) {
            o->f5A = 1;
            o->f64 = 0;
        }
    } else if (o->f64 >= c->f14) {
        o->f5A = 0;
        o->f64 = 0;
    }
    o->f64++;
    return 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_800535D4);

void func_800539D0(void)
{
    int i;
    int s0, s1, s2;

    for (i = 0; i < 4; i++) {
        s0 = D_800B20C8[i];
        s1 = s0 + 1;
        if (rand() & 1) {
            func_80053B24(s0, s1);
        }
    }
    for (i = 0; i < 6; i++) {
        s0 = D_800B20CC[i];
        s1 = s0 + 1;
        s2 = s0 + 2;
        switch (rand() % 6) {
        case 0:
            break;
        case 1:
            func_80053B24(s1, s2);
            break;
        case 2:
            func_80053B24(s0, s1);
            break;
        case 3:
            func_80053B24(s0, s1);
            func_80053B24(s1, s2);
            break;
        case 4:
            func_80053B24(s1, s2);
            func_80053B24(s0, s1);
            break;
        case 5:
            func_80053B24(s0, s2);
            break;
        }
    }
}

void func_80053B24(s32 arg0, s32 arg1)
{
    Unk800BCF20 *t = D_800BCEFC[arg0].f18;
    D_800BCEFC[arg0].f18 = D_800BCEFC[arg1].f18;
    D_800BCEFC[arg1].f18 = t;
}

void func_80053B5C(void)
{
    D_800BCFFC[2] = 0x4000;
    D_800BCFFC[1] = 0x4000;
    D_800BCFFC[0] = 0x4000;
    D_800BD008 = 0;
}

void func_80053B78(void)
{
    func_80054EBC(D_800BCEAC->f148[0]);
}

void func_80053BA0(void)
{
    D_800BD004 = 0;
}

void func_80053BAC(void)
{
    D_800BCEB0 = (Unk800BCEB0 *)((char *)D_800BCF50 + D_800BCF50->f10);
    D_800BCEB4 = func_80027410(0x40);
    D_800BCEB4->f0 = 0;
    D_800BCEB4->f4 = 0;
    D_800BCEB4->f8 = 0;
    D_800BCEB4->fA = 0;
    D_800BCEB4->fB = 0;
    D_800BCEB4->fC = 0;
    D_800BCEB4->f10 = 0;
    D_800BCEB4->f14 = 0;
    D_800BCEB4->f1C = 0;
    D_800BCEB4->f18 = 0;
    D_800BCEB4->f1A = 0;
    D_800BCEB4->f1D = 0;
    D_800BCEB4->f1E = 0;
    D_800BCEB4->f1F = 0;
    D_800BCEB4->f20 = 0;
    D_800BCEB4->f21 = 0;
    D_800BCEB4->f22 = 0;
    D_800BCEB4->f23 = 0;
    D_800BCEB4->f3D = 0;
    D_800BCEB4->f24 = 0;
    D_800BCEB4->f25 = 0;
    D_800BCEB4->f26 = 0;
    D_800BCEB4->f27 = 0;
    D_800BCEB4->f28 = 0;
    D_800BCEB4->f29 = 0;
    D_800BCEB4->f2A = 0;
    D_800BCEB4->f2B = 0xFF;
    D_800BCEB4->f2C = func_80056964((char *)(s32)D_800BCE60->f38C);
    D_800BCEB4->f2D = 0;
    D_800BCEB4->f2E = 0;
    D_800BCEB4->f2F = 0;
    D_800BCEB4->f30 = 0;
    D_800BCEB4->f31 = 0;
    D_800BCEB4->f32 = 0;
    D_800BCEB4->f34 = 0;
    D_800BCEB4->f35 = 0;
    D_800BCEB4->f36 = 0;
    D_800BCEB4->f37 = 0;
    D_800BCEB4->f38 = 0;
    D_800BCEB4->f3A = 0;
    D_800BCEB4->f3C = 0;
    D_800BCEB4->f3E = 0;
    D_800BCEB4->f3F = 0;
    func_80054EBC(D_800BCEAC->f0);
}

void func_80053DA0(void)
{
    D_800BCEB4->f10 = 0;
    D_800BCEB4->f1C = D_800BCEB0->f34[D_800BCE54->f8];
    if (D_800BCEB0->f34[D_800BCE54->f8] == 1) {
        D_800BCEB4->f14 = D_800BCEB0->f38[D_800BCE54->f8];
    }
}

void func_80053E08(void)
{
    Unk800BCEAC *p;
    Unk800BCEB8 *b;
    Unk800BCEB8_174 *e;
    Unk800BCEB8_174 *tbl;
    s32 i;
    s32 j;
    u8 k;
    u8 *ptr;
    D_800BCEB8 = (Unk800BCEB8 *)((char *)D_800BCF50 + D_800BCF50->fC);
    p = func_80027410(0x258);
    b = D_800BCEB8;
    D_800BCEAC = p;
    p->f0 = (u8 *)b + D_800BCEB8->f4;
    p->f4 = (u8 *)b + D_800BCEB8->f6;
    for (i = 0; i < 4; i++) {
        p->f8[i] = (u8 *)b + D_800BCEB8->f8[i];
        p->f18[i] = (u8 *)b + D_800BCEB8->f10[i];
        p->f28[i] = (u8 *)b + D_800BCEB8->f18[i];
        p->f38[i] = (u8 *)b + D_800BCEB8->f20[i];
        p->f148[i] = (u8 *)b + D_800BCEB8->fA8[i];
        for (j = 0; j < 16; j++) {
            p->f48[i][j] = (u8 *)b + D_800BCEB8->f28[i][j];
            p->f158[i][j] = D_800BCEB8->fB0[i][j];
        }
    }
    for (i = 0; i < 8; i++) {
        D_800BCEAC->f1D8[i] = (u8 *)b + D_800BCEB8->f130[i];
        D_800BCEAC->f1F8[i] = (u8 *)b + D_800BCEB8->f140[i];
    }
    for (i = 0; i < 4; i++) {
        D_800BCEAC->f218[i] = (u8 *)b + D_800BCEB8->f150[i];
        D_800BCEAC->f228[i] = (u8 *)b + D_800BCEB8->f158[i];
    }
    for (i = 0; i < 4; i++) {
        D_800BCEAC->f238[i] = (u8 *)b + D_800BCEB8->f160[i];
        D_800BCEAC->f248[i] = (u8 *)b + D_800BCEB8->f168[i];
    }
    tbl = D_800BCEB8->f174;
    for (i = 0; i < D_800BCEB8->f170; i++) {
        e = &tbl[i];
        k = e->f0;
        ptr = (u8 *)b + e->f2;
        if (e->f1 == 1) {
            if (k < 0x20) {
                D_800BCEF8[k].f34 = (s32)ptr;
            } else {
                D_800BCEFC[k - 0x20].f1C = (s32)ptr;
            }
        } else if (e->f1 == 2) {
            if (k < 0x20) {
                D_800BCEF8[e->f0].f38 = (s32)ptr;
            } else {
                D_800BCEFC[e->f0 - 0x20].f20 = (s32)ptr;
            }
        } else if (e->f1 == 4) {
            if (k < 0x20) {
                D_800BCEF8[e->f0].f3C = (s32)ptr;
            } else {
                D_800BCEFC[e->f0 - 0x20].f24 = (s32)ptr;
            }
        }
    }
}

s32 D_800BD010;
s32 D_800BD014;
void func_8004287C(s32 arg0);
void func_8005628C(void);
void func_80056A10(void);

/* The two frame counts of what D_800BCEB0 points to that func_800540E0 reads. */
typedef struct { char pad0[0x20]; s16 f20; s16 f22; } Unk800540E0;

void func_800540E0(void)
{
    s32 mode = D_800BCE54->f4;
    s32 k = D_800BCE54->f8;
    s32 i;

    if (mode == 2) {
        if (D_800BCE60->f38C == 0xF && k == 0 && D_800BCE54->fC == 0) {
            func_8009423C(3);
        }
        if (D_800BCE60->f38C == 0x23 && D_800BCE54->f8 == 0 && D_800BCE54->fC == 0) {
            func_8009423C(4);
        }
        if (D_800BCE60->f38C == 0x2E && D_800BCE54->fC == 0) {
            if (D_800BCE54->f8 == 0) {
                func_8009423C(1);
            }
            if (D_800BCE54->f8 == 1) {
                func_8009423C(2);
            }
        }
    }
    if (mode == 4) {
        if (~D_800BCE60->f0 & 0x20000000) {
            for (i = 0; i < 16; i++) {
                if (D_800BCEB4->f10 == (u16)D_800BCEAC->f158[k][i]) {
                    func_80054EBC(D_800BCEAC->f48[k][i]);
                }
            }
            if (D_800BCEB4->f1E != 0 && D_800BCEB4->f1E == D_800BCEB4->f20) {
                func_80054EBC(D_800BCEAC->f28[k]);
            }
            if (D_800BCEB4->f1F != 0 && D_800BCEB4->f1F == D_800BCEB4->f21) {
                func_80054EBC(D_800BCEAC->f38[k]);
            }
            if (D_800BCE60->f38C != 9 || D_800BCE54->f8 == 0) {
                D_800BCEB4->fC++;
            }
            D_800BCEB4->f10++;
            if (D_800BCEB4->f1C == 0) {
                D_800BCEB4->f14 = D_800BCEB4->fC;
            } else if (D_800BCEB4->f1C == 1) {
                if (D_800BCEB4->f14 > 0) {
                    D_800BCEB4->f14--;
                } else {
                    D_800BCEB4->f14 = 0;
                }
            }
        }
        D_800BCEB4->f0 &= ~0x10;
        if (D_800BCE60->f38C == 3 && D_800BCE54->f8 == 0) {
            Unk800C6ED0 *e = D_800C6ED0[2];
            if ((~D_800BCE60->f0 & 0x20000000) && e->f4 < 0x1000) {
                s32 d = e->f4;
                if (d < 0x100) {
                    D_800BCEB4->f4 += 3;
                } else if (d < 0x400) {
                    D_800BCEB4->f4 += 2;
                } else {
                    D_800BCEB4->f4 += 1;
                }
                D_800BCEB4->f0 |= 0x10;
            }
        }
        if (~D_800BCE60->f0 & 0x20000000) {
            if ((D_800BCE60->f38C == 0xE || D_800BCE60->f38C == 0x35) && D_800BCE54->f8 == 0) {
                if (D_800BCE54->fC == 0x3C) {
                    if (D_800BCE60->f38C == 0xE) {
                        D_800BCEB4->f18 = ((Unk800540E0 *)D_800BCEB0)->f20 - 0x97;
                    }
                    if (D_800BCE60->f38C == 0x35) {
                        D_800BCEB4->f18 = ((Unk800540E0 *)D_800BCEB0)->f20 - 0x79;
                    }
                    D_800BCEB4->f0 &= ~2;
                }
                D_800BCEB4->f18++;
                if (D_800BCEB4->f0 & 2) {
                    D_800BCEB4->f1C = 1;
                    D_800BCEB4->f14 = ((Unk800540E0 *)D_800BCEB0)->f22 - D_800BCEB4->f18;
                    if (D_800BCE60->f38C == 0xE) {
                        if (D_800BCEB4->f18 == ((Unk800540E0 *)D_800BCEB0)->f22 - 0x258) {
                            func_80054EBC(D_800BCEAC->f148[2]);
                        }
                        if (D_800BCEB4->f18 >= ((Unk800540E0 *)D_800BCEB0)->f22 - 0x258 && D_800BCE5C[0]->f8.vy > -0x4E20000) {
                            func_8004287C(6);
                        }
                    }
                    if (D_800BCEB4->f18 == ((Unk800540E0 *)D_800BCEB0)->f22) {
                        if (D_800BCE60->f38C == 0x35) {
                            func_80054EBC(D_800BCEAC->f148[2]);
                        }
                        D_800BCEB4->f18 = 0;
                        D_800BCEB4->f0 &= ~2;
                    }
                } else {
                    D_800BCEB4->f1C = 0;
                    if (D_800BCEB4->f18 == ((Unk800540E0 *)D_800BCEB0)->f20 - 0x96) {
                        func_80054EBC(D_800BCEAC->f148[0]);
                    }
                    if (D_800BCEB4->f18 == ((Unk800540E0 *)D_800BCEB0)->f20) {
                        s32 n;
                        func_80054EBC(D_800BCEAC->f148[1]);
                        D_800BCEB4->f18 = 0;
                        D_800BCEB4->f0 |= 2;
                        n = 0x11;
                        if (D_800BCE60->f38C == 0x35) {
                            n = 0x20;
                        }
                        func_8004CEB0(n);
                    }
                }
            }
            if (D_800BCE60->f38C == 0xE && D_800BCE54->f8 == 0 && (~D_800BCEB4->f0 & 1)) {
                if (!(D_800BCEB4->f0 & 2) && D_800BCE5C[0]->f8.vy > -0x4E20000) {
                    D_800BCEB4->f0 |= 1;
                    func_80054EBC(D_800BCEAC->f148[3]);
                }
                if ((D_800BCEB4->f0 & 2) && D_800BCE5C[0]->f8.vy > -0x4E20000) {
                    D_800BCE54->f14 = func_80084474(D_800BCE54->f10 + 1, D_800BCE54->f14, 0x2FD);
                }
            }
            if (D_800BCE60->f38C == 6 && D_800BCE5C[0]->f8.vy < -0xA00000) {
                func_80056518();
                func_80054EBC(D_800BCEAC->f148[0]);
            }
            if (D_800BCE60->f38C == 0xD) {
                if (D_800BCEB4->f0 & 0x20) {
                    D_800BD010++;
                } else {
                    D_800BD010 = 0;
                }
                if (D_800BD010 == 0x4650) {
                    func_80054EBC(D_800BCEAC->f148[0]);
                }
            }
            if (D_800BCE60->f38C == 0x2C && D_800BCE54->f8 == 0 && (~D_800BCEB4->f0 & 1)) {
                Unk800BCE4C *o = D_800BCE5C[0];
                VECTOR *pos = &o->f8;
                if (pos->vy < -0x600000) {
                    func_8004287C(4);
                }
                if (pos->vy < -0x800000) {
                    D_800BCEB4->f0 |= 1;
                    func_80054EBC(D_800BCEAC->f148[0]);
                }
                if (o->f8.vx > -0x1F40000 && o->f8.vx < 0x5208000 && pos->vz > -0x4650000 && pos->vz < 0x1388000) {
                    D_800BCEB4->f0 |= 1;
                    func_80054EBC(D_800BCEAC->f148[1]);
                }
            }
            if (D_800BCE60->f38C == 0x1E && D_800BCE54->f8 == 0 && (D_800BCE54->fC >= 0x4B0 && D_800BCE54->fC <= 0xF3C)) {
                s32 r = rand();
                s32 t;
                D_800BCE60->f0 |= 0x10000000;
                t = D_800BCE54->fC;
                if (t == 0x4B0) {
                    func_80056A10();
                    D_800BD014 = 0;
                } else if (t < 0x528) {
                    if (D_800BD014 < 0x800) {
                        D_800BD014 += 0x12;
                    }
                } else if (t < 0x5A0) {
                    D_800BD014 = 0x800;
                } else if (t < 0xC4E) {
                    D_800BD014 = (r & 0xFF) + 0x300;
                } else if (t < 0xD7A) {
                    if (D_800BD014 < 0x800) {
                        D_800BD014 += 8;
                    }
                } else if (t < 0xDD4) {
                    if (D_800BD014 < 0x800) {
                        D_800BD014 += 0x10;
                    }
                } else if (t < 0xE88) {
                    D_800BD014 = -0x800;
                } else if (t < 0xF3C) {
                    if (D_800BD014 < 0) {
                        D_800BD014 += 0x10;
                    }
                }
                D_800BCE54->f14 = func_80084474(D_800BCE54->f10 + 1, D_800BCE54->f14, D_800BD014);
            }
            if (D_800BCE60->f38C == 0x2A) {
                s32 y = D_800BCE5C[0]->f8.vy;
                s32 t = D_800BCE54->fC & 0x1F;
                if (y >= 0 && t == 0) {
                    func_80076FA4();
                }
                if (y > 0x1387FFF && t == 0x10) {
                    func_80076FA4();
                }
                if (y > 0x1F3FFFF && (t == 8 || t == 0x18)) {
                    func_80076FA4();
                }
            }
            D_800BCEB4->f0 &= ~4;
            if (D_800BCE60->f38C == 0x17 && D_800BCE54->f8 == 0) {
                Unk800BCE4C *o = D_800BCE5C[0];
                VECTOR *pos = &o->f8;
                if (abs(o->f8.vx) <= 0x946FFFF && abs(pos->vz) <= 0x946FFFF && pos->vy > -0x3C00000) {
                    D_800BCEB4->f0 |= 4;
                }
            }
            if (D_800BCE60->f38C == 0x37) {
                if (D_800BCE60->f394 == 0) {
                    if (D_800BCE5C[0]->f8.vz > 0x11D28000) {
                        func_80054EBC(D_800BCEAC->f148[1]);
                    }
                } else {
                    if (D_800BCE5C[0]->f8.vz > 0x343F0000) {
                        func_80054EBC(D_800BCEAC->f148[0]);
                    }
                }
            }
        }
    }
    if (mode == 0x800) {
        if (~D_800BCE60->f0 & 0x20000000) {
            if (D_800BCEB4->f1C == 0) {
                D_800BCEB4->f14 = D_800BCEB4->fC;
            } else if (D_800BCEB4->f1C == 1) {
                if (D_800BCEB4->f14 > 0) {
                    D_800BCEB4->f14--;
                } else {
                    D_800BCEB4->f14 = 0;
                }
            } else {
                D_800BCEB4->f14 = 0;
            }
        }
    }
    if (D_800BCE54->f4 & 0x102C0E) {
        func_8005628C();
    }
}

s32 func_80054DBC(void)
{
    Unk800BCEB4 *p = D_800BCEB4;
    s32 k = p->f34;
    s32 a;
    if (k == 0xFF) {
        return 5;
    }
    if (k == 0) {
        return 4;
    }
    if (k == 1) {
        if (p->f37 < p->fB + p->f21) {
            return 3;
        }
        a = p->f2E + p->f2D;
        if (a < p->f36) {
            return 3;
        }
        if (a < p->f35) {
            return 2;
        }
        return 1;
    }
    if (k == 2) {
        a = p->fC;
        if (a < p->f38) {
            return 1;
        }
        if (a < p->f3A) {
            return 2;
        }
        return 3;
    }
    if (k == 4) {
        a = p->f4;
        if (a >= p->f38) {
            return 1;
        }
        if (a >= p->f3A) {
            return 2;
        }
        return 3;
    }
}

Unk800BCF00 *D_800BCF00;
Unk800BCF24 *D_800BCF24;
Unk800BCF30 *D_800BCF30;
s16 D_800BD018;
extern Unk800BCF24 D_800B20D4;
extern Unk800BCF24 D_800B20FC;
void func_8002F294(s32, s32);
void func_8005F0E4(int);
void func_80072780(Unk80071770 *);
void func_8004C2C8(s32);
void func_8004C338(s32);
short func_80056148(char *p);
void func_80056234(s32 arg0, s32 arg1);
u8 *func_80055C4C(u8 *arg0, s32 arg1);
u8 *func_80055CBC(u8 *arg0);
u8 *func_80055D2C(u8 *arg0);
u8 *func_80055D94(u8 *arg0);
u8 *func_80055DFC(u8 *arg0);
u8 *func_80055E64(u8 *arg0);
u8 *func_80055ED8(u8 *arg0);
u8 *func_80055F3C(u8 *arg0);
u8 *func_80055FA4(u8 *arg0);
u8 *func_80056004(u8 *arg0);
u8 *func_80056080(u8 *arg0);
u8 *func_800560E4(u8 *arg0);

/* The bytes of what D_800BCE60 points to that func_80054EBC writes. */
typedef struct { char pad0[0x3BD]; u8 f3BD; char pad3BE[0x598]; u8 f956; } Unk80054EBC;

u8 *func_80054EBC(u8 *p)
{
    u8 op;
    s32 a;
    s32 i;
    Unk800BCE4C *o;
    s16 v;
    u8 n;
    u8 b;
    Unk80071770 pose;

    while ((op = *p) != 0) {
        p++;
        switch (op) {
        case 0x00:
            return p;
        case 0x01:
            D_800BCEB4->f29 = *p++;
            if (D_800BCE54->f4 == 4) {
                func_80032F18(8, D_800BCEB4->f27);
                D_800BCE60->f0 |= 0x10000000;
                if (D_800BCEB4->f29 != 0) {
                    func_8002C71C(0);
                }
            } else if (D_800BCE54->f4 == 0) {
                func_80037E50();
                D_800BCE54->f0 &= 0xDFFFFFFF;
            }
            break;
        case 0x02:
            D_800BCEB4->f24 = *p++;
            break;
        case 0x03:
            D_800BCEB4->f23 = *p++;
            break;
        case 0x04:
            D_800BCEB4->f25 = *p++;
            break;
        case 0x05:
            D_800BCEB4->f26 = *p++;
            break;
        case 0x06:
            if (*p == 0) {
                D_800BCEB4->f27 = 0;
            } else if (*p == 1) {
                D_800BCEB4->f27 = 1;
            } else if (*p == 2) {
                D_800BCEB4->f27 = 2;
            } else if (*p == 3) {
                D_800BCEB4->f27 = 8;
            } else if (*p == 4) {
                D_800BCEB4->f27 = 4;
            } else if (*p == 5) {
                D_800BCEB4->f27 = 0x10;
            } else if (*p == 6) {
                D_800BCEB4->f27 = 0x20;
            } else if (*p == 7) {
                D_800BCEB4->f27 = 0x40;
            }
            p++;
            break;
        case 0x07:
            D_800BCEB4->f2A |= 4;
            D_800BCEB4->f29 = 9;
            break;
        case 0x08:
            D_800BCEB4->f29 = 9;
            ((Unk80054EBC *)D_800BCE60)->f3BD = *p++;
            break;
        case 0x09:
            D_800BCEB4->f2A |= 1;
            break;
        case 0x0A:
            ((Unk80054EBC *)D_800BCE60)->f956 = *p++;
            break;
        case 0x0B:
            p = func_80055C4C(p, D_800BCEB4->f10);
            break;
        case 0x0C:
            p = func_80055CBC(p);
            break;
        case 0x0D:
            p = func_80055D2C(p);
            break;
        case 0x0E:
            p = func_80055D94(p);
            break;
        case 0x0F:
            p = func_80055DFC(p);
            break;
        case 0x10:
            p = func_80055E64(p);
            break;
        case 0x11:
            p = func_80055ED8(p);
            break;
        case 0x12:
            p = func_80055F3C(p);
            break;
        case 0x13:
            p = func_80055FA4(p);
            break;
        case 0x14:
            p = func_80056004(p);
            break;
        case 0x15:
            a = *p++;
            if ((u8)a < 0x20) {
                func_8004E0FC((u8)a);
                func_8004E124((u8)a);
            } else {
                func_8004E900((u8)a - 0x20);
                func_8004E94C((u8)a - 0x20);
            }
            break;
        case 0x16:
            a = *p++;
            D_800BCE5C[(u8)a]->f0 &= ~0x4000;
            if ((u8)a < 0x20) {
                D_800BCE5C[(u8)a]->f0 &= 0xFFFEFFFF;
            }
            break;
        case 0x17:
        case 0x19:
            p++;
            break;
        case 0x18:
            a = *p++;
            o = D_800BCE5C[(u8)a];
            {
            s16 w = func_80056148((char *)p);
            if (w == -1) {
                if ((u8)a < 0x20) {
                    o->f4E = D_800BCEF8[(u8)a].f10->f0;
                } else {
                    o->f4E = D_800BCEFC[(u8)a - 0x20].fC->f0;
                }
            } else if (w == -2) {
                o->f4E = D_800BD018;
            } else if (w == -3) {
                D_800BD018 = o->f4E;
                p += 2;
                break;
            } else {
                o->f4E = w;
            }
            }
            p += 2;
            break;
        case 0x1A:
            D_800C6FD0[*p++] |= 0x20000;
            break;
        case 0x1B:
            a = *p++;
            if (*p == 1) {
                D_800C6FD0[(u8)a] |= 0x100;
                D_800BCE5C[(u8)a]->f0 &= ~0x1C0;
                D_800BCE5C[(u8)a]->f0 |= 0x80;
                D_800C67A0[(u8)a]->f5 = 1;
                D_800C6A60[(u8)a].f2 = 1;
                D_800C6FD0[(u8)a] &= ~0x200;
            } else if (*p == 0) {
                D_800C6FD0[(u8)a] &= ~0x100;
                D_800C67A0[(u8)a]->f5 = 0;
                D_800C6A60[(u8)a].f2 = 0;
            }
            p++;
            break;
        case 0x1C:
            a = *p++;
            if (*p == 1) {
                D_800C6FD0[(u8)a] |= 0x200;
                D_800BCE5C[(u8)a]->f0 &= ~0x1C0;
                D_800BCE5C[(u8)a]->f0 |= 0x40;
                D_800C67A0[(u8)a]->f5 = 3;
                D_800C6A60[(u8)a].f2 = 2;
                D_800C6FD0[(u8)a] &= ~0x100;
                if ((u8)a == D_800C6D60.fE) {
                    D_800C6D60.fE = func_800464B0(0);
                }
            } else if (*p == 0) {
                D_800C6FD0[(u8)a] &= ~0x200;
                D_800C67A0[(u8)a]->f5 = 0;
                D_800C6A60[(u8)a].f2 = 0;
            }
            p++;
            break;
        case 0x1D:
            a = *p++;
            if (*p & 2) {
                D_800C6FD0[a] |= 0x4000;
            } else {
                D_800C6FD0[a] &= ~0x4000;
            }
            if (*p & 1) {
                D_800C6FD0[a] |= 0x8000;
            } else {
                D_800C6FD0[a] &= ~0x8000;
            }
            p++;
            if (D_800C6D60.fE == a) {
                D_800C6D60.fE = 0xFF;
                func_800464B0(0);
                func_800463B8(0, 0xFF);
            }
            break;
        case 0x1E:
            p += 2;
            break;
        case 0x1F:
            a = *p++;
            D_800BCEC0[(u8)a].f1C = 0xFF;
            D_800BCEF8[(u8)a].f24 = *p++ - 1;
            break;
        case 0x20:
            {
                s32 j = *p++;
                s32 k = *p++;
                D_800BCEFC[j].f14 = &D_800BCF30[k];
            }
            break;
        case 0x21:
            a = *p++;
            if (*p == 1) {
                D_800BCEF8[a].f14 = &D_800B20D4;
            } else if (*p == 2) {
                D_800BCEF8[a].f14 = &D_800B20FC;
            } else {
                D_800BCEF8[(u8)a].f14 = &D_800BCF24[D_800BCF00[(u8)a].f3];
            }
            p++;
            break;
        case 0x22:
            a = *p++;
            if (*p == 1) {
                D_800C6FD0[a] |= 0x1000;
            } else {
                D_800C6FD0[a] &= ~0x1000;
            }
            p++;
            break;
        case 0x23:
            a = *p++;
            if (*p == 1) {
                D_800C6FD0[a] |= 0x2000;
            } else {
                D_800C6FD0[a] &= ~0x2000;
            }
            p++;
            break;
        case 0x24:
            {
                s32 b = *p++;
                if (*p == 1) {
                    p++;
                    func_8004C2C8(b);
                } else {
                    p++;
                    func_8004C338(b);
                }
            }
            break;
        case 0x25:
            a = *p++;
            pose.f0.vx = func_80056164(p) << 12;
            p += 4;
            pose.f0.vy = func_80056164(p) << 12;
            p += 4;
            pose.f0.vz = func_80056164(p) << 12;
            p += 4;
            pose.f10.vx = func_80056148((char *)p);
            p += 2;
            pose.f10.vy = func_80056148((char *)p);
            p += 2;
            pose.f10.vz = func_80056148((char *)p);
            p += 2;
            if ((u8)a == 0) {
                func_80072780(&pose);
            } else {
                *(Unk80071770 *)&D_800BCE5C[(u8)a]->f8 = pose;
            }
            break;
        case 0x29:
            n = *p++;
            v = func_80056148((char *)p);
            p += 2;
            func_80056234(n, v);
            break;
        case 0x2A:
            {
                u8 c;
                b = *p++;
                c = *p++;
                func_8002F294(b, c);
            }
            break;
        case 0x2B:
            b = *p++;
            for (i = 0; i < b; i++) {
                u8 c;
                u8 d;
                c = *p++;
                d = *p++;
                func_8002F294(c, d);
            }
            break;
        case 0x2D:
            D_800BCEB4->f1E = *p++;
            break;
        case 0x2E:
            D_800BCEB4->f20 = 0;
            break;
        case 0x2F:
            D_800BCEB4->f1F = *p++;
            break;
        case 0x30:
            D_800BCEB4->f21 = 0;
            break;
        case 0x31:
            D_800BCEB4->f22++;
            break;
        case 0x32:
            D_800BCEB4->f22 = 0;
            break;
        case 0x33:
            func_8004CEB0(D_800BCEB4->f2B);
            break;
        case 0x34:
            D_800BCEB4->f2B = *p++;
            break;
        case 0x35:
            D_800BCEB4->f20 <<= 1;
            break;
        case 0x36:
            D_800BCEB4->f2C = *p++;
            break;
        case 0x37:
            func_8005697C(D_800BCEB4->f2C);
            break;
        case 0x38:
            func_8005697C(*p);
            p++;
            break;
        case 0x39:
            D_800BCEB4->f1C = *p++;
            break;
        case 0x3A:
            D_800BCEB4->f14 = func_80056148((char *)p);
            p += 2;
            break;
        case 0x3B:
            func_8005F0E4(1);
            break;
        case 0x3C:
            p = func_80055C4C(p, D_800BCEB4->fC);
            break;
        case 0x3D:
            p = func_80056080(p);
            break;
        case 0x3E:
            p = func_800560E4(p);
            break;
        case 0x46:
            D_800BCEB4->f2A |= 2;
            D_800BCEB4->f3E = *p++;
            break;
        case 0x47:
            p++;
            D_800BCEB4->f2A |= 4;
            break;
        case 0x48:
            D_800BCEB4->f31 = *p++;
            D_800BCEB4->f32 = func_80056148((char *)p);
            p += 2;
            break;
        case 0x49:
            D_800BCEB4->f30 = 1;
            D_800BCEB4->f1A = 0;
            break;
        case 0x4A:
            D_800BCEB4->f34 = *p++;
            D_800BCEB4->f35 = *p++;
            D_800BCEB4->f36 = *p++;
            D_800BCEB4->f37 = *p++;
            break;
        case 0x4B:
            v = func_80056148((char *)p);
            p += 2;
            D_800BCEB4->f4 += v;
            break;
        case 0x4C:
            D_800BCEB4->f34 = *p++;
            D_800BCEB4->f38 = func_80056148((char *)p);
            p += 2;
            D_800BCEB4->f3A = func_80056148((char *)p);
            p += 2;
            break;
        }
    }
    return p;
}

u8 *func_80055C4C(u8 *arg0, s32 arg1)
{
    s32 v = func_80056164(arg0);
    u8 *end;
    arg0 += 4;
    end = arg0 + *arg0;
    arg0++;
    if (v >= arg1) {
        func_80054EBC(arg0 + 1);
    } else {
        func_80054EBC(arg0 + *arg0);
    }
    return end;
}

u8 *func_80055CBC(u8 *arg0)
{
    s32 v = func_80056164(arg0);
    u8 *end;
    arg0 += 4;
    end = arg0 + *arg0;
    arg0++;
    if (D_800BCEB4->f4 >= v) {
        func_80054EBC(arg0 + 1);
    } else {
        func_80054EBC(arg0 + *arg0);
    }
    return end;
}

u8 *func_80055D2C(u8 *arg0)
{
    s32 a = *arg0++;
    u8 *end = arg0 + *arg0;
    arg0++;
    if (D_800BCEB4->f22 >= a) {
        func_80054EBC(arg0 + 1);
    } else {
        func_80054EBC(arg0 + *arg0);
    }
    return end;
}

u8 *func_80055D94(u8 *arg0)
{
    s32 a = *arg0++;
    u8 *end = arg0 + *arg0;
    arg0++;
    if (a >= D_800BCEB4->f21) {
        func_80054EBC(arg0 + 1);
    } else {
        func_80054EBC(arg0 + *arg0);
    }
    return end;
}

u8 *func_80055DFC(u8 *arg0)
{
    s32 a = *arg0++;
    u8 *end = arg0 + *arg0;
    arg0++;
    if (D_800BCEB4->f20 >= a) {
        func_80054EBC(arg0 + 1);
    } else {
        func_80054EBC(arg0 + *arg0);
    }
    return end;
}

u8 *func_80055E64(u8 *arg0)
{
    u8 *end;
    func_80056164(arg0);
    arg0 += 4;
    end = arg0 + *arg0;
    arg0++;
    if (D_800BCEB4->f2F == 1) {
        func_80054EBC(arg0 + 1);
    } else {
        func_80054EBC(arg0 + *arg0);
    }
    return end;
}

u8 *func_80055ED8(u8 *arg0)
{
    u8 *end = arg0 + *arg0;
    arg0++;
    if (D_800BCEB4->f2E > D_800BCEB4->f2D) {
        func_80054EBC(arg0 + 1);
    } else {
        func_80054EBC(arg0 + *arg0);
    }
    return end;
}

u8 *func_80055F3C(u8 *arg0)
{
    u8 a = *arg0++;
    u8 *end = arg0 + *arg0;
    arg0++;
    if (D_800BCE60->f95C.f3B0[a] != 0) {
        func_80054EBC(arg0 + 1);
    } else {
        func_80054EBC(arg0 + *arg0);
    }
    return end;
}

u8 *func_80055FA4(u8 *arg0)
{
    u8 *end = arg0 + *arg0;
    arg0++;
    if (rand() & 1) {
        func_80054EBC(arg0 + 1);
    } else {
        func_80054EBC(arg0 + *arg0);
    }
    return end;
}

u8 *func_80056004(u8 *arg0)
{
    s32 a = *arg0++; s32 b = *arg0++;
    u8 *end = arg0 + *arg0;
    arg0++;
    if (D_800BCE5C[a]->f4E >= b) {
        func_80054EBC(arg0 + 1);
    } else {
        func_80054EBC(arg0 + *arg0);
    }
    return end;
}

u8 *func_80056080(u8 *arg0)
{
    s32 a = *arg0++;
    u8 *end = arg0 + *arg0;
    arg0++;
    if (a == (u8)D_800BCE54->f8) {
        func_80054EBC(arg0 + 1);
    } else {
        func_80054EBC(arg0 + *arg0);
    }
    return end;
}

u8 *func_800560E4(u8 *arg0)
{
    s32 a = *arg0++;
    u8 *end = arg0 + *arg0;
    arg0++;
    if (a == (u8)D_800BCE60->f394) {
        func_80054EBC(arg0 + 1);
    } else {
        func_80054EBC(arg0 + *arg0);
    }
    return end;
}

short func_80056148(char *p)
{
    return (short)((unsigned char)p[0] | ((unsigned char)p[1] << 8));
}

s32 func_80056164(u8 *p)
{
    s32 v;
    v = *p++;
    v |= *p++ << 8;
    v |= *p++ << 16;
    v |= *p << 24;
    return v;
}

void func_80056198(void)
{
    s32 i;
    s32 *q = (s32 *)((char *)D_800BCF50 + D_800BCF50->f14);
    D_800BD024 = *q;
    D_800BD034 = (Unk800BD034 *)(q + 1);
    D_800BD02C = (Unk800BD030_0 *)(D_800BD034 + D_800BD024);
    D_800BD020 = func_80027410(0x18);
    D_800BD020->f0 = 0xFF;
    for (i = 0; i < 4; i++) {
        D_800BD020->f14[i] = 0xFF;
        D_800BD020->fC[i] = 0;
        D_800BD020->f4[i] = 0;
    }
    func_800566F0();
    D_800BD028 = 0;
}

void func_80056234(s32 arg0, s32 arg1)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        if (D_800BD020->f14[i] == 0xFF) {
            D_800BD020->f14[i] = arg0;
            D_800BD020->fC[i] = arg1;
            D_800BD020->f4[i] = 0;
            return;
        }
    }
}

void func_8005628C(void)
{
    s32 i;
    s32 k;
    s32 a;
    s32 b;
    extern s32 func_80041670(void); /* PROTO: defined to return u8; this caller compares the whole register */
    if (~D_800BCE60->f0 & 0x20000000) {
        for (i = 0; i < 4; i++) {
            k = D_800BD020->f14[i];
            if (k != 0xFF) {
                if (D_800BD020->f4[i] == D_800BD020->fC[i]) {
                    if (D_800BD020->f0 == 0xFF) {
                        if (D_800BCE60->f39C == 1) {
                            func_80041654();
                            if (func_80041670() != 2) {
                                D_800BD028 = 3;
                                continue;
                            }
                        }
                        if (D_800BD034[k].f0 == 0) {
                            func_800565E8(D_800BD034[k].f1);
                        } else {
                            func_8005671C((s32)&D_800BD02C[D_800BD034[k].f2]);
                        }
                        D_800BCE60->f0 |= 0x10000000;
                        D_800BD020->f0 = k;
                        D_800BD020->f14[i] = 0xFF;
                    }
                } else if (~D_800BCE60->f0 & 0x20000000) {
                    D_800BD020->f4[i]++;
                }
            }
        }
    }
    a = func_80056634();
    b = func_80056778();
    if (a == 0 && b == 0 && func_8002D544() == 0 && D_800BD028 != 3) {
        if (D_800BD028 != 0 && (D_800BCE54->f4 & 4)) {
            D_800BCE60->f0 &= ~0x10000000;
        }
        D_800BD028 = 0;
        D_800BD020->f0 = 0xFF;
    }
    if (D_800BD020->f0 == 0xFF && D_800BCE8E != 0) {
        D_800BCE8E = 0;
        func_8004197C(1);
    }
    if (D_800BCE60->f39C == 1) {
        if (D_800BD020->f0 != 0xFF) {
            func_80041654();
        } else {
            func_8004167C();
        }
    }
}

s32 func_8005650C(void)
{
    return D_800BD028;
}

s32 func_80056518(void)
{
    s32 i;
    if (D_800BD028 == 1) {
        func_8002C71C(0);
    } else if (D_800BD028 == 2) {
        if (D_800BD030->f7 != 0xFF) {
            func_8002DDA8(D_800BD030->f7);
        }
        func_8005671C(0);
    } else if (D_800BD028 == 3) {
        D_800BD028 = 0;
        func_8004167C();
    }
    func_8004197C(0);
    D_800BD020->f0 = 0xFF;
    for (i = 0; i < 4; i++) {
        D_800BD020->f14[i] = 0xFF;
        D_800BD020->fC[i] = 0;
        D_800BD020->f4[i] = 0;
    }
    return 0;
}

void func_800565E8(s32 arg0)
{
    D_800BD028 = 1;
    D_800BD01C = 2;
    func_80056A54(D_800BCE60->f38C, arg0);
    func_8002CC44(0, 0, 0);
}

s32 func_80056634(void)
{
    if (D_800BD01C == 2) {
        if (D_800BCE60->f39C == 1) {
            func_80041920(D_800BCE8E, 0x52, 0x1E);
        } else {
            func_80041920(D_800BCE8E, 0x10C, 0x1E);
        }
        return 1;
    }
    if (D_800BD01C == 1) {
        D_800BD01C = 0;
        func_8002CC44(0xFF, 0, 0);
        if (D_800BCE54->f4 == 4) {
            func_8005697C(D_800BCEB4->f2C);
        }
        func_8004197C(1);
    }
    return 0;
}

void func_800566F0(void)
{
    D_800BD030 = func_80027410(0x10);
    func_8005671C(0);
}

void func_8005671C(s32 arg0)
{
    D_800BD030->f0 = (Unk800BD030_0 *)arg0;
    D_800BD030->f4 = 0;
    D_800BD030->f6 = D_800BD030->f7 = 0xFF;
    D_800BD030->f8 = D_800BD030->f9 = 0;
    D_800BD028 = 2;
    D_800BD030->fC = 0;
    func_8002CC44(0, 0, 0);
}

s32 func_80056778(void)
{
    Unk800BD030_0 *r = D_800BD030->f0;
    if (r == 0) {
        if (D_800BD030->f7 != 0xFF && func_8002DD7C(D_800BD030->f7) == 0) {
            func_8002CC44(0xFF, 0, 0);
            D_800BD030->f7 = 0xFF;
            func_8004197C(1);
        }
        return 0;
    }
    if (r->f0 == D_800BD030->f4) {
        do {
            u8 op = r->f2;
            if (op == 0) {
                D_800BD030->f6 = r->f3;
                D_800BD030->f7 = func_8002DB4C(r->f3);
            } else if (op == 1 || op == 2) {
                Unk800BD030 *d = D_800BD030; /* FAKE(var): loads the pointer ahead of the index */
                (&d->f7)[r->f2] = r->f3;
            } else if (op == 4) {
                D_800BCE8E = r->f3;
                if (D_800BCE60->f39C == 1) {
                    func_80041920(D_800BCE8E, 0x52, 0x1E);
                } else {
                    func_80041920(D_800BCE8E, 0x10C, 0x1E);
                }
                D_800BD030->fC = r->f3;
            }
            r++;
            D_800BD030->f0 = r;
            if (r->f0 == -1) {
                D_800BD030->f0 = 0;
                break;
            }
        } while (r->f0 == D_800BD030->f4);
    }
    D_800BCE94.f0 = D_800BD030->f8;
    D_800BCE94.f1 = D_800BD030->f9;
    D_800BCE94.f2 = 0;
    if (D_800BD030->f0 != 0) {
        D_800BD030->f4++;
        if (r->f0 < D_800BD030->f4) {
            D_800BD030->f0 = 0;
        }
    }
    return 1;
}

int func_80056964(char *p)
{
    return *(unsigned char *)&D_800B23D8[p - (char *)0];
}

s32 func_8005697C(s32 arg0)
{
    if (arg0 == 0xFF) {
        func_8002C71C(0);
        return 0xFF;
    }
    if ((*D_800B2334[arg0] & 0x7FF) != (func_8002CAD0() & 0x7FF)) {
        func_8002C71C(0);
        func_8002C8D8(D_800B2334[arg0], 0, 0);
    }
    return arg0;
}

void func_80056A10(void)
{
    func_8002C71C(0);
    func_8002C8D8(D_800B2328, 0, 0);
}

void func_80056A44(void)
{
    D_800BD01C = 1;
}

s32 func_80056A54(s32 arg0, s32 arg1)
{
    func_8002C71C(0);
    if (arg1 != 0xFF) {
        Unk800B29F4 *p = D_800B29F4[arg0];
        func_8002C8D8(&p[arg1], 1, (int)func_80056A44);
        return arg1;
    }
}

s32 func_80056AC8(RECT *arg0)
{
    Unk800BD048 *p = D_800BD048;
    s32 i = p->f2 == 0;
    arg0->x = p->f18[i].x;
    arg0->y = p->f18[i].y;
    arg0->w = p->f18[0].w;
    arg0->h = p->f18[0].h;
    return 1;
}

s32 func_80056B1C(void)
{
    return D_800BD048->f2 == 0;
}

void func_80056B30(void)
{
    DecDCTReset(0);
    DecDCTvlcSize2(0);
    DecDCToutCallback(func_80057170);
    DecDCTvlcBuild(D_800BD048->f30);
    D_800BD048->f4 = 0;
    D_800BD048->f3 = 1;
}

void func_80056B88(Unk80056B88 *arg0)
{
    D_800BD048->f11038 = arg0->f4;
    D_800BD048->f1103C = arg0->f8;
    D_800BD048->f11040 = arg0->fC;
    D_800BD048->f8[0] = arg0->f10[0];
    D_800BD048->f8[1] = arg0->f10[1];
    D_800BD048->f10[0] = arg0->f18[0];
    D_800BD048->f10[1] = arg0->f18[1];
    D_800BD048->f5 = arg0->f0;
    D_800BD048->f18[0].x = arg0->f20;
    D_800BD048->f18[0].y = arg0->f22;
    D_800BD048->f18[1].x = arg0->f24;
    D_800BD048->f18[1].y = arg0->f26;
    D_800BD048->f18[0].w = 0;
    D_800BD048->f18[0].h = 0;
    D_800BD048->f18[1].w = 0;
    D_800BD048->f18[1].h = 0;
    D_800BD048->f28[0] = arg0->f20;
    D_800BD048->f28[1] = arg0->f22;
    if (arg0->f0 != 0) {
        D_800BD048->f28[2] = 0x18;
    } else {
        D_800BD048->f28[2] = 0x10;
    }
    D_800BD048->f28[3] = 0;
    D_800BD048->f0 = D_800BD048->f1 = 0;
    D_800BD048->f11032 = 0;
    D_800BD048->f11030 = 0;
    D_800BD048->f11036 = 0;
    D_800BD048->f2 = 0;
    D_800BD048->f3 = 0;
}

void func_80056C9C(void)
{
    D_800BD048->f4 = 1;
}

u8 *func_80056CAC(s32 arg0, s32 arg1, u8 *arg2, u32 arg3, u32 arg4, u32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9)
{
    Unk80056B88 a;
    D_800BD048 = (Unk800BD048 *)arg2;
    arg2 += sizeof(Unk800BD048);
    arg3 = (arg3 + 3) >> 2;
    arg4 = (arg4 + 3) >> 2;
    arg5 = (arg5 + 3) >> 2;
    a.fC = (s32)arg2;
    arg2 += arg3 * 4;
    a.f4 = arg0;
    a.f8 = arg3 * 4;
    a.f10[0] = (u_int *)arg2;
    a.f0 = arg1;
    arg2 += arg4 * 4;
    a.f10[1] = (u_int *)arg2;
    arg2 += arg4 * 4;
    a.f18[0] = (u_int *)arg2;
    arg2 += arg5 * 4;
    a.f18[1] = (u_int *)arg2;
    arg2 += arg5 * 4;
    a.f20 = arg6;
    a.f22 = arg7;
    a.f24 = arg8;
    a.f26 = arg9;
    func_80056B88(&a);
    func_80056B30();
    func_8002C6A8(0, 0);
    return arg2;
}

void func_80056D7C(void)
{
    s32 flags = (D_800BCD8C->f4 != 0) << 14;
    if (D_800BD048->f5 != 0) {
        flags |= 0x800;
    }
    func_8002C928(D_800BD048->f11038, D_800BD048->f11040, D_800BD048->f1103C, flags, func_80056C9C);
}

s32 func_80056DDC(s32 arg0)
{
    volatile s32 n;
    if (arg0 != 0) {
        if (func_800572C8(D_800BD048) == 0) {
            return 0;
        }
    } else {
        n = 0x78;
        while (func_800572C8(D_800BD048) == 0) {
            func_8002C4DC();
            VSync(0);
            n--;
            if (n < 0) {
                printf(D_80024370);
                D_800BD048->f4 = 1;
                break;
            }
        }
    }
    return 1;
}

s32 func_80056E8C(void)
{
    func_8002C6A8(0, 0);
    DecDCToutCallback(0);
    return 1;
}

s32 func_80056EB8(s32 arg0)
{
    volatile s32 n;
    if (D_800BD048->f4 != 0) {
        return 1;
    }
    D_800BD048->f3 = 0;
    DecDCTin(D_800BD048->f8[D_800BD048->f0], D_800BD048->f5 | 2);
    DecDCTout(D_800BD048->f10[D_800BD048->f1], D_800BD048->f11036);
    n = 0x40000;
    while (func_800572C8(D_800BD048) == 0) {
        if (D_800BD048->f4 == 1 || --n <= 0) {
            if (n <= 0) {
                printf(D_80024370);
                D_800BD048->f4 = 1;
            }
            break;
        }
    }
    func_80057084(D_800BD048, arg0);
    return 0;
}

s32 func_80056FD8(s32 arg0)
{
    if (D_800BD048->f4 != 0) {
        return 1;
    }
    if (func_800572C8(D_800BD048) == 0) {
        return 0;
    }
    D_800BD048->f3 = 0;
    DecDCTin(D_800BD048->f8[D_800BD048->f0], D_800BD048->f5 | 2);
    DecDCTout(D_800BD048->f10[D_800BD048->f1], D_800BD048->f11036);
    func_80057084(D_800BD048, arg0);
    return 0;
}

s32 func_80057084(Unk800BD048 *arg0, s32 arg1)
{
    volatile s32 n;
    volatile s32 done;
    n = 0x40000;
    if (arg1 != 0) {
        return arg0->f3;
    }
    while (arg0->f3 == 0) {
        done = D_800BD048->f4;
        n--;
        if (n <= 0 || done != 0) {
            if (n <= 0) {
                printf(D_80024384);
            }
            arg0->f2 = arg0->f2 == 0;
            arg0->f3 = 1;
            arg0->f28[0] = arg0->f18[arg0->f2].x;
            arg0->f28[1] = arg0->f18[arg0->f2].y;
        }
    }
    return 1;
}

void func_80057170(void)
{
    if (D_800BD048->f5 != 0 && D_800BCE80 > 0) {
        func_80029BD8();
        D_800BCE80 = 0;
    }
    LoadImage((RECT *)D_800BD048->f28, (u_long *)D_800BD048->f10[D_800BD048->f1]);
    D_800BD048->f1 ^= 1;
    D_800BD048->f28[0] += D_800BD048->f28[2];
    if ((s16)D_800BD048->f28[0] < D_800BD048->f18[D_800BD048->f2].x + D_800BD048->f18[D_800BD048->f2].w) {
        DecDCTout(D_800BD048->f10[D_800BD048->f1], D_800BD048->f11036);
    } else {
        D_800BD048->f3 = 1;
        D_800BD048->f2 ^= 1;
        D_800BD048->f28[0] = D_800BD048->f18[D_800BD048->f2].x;
        D_800BD048->f28[1] = D_800BD048->f18[D_800BD048->f2].y;
    }
}

s32 func_800572C8(Unk800BD048 *arg0)
{
    u_int *data;
    Unk8002B9EC *h;
    s32 hh;
    s32 w;
    if (func_8002B9EC(&data, &h) != 0) {
        return 0;
    }
    if (h->f6 == 0) {
        arg0->f4 = 1;
    }
    arg0->f11034 = h->f6;
    hh = h->fA;
    if (arg0->f11032 != hh) {
        arg0->f11032 = hh;
        arg0->f11036 = (hh * (s16)arg0->f28[2]) >> 1;
        arg0->f28[3] = hh;
        arg0->f18[1].h = hh;
        arg0->f18[0].h = hh;
    }
    if (arg0->f11030 != h->f8) {
        w = h->f8;
        arg0->f11030 = w;
        if (arg0->f5 != 0) {
            w = (w * 3) >> 1;
        }
        arg0->f18[1].w = w;
        arg0->f18[0].w = w;
    }
    arg0->f0 ^= 1;
    DecDCTvlc2(data, arg0->f8[arg0->f0], arg0->f30);
    func_8002BBE0(h);
    return 1;
}

void func_800573E8(void)
{
    DrawSync(0);
    if (D_800BCE60->f3A8 == 7 || D_800BCE60->f3A8 == 0x10 || D_800BCE60->f3A8 == 0xC) {
        func_80032F18(0x20000, D_800BCE54->f8);
        return;
    }
    if (D_800BCE60->f39C & D_800BCE60->f3A7) {
        D_800BCD8C->f4 = D_800BCD94[D_800BCE60->f3A8].f2 == 1;
    } else {
        D_800BCD8C->f4 = 0;
    }
    D_800BCE60->f0 |= 0x10000000;
    D_800BCE48->f14 = 0;
    func_80027538(D_800BCE54->f2B8);
    D_800BD044 = func_80027410(0x44);
    D_800BD044->f4[0] = func_80027410(0x400);
    D_800BD044->f4[1] = func_80027410(0x400);
    D_800BD044->f0 = 0;
    D_800BD044->f24 = 0;
    D_800BD044->f26 = 0;
    D_800BD044->f28 = 0;
    D_800BD044->f2A = 0x100;
    D_800BD044->f2C = 0x140;
    D_800BD044->f2E = 0xF0;
    D_800BD044->f30 = 0;
    D_800BD044->f32 = 0x20;
    D_800BD044->f34 = D_800BCD94[D_800BCE60->f3A8].f0;
    D_800BD044->f38 = 0;
    D_800BD044->f3C = 0;
    D_800BD044->f40 = 0x78;
    D_800BD038.x = 0;
    D_800BD038.y = 0;
    D_800BD038.w = 0x140;
    D_800BD038.h = 0xF0;
    ClearImage(&D_800BD038, 1, 1, 1);
    D_800BD038.x = 0;
    D_800BD038.y = 0x100;
    ClearImage(&D_800BD038, 1, 1, 1);
    if (D_800BCD8C->f4 != 0) {
        func_8002CC44(7, 0, 0);
    }
    if (D_800BCE60->f3AC != 0) {
        if (D_800BCE60->f3A8 == 0xC || D_800BCE60->f3A8 == 0x1B) {
            func_80032F18(0x10000, D_800BCE54->f8);
        } else {
            func_80032F18(0x8000, D_800BCE54->f8);
        }
    } else if (D_800BCE60->f3A8 == 0x1D || D_800BCE60->f3A8 == 0x1E) {
        func_80032F18(0x10000, D_800BCE54->f8);
    } else {
        func_80032F18(0x8000, D_800BCE54->f8);
    }
}

void func_80057640(void)
{
    D_800BCE60->f0 &= ~0x10000000;
    D_800BCE48->f14 = 2;
    if (D_800BCD8C->f4 != 0) {
        func_8002CC44(0xFF, 0, 0);
    }
    func_80027538(D_800BCE54->f2B8);
    func_800323F8(D_800BCE54->f2B8);
    D_800BD038.x = 0;
    D_800BD038.y = 0;
    D_800BD038.w = 0x140;
    D_800BD038.h = 0xF0;
    ClearImage(&D_800BD038, 1, 1, 1);
    D_800BD038.x = 0;
    D_800BD038.y = 0x100;
    ClearImage(&D_800BD038, 1, 1, 1);
    func_80037E50();
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80057720);

void func_80057BBC(void)
{
    if (D_800BCE54->f4 == 0x4000) {
        func_800573E8();
    } else if (D_800BCE54->f4 == 0x10000) {
        func_80057640();
    } else {
        s32 i = D_800BCE60->f4;
        D_800BD044->f20 = D_800BD044->fC[i];
        D_800BD044->f1C = D_800BD044->f4[i];
        ClearOTagR(D_800BD044->f20, 2);
        if (func_80057720() != 0) {
            func_80032F18(0x10000, D_800BCE54->f8);
        } else {
            if (D_800BCD8C->f4 != 0) {
                D_800BD044->f1C = func_8002D3F4(D_800BD044->f20, D_800BD044->f1C);
            }
            DrawOTag(D_800BD044->f20 + 1);
        }
    }
}

void func_80057CC4(void)
{
    D_800BCD8C->f8 = 0;
}

s32 func_80057CD0(void)
{
    s32 n;
    D_800BD040 = 0;
    func_8002C6A8(0, 0);
    D_800BCE48->f10 = 0;
    D_800BCE48->f11 = 0;
    D_800BCE48->f12 = 0;
    D_800BCE48->f0 |= 8;
    if (D_800BCE60->f3A8 == 0) {
        D_800BCE60->f3A4++;
        if ((D_800BCE60->f3A4 & 3) != 1) {
            if ((D_800BCE60->input.buttons & 0x300) == 0x300) {
                D_800BCE60->f3A5 = 2;
            } else {
                D_800BCE60->f3A5 = 1;
            }
            return 0x60000002;
        }
    }
    D_800BCD8C->f4 = D_800BCE60->f39C & D_800BCE60->f3A7;
    n = D_800BCD94[D_800BCE60->f3A8].f4;
    if (D_800BCD8C->f4 != 0 && n != 0) {
        D_800BCD8C->f0 = func_80027410(func_8002C5E0(n));
        D_800BCD8C->f8 = 1;
        func_8002C7AC(n, D_800BCD8C->f0, func_80057CC4);
    } else {
        D_800BCD8C->f0 = 0;
        D_800BCD8C->f4 = 0;
    }
    return 0x4000000;
}

s32 func_80057E34(void)
{
    Unk800BCD8C *p = D_800BCD8C;
    s32 **s;
    if (p->f4 == 0 || p->f0 == 0) {
        return 0x4000000;
    }
    if (p->f8 == 0) {
        s = func_80027338(p->f0);
        func_8002722C(func_80027338(*s), **s);
        DrawSync(0);
        return 0x4000000;
    }
    return 0;
}

s32 func_80057EBC(void)
{
    RECT r;
    if (D_800BCE60->f3A8 == 7 || D_800BCE60->f3A8 == 0x10 || D_800BCE60->f3A8 == 0xC) {
        return 0x60000006;
    }
    if (D_800BCE60->f3A8 == 0x1D) {
        return 0x60000008;
    }
    if (D_800BCE60->f3A8 == 0x1E) {
        return 0x60000007;
    }
    if (D_800BD040 == 0) {
        D_800BCE48->f4 = 0;
        D_800BCE48->f14 = 0;
        D_800BCE48->f10 = 0;
        D_800BCE48->f11 = 0;
        D_800BCE48->f12 = 0;
        D_800BCE48->f0 |= 9;
        D_800BCE60->f0 |= 0x10000004;
    }
    D_800BD040++;
    if (D_800BD040 < 3) {
        return 0;
    }
    if (D_800BCE60->f4 == 0) {
        return 0;
    }
    D_800BD044 = func_80027410(0x44);
    D_800BD044->f4[0] = func_80027410(0x400);
    D_800BD044->f4[1] = func_80027410(0x400);
    D_800BD044->f0 = 0;
    D_800BD044->f24 = 0;
    D_800BD044->f26 = 0;
    D_800BD044->f28 = 0;
    D_800BD044->f2A = 0x100;
    D_800BD044->f2C = 0x140;
    D_800BD044->f2E = 0xF0;
    D_800BD044->f30 = 0;
    D_800BD044->f32 = 0x20;
    D_800BD044->f34 = D_800BCD94[D_800BCE60->f3A8].f0;
    D_800BCE80 = 0;
    D_800BD044->f38 = 1;
    D_800BD044->f40 = 0x78;
    r = D_800BCD98[0];
    D_800BD044->f3C = func_80027410(0x26C00);
    StoreImage(&r, D_800BD044->f3C);
    DrawSync(0);
    D_800BD038.x = 0;
    D_800BD038.y = 0;
    D_800BD038.w = 0x1E0;
    D_800BD038.h = 0xF0;
    ClearImage(&D_800BD038, 1, 1, 1);
    D_800BD038.x = 0;
    D_800BD038.y = 0x100;
    ClearImage(&D_800BD038, 1, 1, 1);
    DrawSync(0);
    if (D_800BCD8C->f4 != 0) {
        func_8002CC44(9, 0, 0);
    }
    return 0x4000000;
}

s32 func_80058134(void)
{
    RECT r;
    func_8002C6A8(0, 0);
    DecDCToutCallback(0);
    r = D_800BCD98[0];
    VSync(0);
    LoadImage(&r, D_800BD044->f3C);
    DrawSync(0);
    D_800BCE60->f0 &= ~4;
    return 1;
}
