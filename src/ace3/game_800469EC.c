#include "common.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

typedef struct { u8 f0; u8 f1; s16 f2; s16 f4; s16 f6; } Unk800BCFEC_8;
/* The primitives of one frame: 0x800BCFEC has one for each draw buffer. */
typedef struct {
    SPRT f0[0x20];
    POLY_FT4 f280[0x20];
    DR_TPAGE f780;
} Unk800BCFE8;
typedef struct {
    Unk800BCFE8 *f0[2];
    Unk800BCFEC_8 f8[0x20];
    s32 f108;
    s32 f10C;
    s32 f110;
    s32 f114;
    s32 f118;
    s32 f11C;
} Unk800BCFEC;

typedef struct { s32 f0; char pad4[8]; } Unk800BCEF4;
typedef struct { u16 f0; u8 f2; u8 f3; char pad4[0x10]; } Unk800BCF0C;
typedef struct { s16 f0; u8 f2; u8 f3; s16 f4; s16 f6; } Unk800BCEE0;
typedef struct { char pad0[2]; u16 f2; u8 f4[8]; } Unk800BCEEC;

/* The part at 0x3B8 of what 0x800BCE60 points to. */
typedef struct { char pad0; u8 f1; char pad2[4]; u8 f6; char pad7; } Unk800BCE60_3B8_390;
typedef struct { u8 f0; u8 f1; } Unk800BCE60_3B8_C;
typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    u8 f4;
    u8 f5;
    char pad6[2];
    s16 f8;
    u8 fA;
    u8 fB;
    Unk800BCE60_3B8_C fC[450];
    Unk800BCE60_3B8_390 f390[1];
} Unk800BCE60_3B8;
#define D_800BCE60_3B8 ((Unk800BCE60_3B8 *)((char *)D_800BCE60 + 0x3B8))

typedef struct { u16 f0; u16 f2; u8 *f4; } Unk8004D038;
typedef struct { u8 f0; u8 f1; s16 f2; s32 f4; Unk8004D038 f8[2]; s32 f18; } Unk800B1A10;

Unk800BCFEC *D_800BCFEC;
Unk800BCFE8 *D_800BCFE8;
Unk800BCEC0 *D_800BCEC0;
u8 D_800BCEDE;
Unk800BCEF4 *D_800BCEF4;
s32 *D_800BCF18;
Unk800BCF0C *D_800BCF0C;
u8 *D_800BCF1C;
Unk800BCEE0 *D_800BCEE0;
Unk800BCEF8 *D_800BCEF8;
struct { char pad0[0xC]; u16 fC; } *D_800BCEB4;
Unk800BCEEC *D_800BCEEC;
Unk800BCE54 *D_800BCE54;
Unk800BCE4C **D_800BCE5C;
u8 D_800BCEF1;
struct { char pad0[0x10]; s32 f10; s32 f14; s32 f18; s32 f1C; } *D_800BCEB0;
u8 D_800BCEF0;
u8 D_800BCEE8;
Unk800BCF00 *D_800BCF00;
Unk800BCF24 *D_800BCF24;
Unk800BCF44 *D_800BCF44;
Unk800BCF38 *D_800BCF38;
Unk800BCF40 *D_800BCF40;
Unk800BCF48 *D_800BCF48;
extern s32 D_800B17C4[];
Unk800BCEFC *D_800BCEFC;
Unk800BCF04 *D_800BCF04;
Unk800BCE4C **D_800BCE4C;
Unk800BCF2C *D_800BCF2C;
Unk800BCF28 *D_800BCF28;
Unk800BCF30 *D_800BCF30;
Unk800BCF20 *D_800BCF20;
extern VECTOR D_800B17F0[];
extern u8 D_800B1880[][8];
extern u16 D_800B18C0[];
extern u8 D_800B18D4[][8];
extern struct { char pad0[2]; u8 f2; char pad3; } D_800B1914[];
extern u8 D_800B1FC0[];
extern struct { char pad0[8]; s32 f8; Unk80071770 fC; char pad24[0x38]; } D_800C6630[2];
extern u8 D_800B17E8[];
extern Unk80071770 D_800C71A0[0x40];
extern u8 D_800C77A0[0x40];
extern Unk800B1A10 D_800B1A10[];
extern struct { char pad[0xC]; } D_800B19B0[];


void func_8004BA7C(s32 arg0);
void func_80072780(Unk80071770 *arg0);
s32 func_80044188(s32 arg0, VECTOR *arg1, s16 arg2, SVECTOR *arg3);
s32 func_80054DBC(void);
s32 func_80044034(s32 arg0);
void func_8004CA28(void);
void func_8004C86C(void);
void func_8004CE9C(void);
void func_8004C824(void);
s32 func_80047B00(s32 arg0);
s32 func_80047D68(s32 arg0);
void func_80081298(VECTOR *arg0, void *arg1, s32 arg2);
void func_80038320(s32 arg0);
s32 func_8004D124(u8 c);
void func_8004E0FC(s32 arg0);
void func_8004E124(s32 arg0);
void func_80081C30(VECTOR *arg0, void *arg1, s32 arg2, s32 arg3);
s32 func_8004409C(s32 arg0);
s32 func_80044360(s32 arg0, VECTOR *arg1);
s32 func_80044474(s32 arg0, VECTOR *arg1);
void func_8002F19C(s32 arg0, s32 arg1);
void func_8004D038(Unk8004D038 *arg0);
void func_8004E94C(s32 arg0);
void func_8004C338(s32 arg0);
s32 func_8005650C(void);
int func_8002DD7C(int a0);
void func_8002F770(s32 *arg0, void *arg1);
void func_8002F9AC(void *arg0);

/* Used by this file alone; defined in another. */

extern Unk800BD080 *D_800BD080;
extern Unk800C6D80 D_800C6D80[];
s32 func_80047470(s32);
s32 func_800475B0(s32);
s32 func_800476F0(s32);
s32 func_8004781C(s32);
s32 func_80050720(s32);
s32 func_800508D0(s32);
s32 func_80050BB4(s32);
s32 func_80050DE8(s32);
s32 func_80051010(s32);
s32 func_80051304(s32);
s32 func_800513D8(s32);

void func_800469EC(void)
{
    s32 i;
    u32 one;
    Unk800BCE4C *obj;
    Unk800BCEC0 *p;

    for (i = 2; i < 32; i++) {
        obj = D_800BCE5C[i];
        p = &D_800BCEC0[i];
        if (~obj->f0 & 0xC000)
            continue;
        if (D_800C6FD0[i] & 2) {
            D_800C6FD0[i] &= ~0x100000;
            p->f3D = 12;
            if (p->f1C == 6)
                p->f1C = 0;
            continue;
        }
        if (p->f1C == 5) {
            D_800C6FD0[i] &= ~0x100000;
            func_80050DE8(i);
            continue;
        }
        if (p->f1C == 6) {
            D_800C6FD0[i] &= ~0x100000;
            func_80051010(i);
            continue;
        }
        if (p->f1C == 7) {
            func_80051304(i);
            continue;
        }
        if (p->f1C == 8) {
            func_800513D8(i);
            continue;
        }
        if (D_800C6FD0[i] & 0x100000)
            continue;
        func_8004781C(i);
        if (p->f3C == 11)
            continue;
        if (func_800476F0(i)) {
            p->f3D = 11;
            p->f60 = func_800464B0(i);
            p->f3F = p->f1F;
            p->f44 = p->f20;
            continue;
        }
        if (p->f3C == 10)
            continue;
        if (func_800475B0(i) || func_80047470(i)) {
            p->f3D = 10;
            p->f60 = func_800464B0(i);
            p->f3F = p->f1F;
            continue;
        }
        if (p->f3C == 7)
            continue;
        one = 1;
        if (D_800BD080->f0 & (one << i)) {
            p->f3D = 7;
            p->f60 = func_800464B0(i);
            continue;
        }
        if (p->f3C == 5)
            continue;
        if ((obj->f0 & 0x1C0) != 0x40 && (D_800C6ED0[i]->f0 & 0x2000000) &&
            D_800BCE60->f394 != 3) {
            p->f3D = 5;
            p->f60 = func_800464B0(i);
            continue;
        }
        switch (p->f1C) {
        case 2:
        case 4:
            func_800508D0(i);
            break;
        case 9:
        case 10:
            func_80050BB4(i);
            break;
        case 1:
        case 3:
        case 5:
        case 6:
        case 7:
        case 8:
        default:
            func_80050720(i);
            break;
        }
        if (p->f60 == 0xFF || (u32)(p->f1C - 9) < 2)
            continue;
        if (p->fB6 > D_800BCEF8[i].f18->f14) {
            p->f60 = func_800464B0(i);
            continue;
        }
        if (p->f60 && (~D_800C6FD0[p->f60] & 1)) {
            p->f60 = 0xFF;
            continue;
        }
        if (D_800C6D80[i].b == 0xFF) {
            p->f60 = 0xFF;
            continue;
        }
        D_800C6FD0[i] |= 0x10000;
    }
}

void func_8004F4D8(s32);
void func_8004ED9C(s32);
void func_8004EE68(s32);
void func_8004EF80(s32);
void func_8004F034(s32);
void func_8004F0C8(s32);
void func_8004F570(s32);
s32 func_8004FB28(s32);
void func_8004FBA4(s32);
void func_8004FC04(s32);
void func_8004FCF0(s32);
void func_8004FD38(s32);
s32 func_8004FD9C(s32);
void func_8004FF88(s32);
void func_800500EC(s32);
void func_80050134(s32);
void func_80050184(s32);
void func_800502D4(s32);
void func_80050534(s32);

void func_80046DFC(void)
{
    int i;
    Unk800BCEC0 *p;
    unsigned inp;

    for (i = 2; i < 0x20; i++) {
        inp = D_800BCE5C[i]->f0;
        p = &D_800BCEC0[i];
        if ((~inp & 0xC000) != 0)
            continue;
        if (p->f1C == 6)
            continue;
        if (p->f3C != p->f3D) {
            p->f3C = p->f3D;
            p->f3E = 0;
        }
        switch (p->f3C) {
        case 0: func_8004F4D8(i); break;
        case 1: func_8004ED9C(i); break;
        case 2: func_8004EE68(i); break;
        case 3: func_8004EF80(i); break;
        case 4: func_8004F034(i); break;
        case 5: func_8004F0C8(i); break;
        case 7: func_8004F570(i); break;
        case 10: func_8004FB28(i); break;
        case 11: func_8004FBA4(i); break;
        case 12: func_8004FC04(i); break;
        case 14: func_8004FCF0(i); break;
        case 15: func_8004FD38(i); break;
        case 16: func_8004FD9C(i); break;
        case 17: func_8004FF88(i); break;
        case 18: func_800500EC(i); break;
        case 19: func_80050134(i); break;
        case 20: func_80050184(i); break;
        case 21: func_800502D4(i); break;
        case 22: func_80050534(i); break;
        default: break;
        }
        if (p->f3D == 0xFF) {
            p->f3C = p->f3D;
            p->f0 |= 0x200000;
        }
    }
}

s32 func_80049AF8(s32);
s32 func_8004966C(s32);
void func_8004960C(s32);
void func_80049C4C(s32);
s32 func_80049A1C(s32);
void func_8004986C(s32);
s32 func_80049E28(s32);
s32 func_80049EC4(s32);
s32 func_80049F38(s32);
s32 func_8004A2D8(s32);
s32 func_8004A394(s32);
s32 func_8004A474(s32);
s32 func_8004A56C(s32);
s32 func_8004A678(s32);
s32 func_8004A7E8(s32);
void func_8004AA3C(s32);
s32 func_8004AC90(s32);
void func_8004AD98(s32);
void func_8004AFAC(s32);
void func_8004B108(s32);
void func_8004B308(s32);
void func_8004B3C8(s32);
void func_8004B4D8(s32);
void func_8004B6E4(s32);
s32 func_8004A018(s32);
void func_8004A0C0(s32);
void func_8004B88C(s32);
void func_80044A6C(s32);
void func_80044C28(s32);

void func_8004701C(void)
{
    s32 i;
    Unk800BCE4C *obj;
    Unk800BCEC0 *p;

    for (i = 2; i < 32; i++) {
        obj = D_800BCE5C[i];
        p = &D_800BCEC0[i];
        if (~obj->f0 & 0xC000)
            continue;
        if (p->f1C == 6)
            continue;
        if (p->f62 != p->f63) {
            p->f0 &= ~0x400000;
            p->f62 = p->f63;
            p->f64 = 0;
            p->f66 = 0;
            obj->f30.vx = 0;
            obj->f30.vy = 0;
            obj->f30.vz = 0;
        }
        switch (p->f62) {
        case 4:
            if (D_800BCEF8[i].f14->f0 == 1) {
                func_80049AF8(i);
            } else if ((p->f3C != 3 && D_800BCEF8[i].f18->f0 == 0) ||
                       D_800BCE60->f38C == 32 || D_800BCE60->f38C == 47 ||
                       D_800BCE60->f38C == 53) {
                func_8004966C(i);
            } else {
                func_8004960C(i);
            }
            break;
        case 5:
            if (D_800BCEF8[i].f14->f0 == 1)
                func_80049AF8(i);
            else if (D_800BCEF8[i].f14->f0 == 3)
                func_80049C4C(i);
            else
                func_80049A1C(i);
            break;
        case 6: func_80049AF8(i); break;
        case 7: func_8004986C(i); break;
        case 0: func_80049E28(i); break;
        case 8: func_80049EC4(i); break;
        case 9: func_80049F38(i); break;
        case 10: func_8004A2D8(i); break;
        case 11: func_8004A394(i); break;
        case 13: func_8004A474(i); break;
        case 14: func_8004A56C(i); break;
        case 12: func_8004A678(i); break;
        case 15:
        case 16:
        case 17: func_8004A7E8(i); break;
        case 25: func_8004AA3C(i); break;
        case 26: func_8004AC90(i); break;
        case 27: func_8004AD98(i); break;
        case 30: func_8004AFAC(i); break;
        case 31: func_8004B108(i); break;
        case 40: func_8004B308(i); break;
        case 41: func_8004B3C8(i); break;
        case 42: func_8004B4D8(i); break;
        case 43: func_8004B6E4(i); break;
        case 50: func_8004A018(i); break;
        case 51: func_8004A0C0(i); break;
        case 52: func_8004B88C(i); break;
        }
        p->f66++;
        if (p->f63 == 0xFF) {
            p->f0 |= 0x400000;
            p->f62 = p->f63;
            obj->f30.vx = 0;
            obj->f30.vy = 0;
            obj->f30.vz = 0;
        }
    }
    for (i = 2; i < 32; i++) {
        if ((~D_800BCE5C[i]->f0 & 0xC000) == 0 && D_800BCEC0[i].f1C != 6)
            func_80044A6C(i);
    }
    for (i = 2; i < 32; i++) {
        if ((~D_800BCE5C[i]->f0 & 0xC000) == 0 && D_800BCEC0[i].f1C != 6)
            func_80044C28(i);
    }
}

s32 func_80047470(s32 arg0)
{
    Unk800BCE4C *e = D_800BCE5C[arg0];
    Unk800BCF24 *q = D_800BCEF8[arg0].f14;
    s32 lim = D_800BCEF8[arg0].f18->f8;
    s32 y = e->f8.vy;
    s32 t;
    s32 a;
    s32 b;

    if (lim < y) {
        return 2;
    }
    if (((VECTOR *)e->f38)->vy <= 0) {
        return 0;
    }
    t = (lim - y) / ((VECTOR *)e->f38)->vy;
    if (t < 0) {
        return 2;
    }
    a = e->f18.vz / ((s16)q->f18 >> 1);
    if (a < 0) {
        a = -a;
    }
    b = -e->f18.vx / ((s16)q->f1A >> 1);
    if (b < 0) {
        b = 0;
    }
    a += b + 2;
    return a >= t;
}

s32 func_800475B0(s32 arg0)
{
    Unk800BCE4C *e = D_800BCE5C[arg0];
    Unk800BCF24 *q = D_800BCEF8[arg0].f14;
    s32 lim = D_800BCEF8[arg0].f18->f4;
    s32 y = e->f8.vy;
    s32 t;
    s32 a;
    s32 b;

    if (y < lim) {
        return 2;
    }
    if (((VECTOR *)e->f38)->vy >= 0) {
        return 0;
    }
    t = (lim - y) / ((VECTOR *)e->f38)->vy;
    if (t < 0) {
        return 2;
    }
    a = e->f18.vz / ((s16)q->f18 >> 1);
    if (a < 0) {
        a = -a;
    }
    b = -e->f18.vx / ((s16)q->f1C >> 1);
    if (b < 0) {
        b = 0;
    }
    a += b + 2;
    return a >= t;
}

s32 func_800476F0(s32 arg0)
{
    Unk800BCE4C *e = D_800BCE5C[arg0];
    s32 x;
    s32 y;
    s32 z;
    s32 z2;

    x = e->f8.vx;
    if (x < D_800BCEB0->f10 || x > D_800BCEB0->f14 || (z = e->f8.vz) < D_800BCEB0->f18 || z > D_800BCEB0->f1C) {
        return 2;
    }
    x += ((VECTOR *)e->f38)->vx << 8;
    z2 = z + (((VECTOR *)e->f38)->vz << 8);
    if (x < D_800BCEB0->f10 || x > D_800BCEB0->f14 || z2 < D_800BCEB0->f18 || z2 > D_800BCEB0->f1C) {
        return 1;
    }
    y = e->f8.vy + (((VECTOR *)e->f38)->vy << 8);
    if (D_800BCE60->f38C == 0x2A) {
        if (y > 0x3A98000) {
            return 1;
        }
        if (y < (s32)0xF15A0000) {
            return 1;
        }
    }
    if (D_800BCE60->f38C == 0x3A && y > (s32)0xFFD00000) {
        return 1;
    }
    return 0;
}

s32 func_8004781C(s32 arg0)
{
    Unk800BCE4C *e = D_800BCE5C[arg0];
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    VECTOR tgt;

    p->f0 |= 0x3000000;
    if (p->f1C == 2 || p->f1C == 4 || p->f1C == 9 || p->f1C == 0xA) {
        tgt = D_800BCE5C[p->f1F]->f8;
    } else {
        tgt = p->f20;
    }
    if (tgt.vx + p->f30 >= e->f8.vx && tgt.vx - p->f30 <= e->f8.vx && tgt.vz + p->f30 >= e->f8.vz && tgt.vz - p->f30 <= e->f8.vz) {
        p->f0 &= ~0x1000000;
    }
    if (p->f1C == 2 || p->f1C == 4 || p->f1C == 9 || p->f1C == 0xA) {
        if (tgt.vx + p->f34 >= e->f8.vx && tgt.vx - p->f34 <= e->f8.vx && tgt.vz + p->f34 >= e->f8.vz && tgt.vz - p->f34 <= e->f8.vz
            && tgt.vy + 0x800000 >= e->f8.vy && tgt.vy - 0x800000 <= e->f8.vy) {
            p->f0 &= ~0x2000000;
        }
    } else {
        if (tgt.vx + p->f34 >= e->f8.vx && tgt.vx - p->f34 <= e->f8.vx && tgt.vz + p->f34 >= e->f8.vz && tgt.vz - p->f34 <= e->f8.vz) {
            p->f0 &= ~0x2000000;
        }
    }
    return 0;
}

s32 func_80047A54(void)
{
    Unk800BCEC0 *p;
    s32 i;

    for (i = 2; i < 0x20; i++) {
        p = &D_800BCEC0[i];
        if (!(~D_800C6FD0[i] & 0x10000)) {
            D_800C6FD0[i] &= ~0x10000;
            if (p->f60 == 0xFF) {
                return 0;
            }
            if (func_80047B00(i) == 1) {
                func_80047D68(i);
            }
        }
    }
}

void func_800831D0(VECTOR *, SVECTOR *, s32, s32);

s32 func_80047B00(s32 i)
{
    s32 score = 0;
    Unk800BCEC0 *p = &D_800BCEC0[i];
    Unk800BCE4C *obj = D_800BCE5C[i];
    Unk800BCF40 *rule = D_800BCEF8[i].f20;
    VECTOR *pos;

    if (!rule)
        return 1;
    if (p->fA0 < rule->f4) {
        switch (D_800BCEF8[i].f18->f0) {
        case 0:
            if (p->fB4 > 0x800 && p->fB4 < 0x2000)
                score++;
            break;
        case 1:
            if (p->fB4 > 0x100 && p->fB4 < 0x1000)
                score++;
            break;
        case 2:
            if (p->fB4 < 0x1000)
                score++;
            break;
        case 3:
            if (p->fB4 < 0x1000)
                score++;
            break;
        }
        switch (rule->f0) {
        case 1:
            if ((p->f5C.word & 0x41) == 0x40)
                score++;
            break;
        case 2:
            if ((p->f5C.word & 0x43) == 0x40)
                score++;
            break;
        case 3:
            if ((p->f5C.word & 0x27) == 0x20)
                score++;
            break;
        case 4:
            if ((p->f5C.word & 0x41) == 0x40)
                score++;
            break;
        case 6:
            if ((p->f5C.word & 0x13) == 0x10)
                score++;
            break;
        case 5:
            if ((p->f5C.word & 0x50) == 0x50) {
                u32 count = p->f5C.parts.count;
                pos = &obj->f8;
                if (count & 1)
                    score++;
                func_800831D0(pos, &obj->f18, (count & 0xF) << 6, 0);
                if ((p->f5C.parts.count & 0xF) == 0)
                    func_8002F3C0(0xD, pos, 0);
            }
            break;
        default:
            break;
        }
        if (score == 2) {
            func_8006B034(obj->f0, (Unk80071770 *)&obj->f8, obj->f38, rule->f0 - 1);
        }
    } else {
        p->f5C.parts.count = 0;
        return 1;
    }
    p->f5C.parts.count++;
    return 0;
}

extern Unk800C6EA0 D_800C6EA0;
Unk800BD080_C8 *func_80068800(s32, void *, void *, s32, s32);
Unk800BD080_C8 *func_800689E8(s32, void *, void *, s32);
Unk800BD080_C8 *func_80068BA8(s32, void *, void *, s32);
Unk800BD080_C8 *func_80068C0C(s32, void *, void *, s32);
s32 func_80068C80(s32, void *, void *, s32);
s32 func_80048C0C(s32 event, s32 delay, u8 selector);

/* The caller ignores v0. Some paths leave it unspecified. */
s32 func_80047D68(s32 i)
{
    Unk800BCEC0 *p = &D_800BCEC0[i];
    Unk800BCE4C *obj = D_800BCE5C[i];
    Unk800BCE4C *target = D_800BCE5C[p->f60];
    Unk800BCF38 *cfg = D_800BCEF8[i].f1C;
    Unk800BCF44 *params = D_800BCEF8[i].f18;
    s32 delay;
    s32 kind;
    s32 mode;
    s32 flags;

    if (!cfg || !cfg->f0)
        return 0;
    if (D_800BCE60->f38C == 0x17 && D_800BCE54->f8 == 0) {
        if (obj->f8.vy > -0x3C00000)
            return 0;
        if (abs(obj->f8.vx) < 0x9470000)
            return 0;
        if (abs(obj->f8.vz) < 0x9470000)
            return 0;
    }
    if (p->f60 < 32) {
        u32 one = 1;
        if (D_800BD080->f0 & (one << p->f60)) {
            p->f5C.parts.timer = 0;
            return 0;
        }
    } else {
        u32 mask = 1U << (p->f60 - 32);
        if (D_800BD080->f4 & mask) {
            p->f5C.parts.timer = 0;
            return 0;
        }
    }
    if (p->fB4 < cfg->f4 && p->fA0 <= cfg->f8) {
        p->f5C.parts.timer++;
    } else {
        p->f5C.parts.timer = 0;
        return 0;
    }
    delay = params->f16;
    if (obj->f0 & 0x80) {
        if (D_800BCE60->f394 == 0)
            delay *= 2;
        if (D_800BCE60->f394 >= 2) {
            delay >>= 1;
            if (delay < 60)
                delay = 60;
        }
    }
    if (p->f5C.parts.timer >= delay || (p->f60 && (~D_800C6FD0[p->f60] & 0x400))) {
        kind = cfg->f0;
        if (kind == 3 && (D_800C6FD0[p->f60] & 0x400))
            kind = 1;
        switch (kind) {
        case 1:
        case 4:
            if (D_800BCE60->f394 == 0 && (obj->f0 & 0x80))
                mode = 0;
            else
                mode = D_800BCEF8[i].f18->f0;
            switch (mode) {
            case 0:
                flags = 0x8000002;
                break;
            case 1:
                flags = 0x102;
                break;
            case 2:
                flags = 0x10102;
                break;
            case 3:
                if (obj->f0 & 0x40)
                    flags = 0x20202;
                else if (D_800BCE60->f394 == 3)
                    flags = 0x20202;
                else
                    flags = 0x10202;
                break;
            default:
                flags = 0x10202;
                break;
            }
            func_80068800(obj->f0, &obj->f8, obj->f38, target->f0, flags);
            break;
        case 2:
            func_80068C0C(obj->f0, &obj->f8, obj->f38, target->f0);
            break;
        case 3:
            func_80068C80(obj->f0, &obj->f8, obj->f38, target->f0);
            break;
        case 8:
            func_80068BA8(obj->f0, &obj->f8, obj->f38, target->f0);
            break;
        case 9:
            func_800689E8(obj->f0, &obj->f8, obj->f38, target->f0);
            break;
        }
        p->f5C.parts.timer = 0;
        if (D_800C6FD0[i] & 0x800000) {
            if ((D_800BCE5C[i]->f0 & 0x40) && p->f60 < 32)
                func_80048C0C(3, 0, D_800BCEF8[i].f10->f3);
            if (D_800BCE5C[i]->f0 & 0x80)
                func_80048C0C(7, 0, D_800BCEF8[i].f10->f3);
        }
    }
    if (p->f60)
        return 0;
    if (p->f5C.parts.timer > (delay >> 1) && p->f5C.parts.timer < params->f16)
        D_800C6EA0.f2C |= 1;
    if (p->f5C.parts.timer == (delay >> 2)) {
        if ((D_800C6FD0[i] & 0x800000) && (obj->f0 & 0x80))
            func_80048C0C(6, 0, D_800BCEF8[i].f10->f3);
        else
            func_80048C0C(0, 0, 0);
    }
}

void func_8004833C(void)
{
    s32 id[2] = { -1, -1 };
    s32 out[2];
    s32 dist[2] = { 0x8000, 0x8000 };
    s32 i;
    s32 d;

    for (i = 2; i < 0x20; i++) {
        if (!(~D_800C6FD0[i] & 1) && !(D_800C6FD0[i] & 0x400000)) {
            if (D_800C6ED0[i]->f20 & 0x10000) {
                d = func_80083DFC(&D_800BCE54->f28->f4, &D_800BCE5C[i]->f8);
            } else {
                d = 0x8000;
            }
            if (d < dist[0]) {
                dist[1] = dist[0];
                dist[0] = d;
                id[1] = id[0];
                id[0] = i;
            } else if (d < dist[1]) {
                dist[1] = d;
                id[1] = i;
            }
            if (dist[0] == 0x8000) {
                id[0] = -1;
            }
            if (dist[1] == 0x8000) {
                id[1] = -1;
            }
        }
    }
    func_8002F770(id, out);
    if (D_800C6630[0].f8 != -1) {
        D_800C6630[0].fC = *(Unk80071770 *)&D_800BCE5C[D_800C6630[0].f8]->f8;
    }
    if (D_800C6630[1].f8 != -1) {
        D_800C6630[1].fC = *(Unk80071770 *)&D_800BCE5C[D_800C6630[1].f8]->f8;
    }
    func_8002F9AC(&D_800BCE54->f28->f4);
}

void func_8004856C(void)
{
    Unk800BCE60_3B8 *p = D_800BCE60_3B8;
    VECTOR *pos;
    s32 x;
    s32 z;

    p->f0 = 0;
    p->f1 = 0;
    p->f2 = 0;
    p->f4 = D_800BCE60->f38C;
    p->f5 = D_800BCE60->f38C;
    p->fB = 4;
    p->fA = 0;
    p->f8 = 0;
    *((u8 *)D_800BCE60 + 0x956) = 0;
    pos = &D_800BCE5C[0]->f8;
    x = ((pos->vx >> 12) + 0x40000) >> 11;
    if (x < 0) {
        x = 0;
    }
    if (x >= 0x100) {
        x = 0xFF;
    }
    p->fC[p->f8].f0 = x;
    z = ((pos->vz >> 12) + 0x40000) >> 11;
    if (z < 0) {
        z = 0;
    }
    if (z >= 0x100) {
        z = 0xFF;
    }
    p->fC[p->f8].f1 = z;
}

void func_80048658(void)
{
    Unk800BCE60_3B8 *p = D_800BCE60_3B8;
    VECTOR *pos = &D_800BCE5C[0]->f8;
    s32 v;

    if (*(s32 *)&D_800BCE54->fC % 120 == 0 && p->f8 < 450) {
        v = ((pos->vx >> 12) + 0x40000) >> 11;
        if (v < 0) {
            v = 0;
        }
        if (v >= 0x100) {
            v = 0xFF;
        }
        p->fC[p->f8].f0 = v;
        v = ((pos->vz >> 12) + 0x40000) >> 11;
        if (v < 0) {
            v = 0;
        }
        if (v >= 0x100) {
            v = 0xFF;
        }
        p->fC[p->f8].f1 = v;
        p->f8++;
    }
    p->f2++;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_80048758);

void func_80048A40(void)
{
    Unk800BCE60_3B8 *p = D_800BCE60_3B8;

    p->fB = func_80054DBC();
    p->f2 = D_800BCEB4->fC;
}

s32 func_80048A80(void)
{
    Unk800BCE60_3B8_390 *e;
    s32 i;

    for (i = D_800BCE60_3B8->fA - 1; i >= 0; i--) {
        e = &D_800BCE60_3B8->f390[i];
        if (e->f1 == 0) {
            return e->f6;
        }
    }
    return -1;
}

s32 func_80048AD4(s32 arg0)
{
    Unk800BCEE0 *p = &D_800BCEE0[D_800BCF1C[arg0]];

    while (p->f0 != 0) {
        func_8005E460(p->f2, p->f3, p->f6);
        p++;
    }
    return 0;
}

s32 func_80048B48(void)
{
    Unk800BCEE0 *p;
    s32 i;

    for (i = 0; i < 0x20; i++) {
        p = &D_800BCEE0[D_800BCF1C[i]];
        while (p->f0 != 0) {
            func_8005E460(p->f2, p->f3, p->f4);
            p++;
        }
    }
    return 0;
}

void func_80048BDC(void)
{
    D_800C7190.f4 = 1;
    D_800C7190.flags = 0;
    D_800C7190.f9 = 0xFF;
    D_800C7190.f6 = -1;
    D_800C7190.f8 = 0xFF;
    D_800C7190.fA = 0;
}

extern u8 D_800B1518[];
extern u8 D_800B1520[];
extern u8 D_800B17C0[];
s32 func_8004925C(s32 arg0, s32 arg1, s32 arg2);

/* All callers supply events 0 through 9. */
s32 func_80048C0C(s32 event, s32 delay, u8 selector)
{
    s32 mission = D_800BCE60->f38C;
    u8 cue;
    s32 index;
    u32 mask;

    if (~D_800BCE54->f4 & 4)
        return 0;
    if (D_800C7190.f4 != 1)
        return 0;
    switch (event) {
    case 0:
        if (D_800BCE54->fC & 7)
            return 0;
        if (~D_800C7190.flags & 0x10) {
            selector = D_800B1520[mission * 11 + 0];
            if (!selector)
                return 0;
            cue = 0x68;
            D_800C7190.flags |= 0x10;
        } else if (~D_800C7190.flags & 0x20) {
            selector = D_800B1520[mission * 11 + 1];
            if (!selector)
                return 0;
            cue = 0x69;
            D_800C7190.flags |= 0x20;
        } else {
            return 0;
        }
        break;
    case 1:
        if (D_800BCE54->fC & 3)
            return 0;
        if (~D_800C7190.flags & 0x40) {
            selector = D_800B1520[mission * 11 + 2];
            if (!selector)
                return 0;
            cue = 0x6A;
            D_800C7190.flags |= 0x40;
        } else if (~D_800C7190.flags & 0x80) {
            selector = D_800B1520[mission * 11 + 3];
            if (!selector)
                return 0;
            cue = 0x6B;
            D_800C7190.flags |= 0x80;
        } else {
            return 0;
        }
        break;
    case 2:
        if (D_800BCE54->fC & 3)
            return 0;
        if (D_800C7190.flags & 0x100)
            return 0;
        selector = D_800B1520[mission * 11 + 4];
        if (!selector)
            return 0;
        cue = 0x6C;
        D_800C7190.flags |= 0x100;
        break;
    case 3:
        if (D_800BCE54->fC & 3)
            return 0;
        if (selector >= 7)
            return 0;
        index = D_800B1518[selector];
        if (selector != D_800B1520[index + mission * 11])
            return 0;
        if (index == 0xFF)
            return 0;
        mask = 1U << index;
        if (D_800C7190.flags & mask)
            return 0;
        cue = D_800B17C0[index];
        D_800C7190.flags |= mask;
        break;
    case 4:
        if (D_800BCE54->fC & 7)
            return 0;
        if (D_800C7190.flags & 0x200)
            return 0;
        if (selector != D_800B1520[mission * 11 + 9])
            return 0;
        D_800C7190.flags |= 0x200;
        cue = 0x75;
        break;
    case 5:
        if (D_800BCE54->fC & 7)
            return 0;
        if (D_800C7190.flags & 0x400)
            return 0;
        if (selector != D_800B1520[mission * 11 + 10])
            return 0;
        D_800C7190.flags |= 0x400;
        cue = 0x76;
        break;
    case 6:
        if (D_800BCE54->fC & 7)
            return 0;
        if (!func_8004925C(selector, mission, 6))
            return 0;
        if (selector == 1 && (~D_800C7190.flags & 0x800)) {
            cue = 0x78;
            D_800C7190.flags |= 0x800;
        } else if (selector == 4 && (~D_800C7190.flags & 0x1000)) {
            cue = 0x79;
            D_800C7190.flags |= 0x1000;
        } else {
            return 0;
        }
        break;
    case 7:
        if (D_800BCE54->fC & 3)
            return 0;
        if (!func_8004925C(selector, mission, 7))
            return 0;
        if (selector == 1 && (~D_800C7190.flags & 0x2000)) {
            cue = 0x7A;
            D_800C7190.flags |= 0x2000;
        } else if (selector == 4 && (~D_800C7190.flags & 0x4000)) {
            cue = 0x7B;
            D_800C7190.flags |= 0x4000;
        } else {
            return 0;
        }
        break;
    case 8:
        if (D_800BCE54->fC & 15)
            return 0;
        if (!func_8004925C(selector, mission, 8))
            return 0;
        if (selector == 1 && (~D_800C7190.flags & 0x8000)) {
            cue = 0x7C;
            D_800C7190.flags |= 0x8000;
        } else if (selector == 4 && (~D_800C7190.flags & 0x10000)) {
            cue = 0x7D;
            D_800C7190.flags |= 0x10000;
        } else {
            return 0;
        }
        break;
    case 9:
        if (D_800BCE54->fC & 7)
            return 0;
        if (!func_8004925C(selector, mission, 9))
            return 0;
        if (selector == 1 && (~D_800C7190.flags & 0x20000)) {
            cue = 0x7E;
            D_800C7190.flags |= 0x20000;
        } else if (selector == 4 && (~D_800C7190.flags & 0x40000)) {
            cue = 0x7F;
            D_800C7190.flags |= 0x40000;
        } else {
            return 0;
        }
        break;
    }
    D_800C7190.f9 = cue;
    D_800C7190.f6 = delay;
    D_800C7190.fA = selector;
    return 1;
}

s32 func_8004925C(s32 arg0, s32 arg1, s32 arg2)
{
    if (arg1 < 0x1F) {
        return 0;
    }
    if (arg1 == 0x1F) {
        arg1 = 0;
    } else if (arg1 == 0x20) {
        arg1 = 1;
    } else if (arg1 == 0x21) {
        arg1 = 2;
    } else if (arg1 == 0x26) {
        arg1 = 3;
    } else if (arg1 == 0x27) {
        arg1 = 4;
    } else if (arg1 == 0x2F) {
        arg1 = 5;
    } else if (arg1 == 0x30) {
        arg1 = 6;
    } else if (arg1 == 0x35) {
        arg1 = 7;
    } else if (arg1 == 0x3A) {
        arg1 = 8;
    } else {
        return 0;
    }
    if (arg0 == 1) {
        if (arg2 == 6) {
            return D_800B17C4[arg1] & 0x10000000;
        }
        if (arg2 == 7) {
            return D_800B17C4[arg1] & 0x100000;
        }
        if (arg2 == 8) {
            return D_800B17C4[arg1] & 0x1000;
        }
        if (arg2 == 9) {
            return D_800B17C4[arg1] & 0x10;
        }
    } else if (arg0 == 4) {
        if (arg2 == 6) {
            return D_800B17C4[arg1] & 0x1000000;
        }
        if (arg2 == 7) {
            return D_800B17C4[arg1] & 0x10000;
        }
        if (arg2 == 8) {
            return D_800B17C4[arg1] & 0x100;
        }
        if (arg2 == 9) {
            return D_800B17C4[arg1] & 1;
        }
    }
    return 0;
}

s32 func_80049438(void)
{
    if (D_800C7190.f4 == 1 && D_800C7190.f6 >= 0) {
        if (func_8005650C() != 0 || (func_8006CB30() & 0x7000)) {
            D_800C7190.f6 = -1;
        }
    }
    if (D_800C7190.f4 == 2) {
        if (func_8005650C() != 0) {
            func_8002DDA8(D_800C7190.f8);
            func_8004197C(0);
            D_800C7190.f4 = 1;
            D_800C7190.f6 = -1;
            D_800C7190.f8 = 0xFF;
        } else if (func_8002DD7C(D_800C7190.f8) == 0 || D_800C7190.f8 == 0xFF) {
            func_8004197C(1);
            D_800C7190.f4 = 1;
            D_800C7190.f6 = -1;
            D_800C7190.f8 = 0xFF;
        }
    }
    if (D_800C7190.f6 == 0 && (D_800BCE54->f4 & 4) && D_800C7190.f4 == 1) {
        D_800C7190.f8 = func_8002DB4C(D_800C7190.f9);
        func_80041920(D_800B17E8[D_800C7190.fA], 0x10C, 0x1E);
        D_800C7190.f4 = 2;
        D_800C7190.f6 = -1;
    }
    if (D_800C7190.f6 == 0xC) {
        if (D_800C7190.f4 == 1 && func_8005650C() == 0) {
            func_8002DB4C(0x35);
        }
    }
    if (D_800C7190.f6 >= 0) {
        D_800C7190.f6--;
    }
}

void func_8004960C(s32 arg0)
{
    SVECTOR sp10;

    D_800C6FD0[arg0] |= 0x20;
    func_80044188(arg0, &D_800BCEC0[arg0].f8C, D_800BCEC0[arg0].f9C, &sp10);
}

/* The caller ignores v0. Some paths leave it unspecified. */
s32 func_8004966C(s32 i)
{
    Unk800BCE4C *obj = D_800BCE5C[i];
    Unk800BCEC0 *p;
    VECTOR target;
    VECTOR local;
    SVECTOR rot;
    s32 d;
    s32 limit;

    D_800C6FD0[i] |= 0x20;
    p = &D_800BCEC0[i];
    switch (p->f64) {
    case 0:
        target.vx = p->f68.f0.vx >> 12;
        target.vz = p->f68.f0.vz >> 12;
        d = obj->f8.vy - func_80030D54(target.vx, target.vz);
        if (d < 0)
            d = -d;
        if (d > 0x400)
            p->f64 = 1;
        else
            p->f64 = 2;
        break;
    case 1:
        target.vx = p->f68.f0.vx;
        target.vy = obj->f8.vy;
        target.vz = p->f68.f0.vz;
        func_80044F94(&obj->f8, &target, &local);
        d = func_80045090(&local.vx);
        func_80044188(i, &local, d, &rot);
        d = rot.vx;
        if (d < 0)
            d = -d;
        if (d < 16) {
            d = rot.vy;
            if (d < 0)
                d = -d;
            if (d < 16)
                p->f64 = 2;
        }
        break;
    case 2:
        if (func_80044034(i) == 0)
            p->f64 = 3;
        break;
    case 3:
        func_80044360(i, &p->f68.f0);
        limit = 0x7FFFF;
        d = obj->f8.vy - p->f68.f0.vy;
        if (abs(d) <= limit)
            p->f64 = 4;
        break;
    case 4:
        p->f63 = 0xFF;
        break;
    default:
        p->f64 = 0;
        break;
    }
}

void func_8004986C(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    Unk800BCE4C *e = D_800BCE5C[arg0];
    Unk800BCE4C *t = D_800BCE5C[p->f3F];
    s32 d;

    D_800C6FD0[arg0] |= 0x20;
    switch (p->f64) {
    case 0:
        p->f64 = 1;
        break;
    case 1:
        d = (t->f18.vx - e->f18.vx) & 0x3FFF;
        if (d > 0x2000) {
            d -= 0x4000;
        }
        e->f18.vx += d / 4;
        d = (t->f18.vz - e->f18.vz) & 0x3FFF;
        if (d > 0x2000) {
            d -= 0x4000;
        }
        e->f18.vz += d / 4;
        d = (t->f18.vy - e->f18.vy) & 0x3FFF;
        if (d > 0x2000) {
            d -= 0x4000;
        }
        e->f18.vy += d / 4;
        e->f8.vx += (p->f68.f0.vx - e->f8.vx) >> 8;
        e->f8.vy += (p->f68.f0.vy - e->f8.vy) >> 8;
        e->f8.vz += (p->f68.f0.vz - e->f8.vz) >> 8;
        break;
    case 2:
        p->f63 = 0xFF;
        break;
    default:
        p->f64 = 0;
        break;
    }
}

s32 func_80049A1C(s32 arg0)
{
    Unk800BCEC0 *p;
    SVECTOR sp10;

    D_800C6FD0[arg0] |= 0x20;
    p = &D_800BCEC0[arg0];
    switch (p->f64) {
    case 0:
        p->f64 = 1;
        break;
    case 1:
        func_80044188(arg0, &p->f8C, p->f9C, &sp10);
        break;
    case 2:
        if (func_80044034(arg0) == 0) {
            p->f64 = 3;
        }
        break;
    case 3:
        p->f63 = 0xFF;
        break;
    default:
        p->f64 = 0;
        break;
    }
}

/* The caller ignores v0. Some paths leave it unspecified. */
s32 func_80049AF8(s32 i)
{
    Unk800BCE4C *obj = D_800BCE5C[i];
    Unk800BCEC0 *p;
    s32 d;
    s32 limit;

    D_800C6FD0[i] |= 0x20;
    p = &D_800BCEC0[i];
    switch (p->f64) {
    case 0:
        if (func_80044034(i) == 0)
            p->f64 = 1;
        break;
    case 1:
        if (func_80044474(i, &p->f68.f0) == 0)
            p->f64 = 2;
        break;
    case 2:
        if (func_80044034(i) == 0)
            p->f64 = 3;
        break;
    case 3:
        func_80044360(i, &p->f68.f0);
        limit = 0x3FFFF;
        d = obj->f8.vy - p->f68.f0.vy;
        if (abs(d) <= limit)
            p->f64 = 0;
        break;
    case 4:
        if (func_80044034(i) == 0)
            p->f63 = 0xFF;
        break;
    default:
        p->f64 = 0;
        break;
    }
}

void func_80049C4C(s32 arg0)
{
    Unk800BCE4C *e = D_800BCE5C[arg0];
    Unk800BCF24 *q = D_800BCEF8[arg0].f14;
    Unk800BCEC0 *p;
    s32 dy;
    s16 d;

    D_800C6FD0[arg0] |= 0x20;
    p = &D_800BCEC0[arg0];
    switch (p->f64) {
    case 0:
        e->f30.vz = 0;
        e->f30.vy = 0;
        e->f30.vx = 0;
        p->f80.vz = 0;
        p->f80.vy = 0;
        p->f80.vx = 0;
        p->f64 = 1;
        break;
    case 1:
        d = (func_80030D54((p->f68.f0.vx - e->f8.vx) >> 12, (p->f68.f0.vz - e->f8.vz) >> 12) - e->f18.vy) & 0x3FFF;
        if (d >= 0x2000) {
            d |= 0xC000;
        }
        if (abs(d) < q->f1E) {
            e->f18.vy += d;
        } else if (d > 0) {
            e->f18.vy += q->f1E;
        } else if (d < 0) {
            e->f18.vy -= q->f1E;
        }
        dy = p->f68.f0.vy - e->f8.vy;
        if (dy > 0x5000) {
            e->f8.vy += 0x5000;
        } else if (dy < -0x5000) {
            e->f8.vy -= 0x5000;
        } else {
            e->f8.vy += dy;
        }
        break;
    case 2:
        if (func_80044034(arg0) == 0) {
            p->f64 = 0;
        }
        break;
    case 3:
        if (func_80044034(arg0) == 0) {
            p->f63 = 0xFF;
        }
        p->f64 = 0;
        break;
    default:
        p->f64 = 0;
        break;
    }
}

s32 func_80049E28(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];

    switch (p->f64) {
    case 0:
        if (func_80044034(arg0) == 0) {
            p->f64 = 1;
        }
        break;
    case 1:
        break;
    case 2:
        p->f63 = 0xFF;
        break;
    default:
        p->f64 = 0;
        break;
    }
}

s32 func_80049EC4(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];

    switch (p->f64) {
    case 0:
        p->f64 = 1;
        break;
    case 1:
        break;
    case 2:
        p->f63 = 0xFF;
        break;
    default:
        p->f64 = 0;
        break;
    }
}

s32 func_80049F38(s32 arg0)
{
    Unk800BCEC0 *p;
    SVECTOR sp10;

    D_800C6FD0[arg0] |= 0x20;
    p = &D_800BCEC0[arg0];
    p->f61 = 1;
    switch (p->f64) {
    case 0:
        p->f64 = 1;
        break;
    case 1:
        func_80044188(arg0, &p->f8C, p->f9C, &sp10);
        break;
    case 2:
        if (func_80044034(arg0) == 0) {
            p->f64 = 3;
        }
        break;
    case 3:
        p->f63 = 0xFF;
        break;
    default:
        p->f64 = 0;
        break;
    }
}

s32 func_8004A018(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    Unk800BCE4C *e = D_800BCE5C[arg0];

    switch (p->f64) {
    case 0:
        p->f64 = 1;
        ((VECTOR *)e->f38)->vx = 0;
        ((VECTOR *)e->f38)->vy = 0;
        ((VECTOR *)e->f38)->vz = 0;
        e->f20.vx = 0;
        e->f20.vy = 0;
        e->f20.vz = 0;
        p->f80.vx = 0;
        p->f80.vy = 0;
        p->f80.vz = 0;
        break;
    case 1:
        break;
    case 2:
        p->f63 = 0xFF;
        break;
    default:
        p->f64 = 0;
        break;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004A0C0);

s32 func_8004A2D8(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];

    switch (p->f64) {
    case 0:
        if (func_80044034(arg0) == 0) {
            p->f64 = 1;
            p->f80.vx = 0x4000;
        }
        break;
    case 1:
        if (p->f80.vx == 0) {
            p->f64 = 2;
        }
        break;
    case 2:
        p->f63 = 0xFF;
        break;
    default:
        p->f64 = 0;
        break;
    }
}

s32 func_8004A394(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];

    switch (p->f64) {
    case 0:
        if (func_80044034(arg0) == 0) {
            p->f64 = 1;
            p->f80.vx = 0x2000;
        }
        break;
    case 1:
        if (p->f80.vx == 0) {
            p->f64 = 2;
        }
        break;
    case 2:
        if (func_80044034(arg0) == 0) {
            p->f64 = 3;
        }
        break;
    case 3:
        p->f63 = 0xFF;
        break;
    default:
        p->f64 = 0;
        break;
    }
}

s32 func_8004A474(s32 arg0)
{
    Unk800BCE4C *e = D_800BCE5C[arg0];
    Unk800BCEC0 *p = &D_800BCEC0[arg0];

    switch (p->f64) {
    case 0:
        if (e->f8.vz > 0) {
            p->f80.vz = -0x4000 - e->f18.vz;
        } else if (e->f8.vz < 0) {
            p->f80.vz = 0x4000 - e->f18.vz;
        } else if (e->f8.vz == 0) {
            if (e->f8.vx & 1) {
                p->f80.vz = -0x4000;
            } else {
                p->f80.vz = 0x4000;
            }
        }
        p->f64 = 1;
    case 1:
        if (p->f80.vz == 0) {
            p->f64 = 2;
        }
        break;
    case 2:
        p->f63 = 0xFF;
        break;
    default:
        p->f64 = 0;
        break;
    }
}

s32 func_8004A56C(s32 arg0)
{
    Unk800BCE4C *e = D_800BCE5C[arg0];
    Unk800BCEC0 *p = &D_800BCEC0[arg0];

    switch (p->f64) {
    case 0:
        if (e->f8.vz > 0) {
            p->f80.vz = -0x4000 - e->f18.vz;
        } else if (e->f8.vz < 0) {
            p->f80.vz = 0x4000 - e->f18.vz;
        } else if (e->f8.vx & 1) {
            p->f80.vz = -0x4000;
        } else {
            p->f80.vz = 0x4000;
        }
        p->f64 = 1;
    case 1:
        e->f20.vy = -0x15000;
        e->f54 |= 0x200000;
        if (p->f80.vz == 0) {
            e->f20.vy = 0;
            p->f64 = 2;
        }
        break;
    case 2:
        p->f63 = 0xFF;
        break;
    default:
        p->f64 = 0;
        break;
    }
}

s32 func_8004A678(s32 arg0)
{
    Unk800BCEC0 *p = &D_800BCEC0[arg0];

    if (D_800BCEF8[arg0].f18->f0 < 2 || D_800BCE60->f38C == 0x20 || D_800BCE60->f38C == 0x2F || D_800BCE60->f38C == 0x35) {
        switch (p->f64) {
        case 0:
            p->f80.vz = p->f68.f10.vz;
            p->f80.vy = 0;
            p->f80.vx = 0;
            p->f64 = 2;
        case 2:
            if (p->f80.vz == 0) {
                p->f64 = 3;
                p->f80.vx = p->f68.f10.vx;
            }
            break;
        case 3:
            if (p->f80.vx == 0) {
                p->f64 = 4;
            }
            break;
        case 4:
            p->f63 = 0xFF;
            break;
        default:
            p->f64 = 0;
            break;
        }
    } else {
        switch (p->f64) {
        case 0:
            p->f80 = p->f68.f10;
            p->f64 = 1;
        case 1:
            if (p->f80.vx == 0 && p->f80.vz == 0) {
                p->f64 = 4;
            }
            break;
        case 4:
            p->f63 = 0xFF;
            break;
        default:
            p->f64 = 0;
            break;
        }
    }
}

/* The caller ignores v0. Some paths leave it unspecified. */
s32 func_8004A7E8(s32 a)
{
    Unk800BCE4C *obj = D_800BCE5C[a];
    Unk800BCEC0 *p = &D_800BCEC0[a];
    Unk800BCF24 *q = D_800BCEF8[a].f14;
    s32 t;
    s32 v;
    s32 c;

    switch (p->f64) {
    case 0:
        p->f61 = 0;
        if (func_80044034(a) == 0) {
            p->f61 = 9;
            obj->f20.vz = 0;
            obj->f20.vy = 0;
            obj->f20.vx = 0;
            p->f80.vz = p->f68.f10.vz;
            p->f64 = 1;
        }
        break;
    case 1:
        if (p->f80.vz == 0)
            p->f64 = 2;
        break;
    case 2:
        v = ((VECTOR *)obj->f38)->vx;
        if (abs(v) > 0xA000)
            ((VECTOR *)obj->f38)->vx = v >> 1;
        v = ((VECTOR *)obj->f38)->vz;
        if (abs(v) > 0xA000)
            ((VECTOR *)obj->f38)->vz = v >> 1;
        c = (s16)q->f1A * 2;
        t = p->f68.f10.vx;
        if (t < c)
            c = t;
        obj->f18.vx += c;
        p->f68.f10.vx -= c;
        if (p->f68.f10.vx == 0)
            p->f64 = 3;
        break;
    case 3:
        p->f61 = 10;
        if (obj->f18.vx > 0 && abs(obj->f18.vz) < 0x1000) {
            if (obj->f18.vx > (s16)q->f1A)
                obj->f18.vx -= q->f1A;
        } else if (obj->f18.vx > -0x1000) {
            obj->f18.vx -= q->f1A;
        }
        if (obj->f20.vz >= q->fC) {
            if (p->f68.f10.vy == 0) {
                if (func_80044034(a) != 0)
                    break;
            }
            p->f64 = 4;
        }
        break;
    case 4:
        p->f63 = 0xFF;
        break;
    default:
        p->f64 = 0;
        break;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004AA3C);

s32 func_8004AC90(s32 arg0)
{
    Unk800BCE4C *e = D_800BCE5C[arg0];
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    Unk800BCF24 *q = D_800BCEF8[arg0].f14;

    p->f61 = 9;
    switch (p->f64) {
    case 0:
        ((VECTOR *)e->f38)->vx = 0;
        ((VECTOR *)e->f38)->vy = 0;
        ((VECTOR *)e->f38)->vz = 0;
        e->f20.vx = 0;
        e->f20.vy = 0;
        e->f20.vz = 0;
        p->f64 = 1;
        break;
    case 1:
        if (-q->f4 < ((VECTOR *)e->f38)->vy) {
            ((VECTOR *)e->f38)->vy -= q->f10;
        }
        if (e->f8.vy < (s32)0xE7000000) {
            p->f64 = 2;
        }
        break;
    case 2:
        ((VECTOR *)e->f38)->vy = 0;
        break;
    case 3:
        p->f63 = 0xFF;
        break;
    default:
        p->f64 = 0;
        break;
    }
}

void func_8004AD98(s32 arg0)
{
    Unk800BCE4C *e = D_800BCE5C[arg0];
    Unk800BCE4C *lead = D_800BCE5C[0];
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    Unk80071770 *h;
    u8 *fl;
    s32 i;
    Unk80071770 *tbl; /* FAKE(var): the table's address is formed before the index */

    p->f61 = 9;
    switch (p->f64) {
    case 0:
        for (i = 0; i < 0x40; i++) {
            D_800C71A0[i].f0.vx = lead->f8.vx - ((VECTOR *)lead->f38)->vx * (0x40 - i);
            D_800C71A0[i].f0.vy = lead->f8.vy - ((VECTOR *)lead->f38)->vy * (0x40 - i);
            D_800C71A0[i].f0.vz = lead->f8.vz - ((VECTOR *)lead->f38)->vz * (0x40 - i);
            D_800C71A0[i].f10 = lead->f18;
            D_800C77A0[i] = 1;
        }
        p->f64 = 1;
        break;
    case 1:
        tbl = D_800C71A0;
        i = D_800BCE60->f24 & 0x3F;
        h = &tbl[i];
        fl = &D_800C77A0[i];
        *(Unk80071770 *)&e->f8 = *h;
        if (*fl == 0) {
            e->f4E = 0;
        }
        *h = *(Unk80071770 *)&lead->f8;
        if (lead->f4E > 0) {
            *fl = 1;
        } else {
            *fl = 0;
        }
        *(VECTOR *)e->f38 = *(VECTOR *)lead->f38;
        break;
    case 2:
        p->f63 = 0xFF;
        break;
    default:
        p->f64 = 0;
        break;
    }
}

void func_8004AFAC(s32 arg0)
{
    Unk800BCE4C *e = D_800BCE5C[arg0];
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    Unk800BCF44 *h = D_800BCEF8[arg0].f18;
    s32 hi = h->f8;
    s32 lo = h->f4;
    VECTOR v;

    switch (p->f64) {
    case 0:
        if (func_8004409C(arg0) == 0) {
            if (e->f8.vy > hi) {
                p->f64 = 1;
            } else if (e->f8.vy < lo) {
                p->f64 = 1;
            } else {
                p->f64 = 2;
            }
        }
        break;
    case 1:
        if (e->f8.vy > hi) {
            v.vz = 0;
            v.vx = 0;
            v.vy = lo;
            func_80044360(arg0, &v);
        } else if (e->f8.vy < lo) {
            v.vz = 0;
            v.vx = 0;
            v.vy = hi;
            func_80044360(arg0, &v);
        } else {
            p->f64 = 2;
        }
        break;
    case 2:
        p->f63 = 0xFF;
        break;
    default:
        p->f64 = 0;
        break;
    }
}

void func_8004B108(s32 arg0)
{
    Unk800BCE4C *e = D_800BCE5C[arg0];
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    VECTOR v;
    s16 d;

    switch (p->f64) {
    case 0:
        if (D_800BCE60->f38C == 0x20 || D_800BCE60->f38C == 0x2F || D_800BCE60->f38C == 0x35) {
            v.vx = (e->f8.vx >> 12) + 0xE000;
            v.vz = (e->f8.vz >> 12) + 0x2000;
        } else {
            v.vx = e->f8.vx >> 12;
            v.vz = e->f8.vz >> 12;
        }
        d = (func_80030D54(v.vx, v.vz) - e->f18.vy - 0x2000) & 0x3FFF;
        if (d >= 0x2000) {
            d |= 0xC000;
        }
        p->f68.f10.vx = d;
        p->f80.vy = 0;
        p->f80.vx = 0;
        if (d > 0) {
            p->f80.vz = 0x1000 - e->f18.vz;
        } else if (d < 0) {
            p->f80.vz = -0x1000 - e->f18.vz;
        } else {
            p->f80.vz = 0;
        }
        p->f80.vz &= 0x3FFF;
        if (p->f80.vz >= 0x2000) {
            p->f80.vz -= 0x4000;
        }
        p->f64 = 1;
        p->f61 = 2;
        break;
    case 1:
        if (p->f80.vz == 0) {
            p->f64 = 2;
            p->f80.vx = p->f68.f10.vx;
        }
        p->f61 = 2;
        break;
    case 2:
        p->f61 = 2;
        if (p->f80.vx == 0) {
            p->f64 = 3;
            p->f61 = 0;
        }
        break;
    case 3:
        p->f61 = 0;
        p->f63 = 0xFF;
        break;
    default:
        p->f64 = 0;
        break;
    }
}

void func_8004B308(s32 arg0)
{
    Unk800BCE4C *e = D_800BCE5C[arg0];
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    s32 flag = 0;

    switch (p->f64) {
    case 0:
        p->f64 = 1;
        if (e->f48 == 0x2C) {
            flag = 1;
        }
        func_80081298(&e->f8, e->f38, flag);
        break;
    case 1:
        p->f64 = 2;
        break;
    case 2:
        func_80038320(arg0);
        break;
    default:
        p->f64 = 0;
        break;
    }
}

void func_8004B3C8(s32 arg0)
{
    Unk800BCE4C *e = D_800BCE5C[arg0];
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    VECTOR *pos;
    void *vel;

    switch (p->f64) {
    case 0:
        p->f64 = 1;
        break;
    case 1:
        pos = &e->f8;
        vel = e->f38;
        func_80081C30(pos, vel, p->f66, 1);
        if (p->f66 >= (e->f8.vx & 0x1F) + 0x10) {
            func_80081298(pos, vel, 0);
            func_8002F3C0(0x1B, pos, 0);
            p->f64 = 2;
        }
        break;
    case 2:
        func_80038320(arg0);
        break;
    default:
        p->f64 = 0;
        break;
    }
}

void func_8004B4D8(s32 arg0)
{
    Unk800BCE4C *e = D_800BCE5C[arg0];
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    s32 lim;
    s32 r;

    switch (p->f64) {
    case 0:
        p->f80.vz = 0;
        p->f80.vy = 0;
        p->f80.vx = 0;
        p->f8 = 0;
        p->f6 = 0;
        p->f4 = 0;
        e->f20.vz = 0;
        e->f20.vy = 0;
        e->f20.vx = 0;
        e->f30.vx = 0;
        e->f30.vy = 0;
        e->f30.vz = 0;
        e->f54 |= 0x800000;
        r = rand();
        switch (*(s32 *)&D_800BCE54->fC & 3) {
        case 0:
            e->f30.vz = (r & 0x3FF) - 0x200;
            break;
        case 1:
            e->f30.vy = (r & 0xFF) - 0x80;
            break;
        case 2:
            e->f30.vx = (r & 0xFF) - 0x80;
            break;
        case 3:
            e->f30.vx = -0x10;
            break;
        }
        p->f64 = 1;
        break;
    case 1:
        e->f54 |= 0x800000;
        ((VECTOR *)e->f38)->vy += 0x400;
        func_80081C30(&e->f8, e->f38, p->f66, 0);
        if (D_800BCE60->f38C == 0x20 || D_800BCE60->f38C == 0x2F || D_800BCE60->f38C == 0x35) {
            lim = 0;
        } else {
            lim = 0xFF800000;
        }
        if (e->f8.vy > lim) {
            func_80081298(&e->f8, e->f38, 0);
            func_8002F3C0(0x1B, &e->f8, 0);
            p->f64 = 2;
        }
        break;
    case 2:
        func_80038320(arg0);
        break;
    default:
        p->f64 = 0;
        break;
    }
}

void func_8004B6E4(s32 arg0)
{
    Unk800BCE4C *e = D_800BCE5C[arg0];
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    VECTOR *pos;
    void *vel;

    switch (p->f64) {
    case 0:
        p->f80.vz = 0;
        p->f80.vy = 0;
        p->f80.vx = 0;
        p->f8 = 0;
        p->f6 = 0;
        p->f4 = 0;
        e->f20.vz = 0;
        e->f20.vy = 0;
        e->f20.vx = 0;
        p->f64 = 1;
        break;
    case 1:
        if (e->f18.vz < 0 && e->f18.vz > -0x400) {
            e->f18.vz -= 4;
        } else if (e->f18.vz >= 0 && e->f18.vz < 0x400) {
            e->f18.vz += 4;
        } else if (e->f18.vx < 0 && e->f18.vx > -0x800) {
            e->f18.vx -= 4;
        } else if (e->f18.vx >= 0 && e->f18.vx < 0x800) {
            e->f18.vx -= 4;
        }
        pos = &e->f8;
        vel = e->f38;
        e->f54 |= 0x800000;
        ((VECTOR *)e->f38)->vy += 0x29D;
        func_80081C30(pos, vel, p->f66, 0);
        if (e->f8.vy > (s32)0xFF800000) {
            func_80081298(pos, vel, 0);
            func_8002F3C0(0x1B, pos, 0);
            p->f64 = 2;
        }
        break;
    case 2:
        func_80038320(arg0);
        break;
    default:
        p->f64 = 0;
        break;
    }
}

void func_8004B88C(s32 arg0)
{
    Unk800BCE4C *e = D_800BCE5C[arg0];
    Unk800BCEC0 *p = &D_800BCEC0[arg0];
    Unk800BCF24 *q = D_800BCEF8[arg0].f14;

    switch (p->f64) {
    case 0:
        ((VECTOR *)e->f38)->vz = 0;
        ((VECTOR *)e->f38)->vy = 0;
        ((VECTOR *)e->f38)->vx = 0;
        e->f20.vz = 0;
        e->f20.vy = 0;
        e->f20.vx = 0;
        p->f14 = q->fC / ((p->f68.f0.vz * 2) / q->fC);
        p->f64 = 1;
        break;
    case 1:
        e->f20.vz += p->f14;
        if (e->f20.vz >= q->fC) {
            p->f64 = 2;
            p->f80.vx = 0x400;
        }
        break;
    case 2:
        if (e->f8.vy < D_800BCEF8[arg0].f18->f8) {
            p->f64 = 3;
        }
        break;
    case 3:
        p->f63 = 0xFF;
        break;
    default:
        p->f64 = 0;
        break;
    }
    e->f54 |= 0x200000;
}

void func_8004BA0C(void)
{
    s32 i;

    for (i = 0; i < D_800BCEDE; i++) {
        if (D_800BCEF4[i].f0 & 1) {
            func_8004BA7C(i);
        }
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004BA7C);

void func_8004BD18(s32 arg0, s32 arg1, VECTOR *arg2)
{
    *arg2 = D_800B17F0[D_800B1880[arg0 - 2][arg1]];
}

void func_8004BD68(s32 arg0, s32 arg1, SVECTOR *arg2)
{
    arg2->vx = 0;
    arg2->vy = 0;
    arg2->vz = D_800B18C0[D_800B18D4[arg0 - 2][arg1]];
}

void func_8004BDA8(s32 arg0)
{
    Unk800BCEF4 *q = &D_800BCEF4[arg0];
    Unk800BCEEC *p;
    s32 i;

    q->f0 &= ~1;
    p = &D_800BCEEC[arg0];
    for (i = 0; i < p->f2; i++) {
        D_800C6FD0[p->f4[i]] &= ~0x100000;
    }
}

void func_8004BE34(void)
{
    Unk800BCF0C *p;
    s32 i;

    for (i = 0; i < D_800BCEF1; i++) {
        if (D_800BCF18[i] & 1) {
            p = &D_800BCF0C[i];
            D_800C6FD0[p->f2] |= 0x200000;
            D_800C6FD0[p->f3] |= 0x400000;
        }
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004BED4);

void func_8004C2C8(s32 arg0)
{
    Unk800BCF0C *p;
    s32 *t = D_800C6FD0;
    /* FAKE(expr): both addresses are summed as integers, index first; as
       pointer arithmetic the sums come out base first. */
    s32 *q = (s32 *)(arg0 * 4 + (s32)D_800BCF18);

    *q |= 1;
    p = (Unk800BCF0C *)(arg0 * 0x14 + (s32)D_800BCF0C);
    t[p->f2] |= 0x200000;
    t[p->f3] |= 0x400000;
}

void func_8004C338(s32 arg0)
{
    /* FAKE(expr): both addresses are summed as integers, index first, as
       in func_8004C2C8. */
    s32 *q = (s32 *)(arg0 * 4 + (s32)D_800BCF18);

    if (*q & 1) {
        Unk800BCF0C *p;
        s32 *t = D_800C6FD0;

        *q &= ~1;
        p = (Unk800BCF0C *)(arg0 * 0x14 + (s32)D_800BCF0C);
        t[p->f2] &= ~0x200000;
        t[p->f3] &= ~0x400000;
    }
}

void func_8004C3C4(void)
{
    Unk800BCE4C *ea;
    Unk800BCE4C *eb;
    s32 i;
    s32 a;
    s32 b;

    for (i = 0; i < D_800BCEF1; i++) {
        if (D_800BCF18[i] & 1) {
            a = D_800BCF0C[i].f2;
            b = D_800BCF0C[i].f3;
            ea = D_800BCE5C[a];
            eb = D_800BCE5C[b];
            if (ea->f4E <= 0 && eb->f4E > 0) {
                if ((~D_800C6FD0[b] & 1) && (eb->f0 & 0x10000)) {
                    if (b < 0x20) {
                        func_80038320(b);
                    } else {
                        func_8004E94C(b - 0x20);
                    }
                }
                eb->f4E = 0;
                if (D_800BCF0C[i].f0 == 5) {
                    func_8004C338(i);
                }
            }
            if ((D_800BCE54->f4 & 0xE) && b < 0x20) {
                if ((D_800C6FD0[a] & 4) && (~D_800C6FD0[b] & 4)) {
                    func_80038320(b);
                }
                if ((~ea->f0 & 0x4000) && (eb->f0 & 0x4000)) {
                    eb->f0 &= ~0x4000;
                }
            }
        }
    }
}

void func_8004C5B8(void)
{
    Unk800BCE4C *ea;
    Unk800BCE4C *eb;
    Unk800C6ED0 *dst;
    s32 i;
    s32 a;
    s32 b;

    for (i = 0; i < D_800BCEF1; i++) {
        if (D_800BCF18[i] & 1) {
            b = D_800BCF0C[i].f3;
            a = D_800BCF0C[i].f2;
            dst = D_800C6ED0[b];
            if (a == 0) {
                dst->f4 = 1;
            } else {
                *dst = *D_800C6ED0[a];
            }
            ea = D_800BCE5C[a];
            if (!(~ea->f0 & 0x4000)) {
                eb = D_800BCE5C[b];
                if (!(~eb->f0 & 0x4000) && (ea->f0 & 0x2000)) {
                    eb->f0 |= 0x2000;
                }
            }
        }
    }
}

void func_8004C6EC(void)
{
    s32 i;
    s32 j;

    D_800BCFEC = (Unk800BCFEC *)func_80027410(sizeof(Unk800BCFEC));
    for (i = 0; i < 2; i++) {
        D_800BCFE8 = (Unk800BCFE8 *)func_80027410(sizeof(Unk800BCFE8));
        D_800BCFEC->f0[i] = D_800BCFE8;
        for (j = 0; j < 0x20; j++) {
            setPolyFT4(&D_800BCFE8->f280[j]);
        }
        for (j = 0; j < 0x20; j++) {
            setSprt(&D_800BCFE8->f0[j]);
        }
        setlen(&D_800BCFE8->f780, 1);
        D_800BCFE8->f780.code[0] = 0xE1000656;
    }
    for (j = 0; j < 0x20; j++) {
        D_800BCFEC->f8[j].f0 = 0;
    }
    D_800BCFEC->f10C = 0;
    D_800BCFEC->f108 = 0;
    D_800BCFEC->f110 = 0;
    D_800BCFEC->f114 = 0;
    D_800BCFEC->f118 = 0;
    D_800BCFEC->f11C = 0xFF;
}

void func_8004C824(void)
{
    D_800BCFEC->f10C = 0;
    D_800BCFEC->f108 = 0;
    D_800BCFE8 = D_800BCFEC->f0[D_800BCE60->f4];
}

s32 func_8004C858(void)
{
    return D_800BCFEC->f11C;
}

void func_8004C86C(void)
{
    u_long *ot = D_800BCE54->f10;
    s32 i;

    for (i = 0; i < D_800BCFEC->f108; i++) {
        addPrim(ot, &D_800BCFE8->f280[i]);
    }
    for (i = 0; i < D_800BCFEC->f10C; i++) {
        addPrim(ot, &D_800BCFE8->f0[i]);
    }
    addPrim(ot, &D_800BCFE8->f780);
}

void func_8004C998(void)
{
    if (!(D_800BCE54->f4 & 0x2C0E)) {
        if (D_800BCFEC->f11C != 0xFF) {
            func_8004CE9C();
        }
    } else {
        func_8004C824();
        func_8004CA28();
        if (~D_800BCE60->f0 & 0x20000000) {
            func_8004C86C();
        }
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004CA28);

void func_8004CE9C(void)
{
    D_800BCFEC->f110 = 0;
    D_800BCFEC->f11C = 0xFF;
}

void func_8004CEB0(s32 arg0)
{
    Unk800B1A10 *r;
    s32 i;

    if (arg0 == 0xFF) {
        return;
    }
    if (D_800BCFEC->f11C == arg0) {
        return;
    }
    r = &D_800B1A10[arg0];
    D_800BCFEC->f11C = arg0;
    D_800BCFEC->f114 = r->f1;
    D_800BCFEC->f118 = r->f2;
    D_800BCFEC->f110 = 0;
    if (r->f0 & 1) {
        func_8002F19C((u8)r->f18, 0x1E);
    } else if (r->f0 & 2) {
        func_8002C71C(0);
        func_8002C8D8(&D_800B19B0[r->f18], 0, 0);
    }
    for (i = 0; i < r->f4; i++) {
        func_8004D038(&r->f8[i]);
    }
    for (i = D_800BCFEC->f110; i < 0x20; i++) {
        D_800BCFEC->f8[i].f0 = 0;
    }
    for (i = 0; i < D_800BCFEC->f110; i++) {
        D_800BCFEC->f8[i].f0 = 2;
    }
}

void func_8004D038(Unk8004D038 *arg0)
{
    Unk800BCFEC_8 *q;
    s32 x = arg0->f0;
    s32 y = arg0->f2;
    s32 i = 0;
    s32 g;
    s32 n;

    while (1) {
        if (arg0->f4[i] == 0) {
            break;
        }
        g = func_8004D124(arg0->f4[i++]);
        if (g == 0x50) {
            x += 10;
            continue;
        }
        if (g == -1) {
            break;
        }
        n = D_800BCFEC->f110;
        D_800BCFEC->f110 = n + 1;
        q = &D_800BCFEC->f8[n];
        q->f0 = 0;
        q->f1 = g;
        q->f2 = 0;
        q->f4 = x;
        q->f6 = y;
        x = D_800B1914[g].f2 + x - 1;
    }
}

s32 func_8004D124(u8 c)
{
    if ((u8)(c - 'A') < 26) {
        return c - 'A';
    }
    if ((u8)(c - '0') < 10) {
        return c - 0x13;
    }
    if (c == '.') {
        return 0x1A;
    }
    if (c == '!') {
        return 0x1B;
    }
    if (c == '?') {
        return 0x1C;
    }
    if (c == ' ') {
        return 0x50;
    }
    return -1;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004D1AC);

void func_8004D4D0(void)
{
    s32 i;

    D_800BCEF8 = (Unk800BCEF8 *)func_80027410(D_800BCEE8 * sizeof(Unk800BCEF8));
    D_800BCEC0 = (Unk800BCEC0 *)func_80027410(0x20 * sizeof(Unk800BCEC0));
    for (i = 0; i < D_800BCEE8; i++) {
        D_800BCEF8[i].f4 = D_800BCE5C[i];
        D_800BCEF8[i].f8 = &D_800BCEC0[i];
        D_800BCEF8[i].fC = &D_800BCF00[i];
        D_800BCEF8[i].f10 = &D_800BCF2C[D_800BCF00[i].f20];
        D_800BCEF8[i].f14 = &D_800BCF24[D_800BCF00[i].f3];
        D_800BCEF8[i].f18 = &D_800BCF44[D_800BCF00[i].f21];
        if (D_800BCF00[i].f22 == 0xFF) {
            D_800BCEF8[i].f1C = 0;
        } else {
            D_800BCEF8[i].f1C = &D_800BCF38[D_800BCF00[i].f22];
        }
        if (D_800BCF00[i].f23 == 0xFF) {
            D_800BCEF8[i].f20 = 0;
        } else {
            D_800BCEF8[i].f20 = &D_800BCF40[D_800BCF00[i].f23];
        }
        D_800BCEF8[i].f24 = 0;
        /* Two words copied into bytes: the stores are through a cast, which
           is why every global is loaded again after them. */
        *(s32 *)D_800BCEF8[i].f28 = D_800BCF00[i].f24;
        *(s32 *)D_800BCEF8[i].f2C = D_800BCF00[i].f28;
        D_800BCEF8[i].f3C = 0;
        D_800BCEF8[i].f38 = 0;
        D_800BCEF8[i].f34 = 0;
        D_800BCEF8[i].f30 = &D_800BCF48[D_800BCEF8[i].f28[0]];
    }
}

void func_8004D680(void)
{
    s32 i;

    D_800BCEFC = (Unk800BCEFC *)func_80027410(D_800BCEF0 * sizeof(Unk800BCEFC));
    for (i = 0; i < D_800BCEF0; i++) {
        D_800BCEFC[i].f4 = D_800BCE4C[i];
        D_800BCEFC[i].f8 = &D_800BCF04[i];
        D_800BCEFC[i].fC = &D_800BCF2C[D_800BCF04[i].f20];
        if (D_800BCF04[i].f21 == 0xFF) {
            D_800BCEFC[i].f10 = 0;
        } else {
            D_800BCEFC[i].f10 = &D_800BCF28[D_800BCF04[i].f21];
        }
        D_800BCEFC[i].f14 = &D_800BCF30[D_800BCF04[i].f22];
        if (D_800BCF04[i].f23 == 0xFF) {
            D_800BCEFC[i].f18 = 0;
        } else {
            D_800BCEFC[i].f18 = &D_800BCF20[D_800BCF04[i].f23];
        }
        D_800BCEFC[i].f24 = 0;
        D_800BCEFC[i].f20 = 0;
        D_800BCEFC[i].f1C = 0;
    }
}

void func_8004D794(void)
{
    Unk800BCF00 *p = D_800BCEF8->fC;
    Unk80071770 v;

    v.f0 = p->f4;
    v.f10 = p->f14;
    func_80072780(&v);
}

s32 func_8004D800(s32 arg0)
{
    Unk800C6ED0 *p = D_800C6ED0[arg0];

    p->f0 = 0;
    p->f4 = 0x100000;
    p->f10 = 0;
    p->fC = 0;
    p->f8 = 0;
    p->f18 = 0;
    p->f1A = 0;
    p->f1C = 0;
    p->f1E = 0;
    p->f20 = 0;
    p->f24 = 0;
    return 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800469EC", func_8004D84C);

void func_8004DB40(void)
{
    Unk800BCF00 *q;
    Unk800BCE4C *e;
    s32 i;
    u8 b = D_800B1FC0[D_800BCE54->f8];

    for (i = 2; i < 0x20; i++) {
        e = D_800BCE5C[i];
        if (!(~e->f0 & 0x4000) && e->f4E > 0) {
            q = D_800BCEF8[i].fC;
            if (q->f1D == b || q->f1D == (b & 0xF0)) {
                func_8004E0FC(i);
            }
            if (q->f1E == b || q->f1E == (b & 0xF0)) {
                func_8004E124(i);
            }
        }
    }
}
