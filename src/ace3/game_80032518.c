#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

/* Used by this file alone; defined in another (a common in commons.c). */
Unk800BCBE0 *D_800BCBE0;
extern Unk800BD080 *D_800BD080;
int D_800BCF5C;
u8 *D_800BCF58;
Unk800BCE50 *D_800BCE50;
extern u8 *D_800BD098;
extern unsigned char D_800B0DA0[];
extern unsigned char D_800B0E94[];
extern int D_800C6EA0[];
extern char D_800C70D0[];
char *D_800BCF50;

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", D_800234F8);

void func_80032518(int a0)
{
    int *r = (int *)D_800BCE54->f28;

    switch (a0) {
    case 6:
        D_800BCE54->bounds.minX = 0x80000001;
        D_800BCE54->bounds.maxX = 0x7FFFFFFF;
        D_800BCE54->bounds.minY = 0x80000001;
        D_800BCE54->bounds.maxY = 0;
        D_800BCE54->bounds.minZ = 0x80000001;
        D_800BCE54->bounds.maxZ = 0x7FFFFFFF;
        D_800BCE54->f0 |= 0x18;
        r[0x7C/4] = 0x80000001;
        r[0x80/4] = 0xFF6E0000;
        r[0x84/4] = 0x80000001;
        r[0x8C/4] = 0x7FFFFFFF;
        r[0x90/4] = 0xFFEF8000;
        r[0x94/4] = 0x7FFFFFFF;
        return;
    case 32:
    case 47:
    case 53:
        D_800BCE54->bounds.minX = 0x80000001;
        D_800BCE54->bounds.maxX = 0x7FFFFFFF;
        D_800BCE54->bounds.minY = 0xFF48A000;
        D_800BCE54->bounds.maxY = 0x1770000;
        D_800BCE54->bounds.minZ = 0x80000001;
        D_800BCE54->bounds.maxZ = 0x7FFFFFFF;
        D_800BCE54->f0 |= 0x10;
        r[0x7C/4] = 0xDE96E000;
        r[0x80/4] = 0xFF5D4000;
        r[0x84/4] = 0xEA906000;
        r[0x8C/4] = 0x56F0000;
        r[0x90/4] = 0xFFEF8000;
        r[0x94/4] = 0x11764000;
        return;
    case 55:
        D_800BCE54->bounds.minX = 0x80000001;
        D_800BCE54->bounds.maxX = 0x7FFFFFFF;
        D_800BCE54->bounds.minY = 0xFF48A000;
        D_800BCE54->bounds.maxY = 0x1770000;
        D_800BCE54->bounds.minZ = 0x80000001;
        D_800BCE54->bounds.maxZ = 0x7FFFFFFF;
        D_800BCE54->f0 |= 0x10;
        r[0x7C/4] = 0x80000001;
        r[0x80/4] = 0xFF5D4000;
        r[0x84/4] = 0x80000001;
        r[0x8C/4] = 0x7FFFFFFF;
        r[0x90/4] = 0xFFEF8000;
        r[0x94/4] = 0x7FFFFFFF;
        return;
    case 42:
    case 58:
        {
            Unk800BCE54 *d = D_800BCE54;
            d->bounds.minX = 0x80000001;
            d->bounds.maxX = 0x7FFFFFFF;
            d->bounds.minY = 0x80000001;
            d->bounds.maxY = 0x7FFFFFFF;
            d->bounds.minZ = 0x80000001;
            d->bounds.maxZ = 0x7FFFFFFF;
            r[0] |= 0x1000;
            r[0x7C/4] = 0x80000001;
            r[0x80/4] = 0x80000001;
            r[0x84/4] = 0x80000001;
            r[0x8C/4] = 0x7FFFFFFF;
            r[0x90/4] = 0x7FFFFFFF;
            r[0x94/4] = 0x7FFFFFFF;
            d->f0 |= 0x300;
        }
        return;
    default:
        r[0x7C/4] = 0x80000001;
        r[0x80/4] = 0x80000001;
        r[0x84/4] = 0x80000001;
        r[0x8C/4] = 0x7FFFFFFF;
        r[0x90/4] = 0;
        r[0x94/4] = 0x7FFFFFFF;
        D_800BCE54->bounds.minX = 0x80000001;
        D_800BCE54->bounds.maxX = 0x7FFFFFFF;
        D_800BCE54->bounds.minY = 0x80000001;
        D_800BCE54->bounds.maxY = 0x7FFFFFFF;
        D_800BCE54->bounds.minZ = 0x80000001;
        D_800BCE54->bounds.maxZ = 0x7FFFFFFF;
        return;
    }
}

Unk800BCE48 *D_800BCE48;
int func_800357C0(void);
void func_80077880(Unk800BCE54_28 *arg0, s32 arg1, s32 arg2, s32 arg3, SVECTOR *arg4);
void func_8004C6EC(void);
void func_80038B2C(void);
void func_8003A008(void);
void func_8007DA98(void);
void func_80084A6C(void);
void func_8006C588(void);
void func_8006CE70(Unk800BCE4C *arg0);
void func_8004D794(s32 arg0);
void func_800324AC(u32 arg0);
void func_80032080(s32 arg0, s32 arg1);
void func_80032518(int a0);

/* The stage header the stage block starts with, as far as the camera setup reads it. */
typedef struct {
    char pad0[0xC];
    s16 fC;
    s16 fE;
    char pad10[0x2C];
    s16 f3C;
    s16 f3E;
    s16 f40;
    s16 f42;
    s16 f44;
    s16 f46;
    s16 f48;
    s16 f4A;
    s16 f4C;
    s16 f4E;
    s16 f50;
    s16 f52;
    s16 f54;
} Unk80032754_Head;

/* The 0x44-byte stage block D_800BCE50 holds at +0x18 and D_800BCE54 at +0x244. */
typedef struct {
    Unk80032754_Head *f0;
    char pad4[8];
    u16 **fC;
    char pad10[4];
    s16 **f14;
    char pad18[0x2C];
} Unk80032754_Stage;

typedef struct {
    char pad0[8];
    s32 f8;
    char *fC;
    char pad10[8];
    Unk80032754_Stage f18;
    u32 f5C;
    char pad60[0x10];
    s32 f70;
    s32 f74;
} Unk80032754_50;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    char pad10[0x18];
    Unk800BCE54_28 *f28;
    char pad2C[0x14];
    s32 f40;
    s32 f44;
    s32 f48;
    char pad4C[0x14];
    s32 f60;
    s32 f64;
    s32 f68;
    s16 f6C[3][3];
    char pad7E[0xE];
    s16 f8C[3][3];
    char pad9E[0xE];
    s32 fAC[3];
    char padB8[0x244 - 0xB8];
    Unk80032754_Stage f244;
    void *f288;
    char pad28C[0x10];
    s16 f29C;
    s16 f29E;
    WorldBounds bounds;
    s32 f2B8;
} Unk80032754_54;

/* The table of 0x26 bytes D_800234F8, which the function copies to its frame whole. */
typedef struct {
    u8 b[0x26];
} Unk800234F8;
extern Unk800234F8 D_800234F8;

#define CAM ((Unk80032754_54 *)D_800BCE54)
#define SYS ((Unk80032754_50 *)D_800BCE50)
#define STAGE_COUNT_A (*(s32 *)((char *)D_800BCE60 + 0x103C))
#define STAGE_COUNT_B (*(s32 *)((char *)D_800BCE60 + 0x1044))
#define SAVED_F3B0 (*(s32 *)((char *)D_800BCE60 + 0x3B0))
#define SAVED_F3B4 (*(s32 *)((char *)D_800BCE60 + 0x3B4))

void func_80032754(void)
{
    SVECTOR v;
    SVECTOR ang;
    MATRIX m;
    Unk800234F8 tbl;
    Unk800BCE4C *pl;
    Unk80032754_Stage *st;
    s32 i;

    if (D_800BCE60->f3AC == 0) {
        func_800357C0();
    }
    D_800BCE48->f0 |= 5;
    D_800BCE48->f4 = 0;
    D_800BCE48->f14 = 2;
    D_800BCE60->f0 |= 0x10000000;
    SYS->f70 = SAVED_F3B0;
    SYS->f74 = SAVED_F3B4;
    DrawSync(0);
    func_80027538(SYS->f5C);
    D_800BCE54 = func_80027410(0x2BC);
    CAM->f0 = 0;
    CAM->f4 = 0;
    CAM->f8 = 0;
    CAM->fC = 0;
    CAM->f29C = 0;
    CAM->f29E = 0;
    CAM->bounds.minX = 0x80000001;
    CAM->bounds.maxX = 0x7FFFFFFF;
    CAM->bounds.minY = 0x80000001;
    CAM->bounds.maxY = 0x7FFFFFFF;
    CAM->bounds.minZ = 0x80000001;
    CAM->bounds.maxZ = 0x7FFFFFFF;
    CAM->f244 = SYS->f18;
    CAM->f244.fC[3] = (u16 *)SYS->f8;
    D_800BCE5C = func_80027410(0x100);
    D_800BCE4C = D_800BCE5C + 0x20;
    for (i = 0; i < 2; i++) {
        D_800BCE5C[i] = func_80027410(0x58);
    }
    for (i = 2; i < 0x20; i++) {
        D_800BCE5C[i] = func_80027410(0x5C);
    }
    for (i = 0; i < 0x20; i++) {
        D_800BCE4C[i] = func_80027410(0x94);
    }
    for (i = 0; i < 0x40; i++) {
        Unk800BCE4C *o = D_800BCE5C[i];

        o->f0 = 0;
        o->f4 = 0;
        o->f5 = 0;
        o->f6 = 0;
        o->f8.vx = 0;
        o->f8.vy = 0;
        o->f8.vz = 0;
        o->f18.vx = 0;
        o->f18.vy = 0;
        o->f18.vz = 0;
    }
    for (i = 0; i < 0x40; i++) {
        Unk800BCE4C *o = D_800BCE5C[i];

        o->f20.vx = 0;
        o->f20.vy = 0;
        o->f20.vz = 0;
        o->f30.vx = 0;
        o->f30.vy = 0;
        o->f30.vz = 0;
        o->f38.vx = 0;
        o->f38.vy = 0;
        o->f38.vz = 0;
        o->f48 = 0;
        o->f4A = 0;
        o->f4C = 0;
        o->f4E = 0;
        o->f50 = 0;
        o->f54 = 0;
    }
    D_800BCE5C[0]->f5 |= 1;
    CAM->f28 = (Unk800BCE54_28 *)((char *)D_800BCE54 + 0xB8);
    func_80077880(CAM->f28, 0x128, CAM->f244.f0->fC, CAM->f244.f0->fE, (SVECTOR *)(SYS->fC + 4));
    CAM->f40 = CAM->f44 = CAM->f48 = 0;
    CAM->f60 = CAM->f64 = CAM->f68 = 0;
    SetGeomOffset(0, 0);
    func_800A7138(*(s16 *)((char *)CAM->f28 + 0x24));
    func_8005E7EC(*(s16 *)((char *)CAM->f28 + 0x28), *(s16 *)((char *)CAM->f28 + 0x2A), *(s16 *)((char *)CAM->f28 + 0x24));
    CAM->f288 = func_80027410(0x24);
    func_8005EAB8(CAM->f244.f0->fC, CAM->f244.f0->fE, (int)CAM->f288);
    {
        Unk80032754_54 *c = CAM;
        Unk80032754_Head *h;
        s16 (*a)[3];
        s16 (*b)[3];
        s32 *t;

        v.vx = 0;
        v.vy = 0;
        v.vz = 0x1000;
        h = c->f244.f0;
        a = c->f8C;
        a[0][0] = h->f40;
        a[1][0] = h->f42;
        a[2][0] = h->f44;
        a[0][1] = h->f50;
        a[1][1] = h->f52;
        a[2][1] = h->f54;
        a[0][2] = 0;
        a[1][2] = 0;
        a[2][2] = 0;
        b = c->f6C;
        b[0][0] = 0;
        b[0][1] = 0;
        b[0][2] = 0;
        b[1][0] = 0;
        b[1][1] = 0;
        b[1][2] = 0;
        b[2][0] = 0;
        b[2][1] = 0;
        b[2][2] = 0;
        t = c->fAC;
        t[0] = h->f46;
        t[1] = h->f48;
        t[2] = h->f4A;
        ang.vx = h->f3C;
        ang.vy = h->f3E;
        ang.vz = 0;
        RotMatrixYXZ(&ang, &m);
        ApplyMatrixSV(&m, &v, (SVECTOR *)b[0]);
        ang.vx = h->f4C;
        ang.vy = h->f4E;
        ang.vz = 0;
        RotMatrixYXZ(&ang, &m);
        ApplyMatrixSV(&m, &v, (SVECTOR *)c->f6C[1]);
    }
    func_8004C6EC();
    func_80038B2C();
    tbl = D_800234F8;
    pl = D_800BCE5C[0];
    pl->f4 = 0;
    pl->f48 = tbl.b[D_800BCE60->f38E];
    func_8003A008();
    func_8007DA98();
    func_80084A6C();
    func_8006C588();
    func_8006CE70(D_800BCE5C[0]);
    func_8004D794(0);
    st = &CAM->f244;
    for (i = 2; i < 0x40; i++) {
        Unk800BCE4C *o = D_800BCE5C[i];
        s32 n;

        if (~o->f0 & 0x4000) {
            continue;
        }
        n = o->f4;
        if ((o->f0 & 0x20) && (~o->f5 & 2)) {
            if (n >= STAGE_COUNT_B) {
                continue;
            }
            n = st->f14[n][1];
        } else {
            if (n * 4 >= STAGE_COUNT_A) {
                continue;
            }
            n = (s16)st->fC[n * 4][1] >> 2;
            if (n < 0xF) {
                n = 0xF;
            }
        }
        if (o->f0 & 0x20) {
            if (o->f4A <= 0) {
                o->f4A = n - o->f4A;
            }
            if (o->f4C <= 0) {
                o->f4C = n - o->f4C;
            }
        } else {
            o->f4A += n;
            o->f4C += n;
        }
    }
    for (i = 0; i < 2; i++) {
        Unk800BCE4C *o = D_800BCE5C[i];

        o->f4A = 0x36;
        o->f4C = 0x36;
    }
    func_80035740(1);
    func_80032518(D_800BCE60->f38C);
    CAM->f2B8 = func_80027478(0);
    if (D_800BCE60->f3A5 != 0) {
        func_800324AC(CAM->f2B8);
        SYS->f70 = 0x4000000;
        SYS->f74 = 0;
    } else {
        func_800323F8(CAM->f2B8);
    }
    CAM->f4 = SYS->f70;
    CAM->f8 = SYS->f74;
    func_80032080(0, 0);
}

void func_80032F18(s32 arg0, s32 arg1)
{
    u8 *p = (u8 *)D_800BCE50;
    Unk800BCE54 *q = D_800BCE54;

    *(s32 *)(p + 0x70) = arg0;
    *(s32 *)(p + 0x74) = arg1;
    q->f0 |= 0x20000000;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80032F3C);

void func_8003307C(void)
{
    func_800396E8();

    if (0x20000000 & ~*(u32 *)D_800BCE60)
    {
        func_8006CB10();
        func_8007DAC8();
    }
}

void func_800330CC(void)
{
    func_8007F8E4();
    func_8006CB10();
    func_8007DAC8();
    func_800850D8();
}

void func_80033104(void)
{
    int buf[6];
    Unk800BCE54_28 *s;
    int v;
    u8 *p;

    func_8005C270();
    if ((~*(u32 *)D_800BCE60) & 0x20000000) {
        if ((~D_800BCE54->f4) & 0x1000) {
            s = D_800BCE54->f28;
            func_800729DC();
            func_80045898();
            func_80038A3C();
            func_800517F4();
            func_8004658C();
            func_8006C5B4();
            func_8007DAC8();
            func_800850D8();
            buf[0] = *(u32 *)(D_800BD098 + 0x1C);
            func_8003A23C((Unk8003A23C *)(&buf[0]));
            v = buf[4];
            p = D_800BD098;
            s->fBC = v;
            *(u32 *)(p + 0x18) = buf[5];
        }
    }
}

void func_800331E0(void)
{
    Unk800BCE54_28 *p;
    int buf[6];

    if ((~*(s32 *)D_800BCE60 & 0x20000000) != 0) {
        p = D_800BCE54->f28;
        func_800729DC();
        func_80045898();
        func_80038A3C();
        func_800517F4();
        func_8004658C();
        func_8006C5B4();
        func_8007DAC8();
        func_800850D8();
        buf[0] = *(s32 *)(D_800BD098 + 0x1C);
        func_8003A23C((Unk8003A23C *)buf);
        p->fBC = buf[4];
        *(s32 *)(D_800BD098 + 0x18) = buf[5];
    }
}

void func_8003329C(void) {
}

void func_800332A4(void) {
    func_80057BBC();
}

void func_800332C4(void)
{
    func_8005B124();
}

void func_800332E4(SVECTOR *arg0, MATRIX *arg1, MATRIX *arg2) {
    func_80030778((SVECTOR *)((char *)arg0 + 0x14), arg1);
    TransposeMatrix(arg1, arg2);
}

extern u_long *func_8007DB00(u_long *, u_long *);
extern u_long *func_80085204(u_long *, u_long *);

void func_80033324(void)
{
    SetRotMatrix(&D_800BCE54->f4C);
    SetTransMatrix(&D_800BCE54->f4C);
    SetBackColor(D_800BCE54->fAC,
                 D_800BCE54->fB0,
                 D_800BCE54->fB4);
    SetColorMatrix(&D_800BCE54->f8C);
    D_800BCE54->f14 = func_8007DB00(D_800BCE54->f10 + 1, D_800BCE54->f14);
    SetRotMatrix(&D_800BCE54->f4C);
    SetTransMatrix(&D_800BCE54->f4C);
    D_800BCE54->f14 = func_80085204(D_800BCE54->f10 + 1, D_800BCE54->f14);
}

extern char D_800B09B4[];
extern u_long *func_8006C5EC(u_long *, u_long *);

void func_800333D8(void)
{
    SetRotMatrix(&D_800BCE54->f4C);
    SetTransMatrix((MATRIX *)D_800B09B4);
    D_800BCE54->f14 = func_8006C5EC(D_800BCE54->f10 + 1, D_800BCE54->f14);
}

extern u_long *func_80068334(s32, u_long *, u_long *, s32 *);

void func_8003342C(void)
{
    s32 work[130];
    Unk800BCE54 *p;
    u_long *r;

    p = D_800BCE54;
    r = func_80068334((s32)&p->f244, p->f10 + 1, p->f14, work);
    D_800BCE54->f14 = r;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_8003346C);

void func_800337BC(void)
{
    func_8004C998();
}

void func_800337DC(void)
{
    D_800BCE54->f14 = func_8002D3F4(D_800BCE54->f10, D_800BCE54->f14);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80033814);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800339E0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80033DC0);

void func_80033EF0(void)
{
    D_800BCE54->f0 |= 2;
    func_800339E0(func_80032F3C);

    if (*(u32 *)D_800BCE60 & 0x20000000) {
        func_80034718();
        D_800BCE54->f14 = func_80034930(*(u32 *)((char *)D_800BCE60 + 0xC), D_800BCE54->f14);
        if (*(u32 *)D_800BCE60 & 0x08000000) {
            func_8002C6F4(0);
        }
    } else if (~*(u32 *)D_800BCE60 & 0x10000000) {
        int flag = 0;

        if (*(u16 *)((char *)D_800BCE60 + 0x156) & 1) {
            *(u16 *)((char *)D_800BCE60 + 0x156) &= ~1;
            flag = 1;
        }
        if (*(u32 *)((char *)D_800BCE60 + 0x12C) & 0x40) {
            flag = 1;
        }
        if (flag) {
            *(u32 *)D_800BCE60 |= 0x04000000;
            func_8002C6F4(1);
        }
    }

    func_80033DC0();
}

void func_80034000(void)
{
    D_800BCE54->f0 &= -3;
    func_800339E0(func_8003307C);
    func_80033DC0();
}

extern u_long *func_80035578(u_long *, u_long *, int);
extern u_long *func_8003545C(u_long *, u_long *);

int func_80034040(void)
{
    D_800BCE54->f0 &= ~2;
    func_800339E0(func_800330CC, D_800BCE54);

    if (D_800BCE60->f3A5 != 0) {
        D_800BCE54->f14 = func_80035578(D_800BCE60->fC, D_800BCE54->f14, 0x1000);
        if (D_800BCE54->f0 & 0x10000000) {
            func_8003048C();
            func_8002C6A8(0, 0);
            if (D_800BCE60->f3A5 == 1 ||
                (D_800BCE60->input.buttons & 0x10)) {
                D_800BCE60->f3A5 = 0;
                return 0x60000000 | D_800BCE60->f3A0;
            }
            return 0x50000000;
        }
    } else {
        if (D_800BCE60->f39E == 0) {
            D_800BCE54->f14 = func_8003545C(D_800BCE60->fC, D_800BCE54->f14);
        }
    }
    return func_80033DC0();
}

void func_80034160(void)
{
    Unk800BCE54 *p;
    u_long *tmp;

    D_800BCE54->f0 &= ~2;
    func_800339E0(func_80033104, D_800BCE54);

    if (D_800BCE54->f4 & 0x1000)
    {
        func_8003514C();
        tmp = func_800353E8(D_800BCE60->fC, D_800BCE54->f14);
        p = D_800BCE54;
        p->f14 = tmp;
        D_800BCE60->f0 |= 0x2000000;

        if (p->f0 & 0x20)
        {
            p->f0 &= ~0x20;
            func_8002DDE0();
            ((void (*)())func_8002937C)();
            func_80032F18(0x400, D_800BCE54->f8);
            func_8006D078();
        }
    }

    func_80033DC0();
}

void func_8003423C(void)
{
    D_800BCE54->f0 &= -3;
    func_800332A4();
    func_80033DC0();
}

void func_80034274(void)
{
    D_800BCE54->f0 &= -3;
    func_800332C4();
    func_80033DC0();
}

void func_800342AC(void)
{
    D_800BCE54->f0 &= ~2;
    func_800339E0(func_800331E0);
    func_80033DC0();
}

void func_800342EC(void)
{
    Unk800BCE60 *p;
    Unk800BCE54 *q;

    p = D_800BCE60;
    q = D_800BCE54;
    *(int *)p |= 0x2000000;
    q->f0 &= -3;
    func_80035044(p, q);
    func_800339E0(func_8003329C);
    D_800BCE54->f14 = func_80035184(*(int *)((char *)D_800BCE60 + 0xC), D_800BCE54->f14);
    func_80033DC0();
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80034360);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800343C8);

u32 *func_800346C0(u32 *a0, u32 *a1, int a2)
{
    ((u8 *)a1)[3] = 1;
    a1[1] = (a2 & 0x9FF) | 0xE1000000;
    a1[0] = (a1[0] & 0xFF000000) | (a0[0] & 0xFFFFFF);
    a0[0] = (a0[0] & 0xFF000000) | ((u32)a1 & 0xFFFFFF);
    return a1 + 2;
}

#define P ((PadX *)D_800BCE60)

void func_80034718(void) {
    Unk800BCE54 *a = D_800BCE54;
    PadX *p;
    short *s;
    a->f0 |= 0x40;
    s = (short *)((char *)a + 0x29C);
    if (P->f130 & 1) {
        *(u16 *)((char *)a + 0x29C) -= 1;
    }
    if (P->f130 & 2) {
        *(u16 *)((char *)a + 0x29C) += 1;
    }
    if (*(short *)((char *)a + 0x29C) < 0) {
        *(short *)((char *)a + 0x29C) = 4;
    }
    if (!(*(short *)((char *)a + 0x29C) < 5)) {
        *(short *)((char *)a + 0x29C) = 0;
    }
    if (*(short *)((char *)a + 0x29C) == 1) {
        PadX *q = P;
        if (q->f130 & 0xC) {
            q->f39D = q->f39D == 0;
        }
    }
    if (*s == 2) {
        PadX *r = P;
        if (r->f130 & 0xC) {
            r->f39E = r->f39E == 0;
            if (P->f39E) {
                func_80035740(0);
            } else {
                func_80035740(1);
            }
        }
    }
    if (P->f12C & 0x40) {
        *s = 0;
    }
    p = P;
    if (p->f12C & 0x10) {
        switch (*s) {
        case 0:
            p->f0 |= 0x8000000;
            break;
        case 3:
            p->f0 |= 0x8000000;
            D_800BCE54->f0 |= 0x40000000;
            break;
        case 4:
            p->f0 |= 0x8000000;
            D_800BCE54->f0 |= 0x80000000;
            break;
        }
    }
}

/* One 8-byte entry of the pause menu's label table at D_800B0A58. */
typedef struct {
    u8 b[8];
} Unk800B0A58;
extern Unk800B0A58 D_800B0A58[];
extern s32 D_800B0AE0[];
/* The frame and the highlight bar: this function's two local initialisers, which cc1 keeps in
 * .sdata and reaches without $gp. Declared without a size until the unit defines that data. */
extern RECT D_800BCBC0[];
extern RECT D_800BCBC8[];
u_long *func_80034360(s32 x, s32 y, u32 ot, u_long *prim, Unk800B0A58 *uv, s32 shade);
u_long *func_800343C8(u32 ot, u_long *prim, RECT *rect, s32 arg3);

u_long *func_80034930(u32 a0, u_long *a1)
{
    RECT frame = D_800BCBC0[0];
    RECT box = D_800BCBC8[0];
    s16 *sel = &CAM->f29C;

    if (*sel == 0) {
        a1 = func_80034360(box.x + 6, box.y + 5 + D_800B0AE0[0], a0, a1, &D_800B0A58[1], 0x60);
        a1 = (u_long *)func_800346C0((u32 *)a0, (u32 *)a1, 0x35);
    } else {
        a1 = func_80034360(box.x + 6, box.y + 5 + D_800B0AE0[0], a0, a1, &D_800B0A58[1], 0x40);
        a1 = (u_long *)func_800346C0((u32 *)a0, (u32 *)a1, 0x55);
    }
    if (*sel == 1) {
        a1 = func_80034360(box.x + 6, box.y + 5 + D_800B0AE0[1], a0, a1, &D_800B0A58[8], 0x60);
        a1 = func_80034360(box.x + 0x33, box.y + 5 + D_800B0AE0[1], a0, a1, &D_800B0A58[7], 0x60);
        a1 = func_80034360(box.x + 0x71, box.y + 5 + D_800B0AE0[1], a0, a1, &D_800B0A58[3 + D_800BCE60->f39D], 0x60);
        a1 = (u_long *)func_800346C0((u32 *)a0, (u32 *)a1, 0x35);
    } else {
        a1 = func_80034360(box.x + 6, box.y + 5 + D_800B0AE0[1], a0, a1, &D_800B0A58[8], 0x40);
        a1 = func_80034360(box.x + 0x33, box.y + 5 + D_800B0AE0[1], a0, a1, &D_800B0A58[7], 0x40);
        a1 = func_80034360(box.x + 0x71, box.y + 5 + D_800B0AE0[1], a0, a1, &D_800B0A58[3 + D_800BCE60->f39D], 0x40);
        a1 = (u_long *)func_800346C0((u32 *)a0, (u32 *)a1, 0x55);
    }
    if (*sel == 2) {
        a1 = func_80034360(box.x + 6, box.y + 5 + D_800B0AE0[2], a0, a1, &D_800B0A58[2], 0x60);
        a1 = func_80034360(box.x + 0x72, box.y + 5 + D_800B0AE0[2], a0, a1, D_800BCE60->f39E == 0 ? &D_800B0A58[4] : &D_800B0A58[3], 0x60);
        a1 = (u_long *)func_800346C0((u32 *)a0, (u32 *)a1, 0x35);
    } else {
        a1 = func_80034360(box.x + 6, box.y + 5 + D_800B0AE0[2], a0, a1, &D_800B0A58[2], 0x40);
        a1 = func_80034360(box.x + 0x72, box.y + 5 + D_800B0AE0[2], a0, a1, D_800BCE60->f39E == 0 ? &D_800B0A58[4] : &D_800B0A58[3], 0x40);
        a1 = (u_long *)func_800346C0((u32 *)a0, (u32 *)a1, 0x55);
    }
    if (*sel == 3) {
        a1 = func_80034360(box.x + 6, box.y + 5 + D_800B0AE0[3], a0, a1, &D_800B0A58[9], 0x60);
        a1 = func_80034360(box.x + 0x19, box.y + 5 + D_800B0AE0[3], a0, a1, &D_800B0A58[10], 0x60);
        a1 = func_80034360(box.x + 0x50, box.y + 5 + D_800B0AE0[3], a0, a1, &D_800B0A58[6], 0x60);
        a1 = (u_long *)func_800346C0((u32 *)a0, (u32 *)a1, 0x35);
    } else {
        a1 = func_80034360(box.x + 6, box.y + 5 + D_800B0AE0[3], a0, a1, &D_800B0A58[9], 0x40);
        a1 = func_80034360(box.x + 0x19, box.y + 5 + D_800B0AE0[3], a0, a1, &D_800B0A58[10], 0x40);
        a1 = func_80034360(box.x + 0x50, box.y + 5 + D_800B0AE0[3], a0, a1, &D_800B0A58[6], 0x40);
        a1 = (u_long *)func_800346C0((u32 *)a0, (u32 *)a1, 0x55);
    }
    if (*sel == 4) {
        a1 = func_80034360(box.x + 6, box.y + 5 + D_800B0AE0[4], a0, a1, &D_800B0A58[5], 0x60);
        a1 = func_80034360(box.x + 0x50, box.y + 5 + D_800B0AE0[4], a0, a1, &D_800B0A58[6], 0x60);
        a1 = (u_long *)func_800346C0((u32 *)a0, (u32 *)a1, 0x35);
    } else {
        a1 = func_80034360(box.x + 6, box.y + 5 + D_800B0AE0[4], a0, a1, &D_800B0A58[5], 0x40);
        a1 = func_80034360(box.x + 0x50, box.y + 5 + D_800B0AE0[4], a0, a1, &D_800B0A58[6], 0x40);
        a1 = (u_long *)func_800346C0((u32 *)a0, (u32 *)a1, 0x55);
    }
    box.y += D_800B0AE0[*sel];
    a1 = func_800343C8(a0, a1, &box, 1);
    a1 = (u_long *)func_800346C0((u32 *)a0, (u32 *)a1, 0x55);
    a1 = func_800343C8(a0, a1, &frame, 2);
    a1 = func_80034360(0x7D, 0x4A, a0, a1, &D_800B0A58[0], 0xC0);
    return (u_long *)func_800346C0((u32 *)a0, (u32 *)a1, 0x15);
}

void func_80035044(void *arg0, void *arg1)
{
    Unk800BCE54_244_0 *p;

    D_800BCE54->f0 |= 0x40;
    p = (Unk800BCE54_244_0 *)((char *)D_800BCE54 + 0x29C);
    if (*(int *)((char *)D_800BCE60 + 0x130) & 1) {
        p->f2--;
    }
    if (*(int *)((char *)D_800BCE60 + 0x130) & 2) {
        p->f2++;
    }
    if (p->f2 < 0) {
        p->f2 = 1;
    }
    if (p->f2 >= 2) {
        p->f2 = 0;
    }
    if (D_800BCE60->input.fC & 0x10) {
        switch (p->f2) {
        case 0:
            D_800BCE54->f0 |= 0x40000000;
            break;
        case 1:
            D_800BCE54->f0 |= 0x80000000;
            break;
        }
    }
}

void func_8003514C(void)
{
    Unk800BCE54 *p;
    int v;

    p = D_800BCE54;
    v = p->f0;
    p->f0 = v | 0x40;
    if (*(int *)((char *)D_800BCE60 + 0x12C) & 0x40) {
        p->f0 = v | 0x60;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80035184);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", D_800235F4);

extern char D_800104AC[];
extern char D_800235F4[];

u_long *func_800353E8(u_long *a0, u_long *a1)
{
    int x;
    int y;

    x = *(u16 *)(D_800104AC + (((u32)D_800BCE54->fC << 9) & 0x7E00));
    x = (short)x >> 2;
    if (x < 0) x = -x;
    y = (x >> 6) << 8;
    return func_8003563C(a0, a1, 0x28, 0xD4, y, D_800235F4);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_8003545C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80035578);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_8003563C);

void func_80035740(s32 arg0)
{
    if (arg0 == 0 ||
        ((u8 *)D_800BCE60)[0x39E] != 0 ||
        (D_800BCE54->f28->f50 & 0x800)) {
        D_800BCE54->f0 |= 1;
    } else {
        D_800BCE54->f0 &= -2;
    }
}

void func_800357B4(void)
{
    D_800BCBE0->f8 = 0;
}

extern short D_800B0B08[];
extern short D_800B0B84[];
extern void func_80037070(void);
extern u_long *func_800362A0(u_long *, u_long *, int);

int func_800357C0(void)
{
    int r;
    Unk800BCE60 *p;
    Unk800BCBE0 *t;
    int z;

    r = func_8002CAD0();
    p = D_800BCE60;
    if (r == D_800B0B08[p->f38C]) {
        D_800BCBE0->f6 = 1;
        D_800BCBE0->f2 = func_8002CA2C(0);
    } else if (r == D_800B0B84[p->f38E]) {
        D_800BCBE0->f6 = 2;
        D_800BCBE0->f2 = func_8002CA2C(0);
    }
    if (D_800BCBE0->f0 <= 0) {
        func_80037070();
    }
    if ((unsigned short)(D_800BCBE0->f0 - 1) < 2) {
        D_800BCE60->f14 =
            func_800362A0(D_800BCE60->fC,
                          D_800BCE60->f14, 0);
    }
    if (D_800BCBE0->f0 >= 3) {
        func_80037108();
    }
    t = D_800BCBE0;
    z = t->f8 == 0;
    t->f0 = t->f0 + 1;
    return z << 26;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800358F8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80035A38);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80035F18);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80035F98);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80036130);

extern short D_800B0BD0[][2];
extern int func_8002C63C(int *, int);
extern void func_8002C82C(int *, int, int, int);

int func_800361BC(void)
{
    void *t;

    D_800BCE50->f60 = D_800B0BD0[D_800BCE60->f3A6][0];
    t = func_80027410(func_8002C63C(&D_800BCE50->f60, 1));
    D_800BCBE0->f8 = 1;
    func_8002C82C(&D_800BCE50->f60, 1, (int)t, (int)func_800357B4);
    func_800357C0();
    return 0x4000000;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_8003623C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800362A0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800363B0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80036440);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800364C4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800365FC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80036824);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800369C8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80036A84);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_80032518", D_800239A0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80036E84);

extern void func_800369C8(void);
extern u_long *func_80036440(u_long *, u_long *);

void func_80037070(void)
{
    int c;

    D_800BCBE0->f5 = 0;
    c = D_800BCBE0->f4;
    switch (c) {
    case 0:
        func_800369C8();
        break;
    case 1:
        func_800369C8();
        break;
    case 2:
        D_800BCE60->f14 =
            func_80036440(D_800BCE60->fC,
                          D_800BCE60->f14);
        break;
    }
}

void func_80037108(void)
{
    switch (D_800BCBE0->f4) {
    case 0:
        *(int *)((char *)D_800BCE60 + 0x14) = func_80036A84(*(int *)((char *)D_800BCE60 + 8), *(int *)((char *)D_800BCE60 + 0x14));
        break;
    case 1:
        *(int *)((char *)D_800BCE60 + 0x14) = func_80036E84(*(int *)((char *)D_800BCE60 + 8), *(int *)((char *)D_800BCE60 + 0x14));
        break;
    case 2:
        *(int *)((char *)D_800BCE60 + 0x14) = func_800364C4(*(int *)((char *)D_800BCE60 + 8), *(int *)((char *)D_800BCE60 + 0x14));
        break;
    }
}

Unk800BCEB4 *D_800BCEB4;
Unk800BCEB0 *D_800BCEB0;
s32 D_800BCED0;
s32 D_800BCED4;
s32 D_800BCED8;
u8 D_800BCEDC;
u8 D_800BCEDD;
void func_80072780(Unk80071770 *);
void func_800540E0(void);
void func_80037E50(void);
void func_80076290(void);
void func_800762B0(void);
void func_800762F0(int arg);
int func_8007953C(void);
int func_800304CC(void);
void func_80042524(void);
void func_8004596C(void);
void func_80056234(s32 arg0, s32 arg1);

/* The parts of what D_800BCEB0 points to that func_800371C4 reads. */
typedef struct { char pad0[0x24]; s32 f24[4]; char pad34[0x14]; u8 f48[4]; } Unk800371C4;

s32 func_800371C4(void)
{
    Unk800BCE4C *o = D_800BCE5C[0];
    s32 ret = 0;
    s32 mode;
    s32 n;
    Unk80071770 pose;

    func_800540E0();
    mode = D_800BCE54->f4;
    if (mode & 2) {
        D_800BCE60->f0 |= 0x10000000;
        if (D_800BCEB4->f3F == 1 && D_800BCE54->f8 == 0 && D_800BCE54->fC < 0x10) {
            D_800BCE54->f14 = func_80084560(D_800BCE54->f10 + 1, D_800BCE54->f14, 0x1000 - (D_800BCE54->fC << 8));
        }
        if (D_800BCE54->fC == 0) {
            if (D_800BCE60->f38C == 0x2A) {
                func_800762B0();
            } else if (D_800BCE54->f8 == 0 && (D_800BCE60->f38C == 6 || D_800BCE60->f38C == 0xE || D_800BCE60->f38C == 0x2C)) {
                func_800762F0(0);
            } else {
                func_800762D0();
            }
            func_8007953C();
        }
        if (func_8006CB30() & 0x7000) {
            D_800BCEB4->f29 = 9;
            D_800BCEB4->f2A = 5;
            func_80032F18(8, 1);
            D_800BCE60->f0 |= 0x10000000;
            func_80056518();
            func_8002C71C(0);
        } else if (D_800BCE54->fC > 0x3C && func_8005650C() == 0) {
            if (D_800BCE60->f38C == 0x2A) {
                func_80076290();
            } else {
                func_80076274();
            }
            func_800794D8(D_800BCE60->f39F);
            func_80032F18(4, D_800BCE54->f8);
            D_800BCE60->f0 &= ~0x10000000;
            func_8004CEB0(((Unk800371C4 *)D_800BCEB0)->f48[D_800BCE54->f8]);
        }
    } else if (mode & 4) {
        if (func_8006CB30() & 0x7000) {
            D_800BCEB4->f2A = 5;
            D_800BCEB4->f29 = 9;
            func_80032F18(8, 1);
            D_800BCE60->f0 |= 0x10000000;
            func_80056518();
            func_8002C71C(0);
        } else if (D_800BCEB4->f10 == ((Unk800371C4 *)D_800BCEB0)->f24[D_800BCE54->f8]) {
            D_800BCEB4->f2A = 5;
            D_800BCEB4->f29 = 9;
            func_80032F18(8, 4);
            D_800BCE60->f0 |= 0x10000000;
            func_80056518();
            func_8002C71C(0);
        } else if (o->f8.vx < D_800BCEB0->f10 || D_800BCEB0->f14 < o->f8.vx || o->f8.vz < D_800BCEB0->f18 || D_800BCEB0->f1C < o->f8.vz
                   || (D_800BCE60->f38C == 0x3A && o->f8.vy > -0x300000)
                   || (D_800BCE60->f38C == 0x2A && (o->f8.vy < -0xEA60000 || o->f8.vy > 0x3A98000))) {
            if (D_800BCE60->f38C != 0x20 && D_800BCE60->f38C != 0x2F && D_800BCE60->f38C != 0x35) {
                D_800BCEB4->f2A = 5;
                D_800BCEB4->f29 = 9;
                func_80032F18(8, 8);
                D_800BCE60->f0 |= 0x10000000;
                func_80056518();
                func_8002C71C(0);
            }
        } else if (D_800BCEB4->f29 == 9) {
            func_80032F18(8, D_800BCEB4->f27);
            D_800BCE60->f0 |= 0x10000000;
            if (D_800BCE60->f38C == 6) {
                func_80056518();
            }
            func_8002C71C(0);
        }
        n = ((Unk800371C4 *)D_800BCEB0)->f24[D_800BCE54->f8] - D_800BCEB4->f10;
        if (n == 0x708) {
            func_8004CEB0(0xA);
            D_800BCEB4->f1C = 1;
            D_800BCEB4->f14 = n;
        }
        if (n >= 0x708) {
            if (D_800BCEB4->f1C == 1 && D_800BCEB4->f14 < 0x708) {
                n = D_800BCEB4->f14;
            }
            if (n >= 0x708) {
                return ret;
            }
        }
        if (n % 30 == 0) {
            if (n > 300) {
                func_8002DB4C(0x38);
            } else {
                func_8002DB4C(0x39);
            }
        }
    } else if (mode & 8) {
        D_800BCE60->f0 |= 0x10000000;
        if ((D_800BCE54->f8 & 0x62) || D_800BCE54->f8 == 0) {
            if (func_8006CB30() & 0x7000) {
                D_800BCEB4->f29 = 9;
                func_80032F18(8, 1);
                D_800BCE60->f0 |= 0x10000000;
                D_800BCEB4->f30 = 0;
                func_80056518();
                D_800BCEB4->f2A = 5;
                return 0;
            }
        }
        if (D_800BCE54->f8 != 0) {
            if (D_800BCE54->f8 & 2) {
                n = 0;
            } else if (D_800BCE54->f8 & 0x20) {
                n = 1;
            } else if (D_800BCE54->f8 & 0x40) {
                n = 0x32;
            } else {
                n = 2;
            }
            if (D_800BCE54->fC == 0) {
                if (D_800BCE60->f38C == 0x3A && (D_800BCE54->f8 & 8)) {
                    func_800762F0(0);
                } else if (~D_800BCE54->f8 & 1) {
                    if (D_800BCE60->f38C == 0x2A) {
                        func_800762B0();
                    } else {
                        func_800762D0();
                    }
                }
                D_800BCEDC = 0;
            }
            if (D_800BCE60->f38C == 6) {
                D_800BCED4 = 0x3C;
                D_800BCED8 = 0;
                D_800BCED0 = 0x5A;
            } else {
                D_800BCED8 = 0x3C;
                D_800BCED4 = 0xB4;
                D_800BCED0 = 0xD2;
            }
            if (D_800BCE54->fC == D_800BCED8) {
                func_8004CEB0(n);
            }
            if (D_800BCE54->fC >= D_800BCED4 && D_800BCEDC == 0 && func_8005650C() == 0) {
                D_800BCEB4->f31 = 2;
                D_800BCEB4->f30 = 1;
                D_800BCEDC = 1;
                D_800BCEB4->f32 = 0x1E;
                D_800BCEB4->f1A = 0;
            }
            if (D_800BCE54->fC >= D_800BCED0 && D_800BCEDC == 1 && func_8005650C() == 0 && D_800BCEB4->f30 == 0) {
                if (D_800BCEB4->f29 == 0) {
                    func_800304CC();
                } else {
                    func_8003048C();
                }
                func_80056518();
                func_80042524();
                func_80037E50();
            }
        } else {
            if (D_800BCE54->fC == 0) {
                if (D_800BCEB4->f29 != 0) {
                    n = D_800BCE60->f38C;
                    func_800762D0();
                    if (n == 6 && (D_800BCEB4->f2A & 2)) {
                        D_800BCED4 = 0;
                        D_800BCED0 = 0x1E;
                    } else if (n == 0x17) {
                        D_800BCED4 = 0x78;
                        D_800BCED0 = 0x96;
                    } else {
                        D_800BCED4 = 0x3C;
                        D_800BCED0 = 0x5A;
                    }
                } else {
                    D_800BCED4 = -1;
                    D_800BCED0 = 0x5A;
                }
            }
            if (D_800BCE54->fC == D_800BCED4) {
                D_800BCEB4->f31 = 2;
                D_800BCEB4->f30 = 1;
                D_800BCEB4->f32 = 0x1E;
                D_800BCEB4->f1A = 0;
            }
            if (D_800BCE54->fC >= D_800BCED0 && func_8005650C() == 0 && D_800BCEB4->f30 == 0) {
                if (D_800BCEB4->f29 == 0) {
                    func_800304CC();
                } else {
                    func_8003048C();
                    func_800849EC();
                    func_8004596C();
                }
                func_80042524();
                func_80056518();
                func_80037E50();
            }
        }
    } else if (mode & 0x10) {
        if (D_800BCE54->fC == 0 && D_800BCE60->f38C == 0x2E && D_800BCE54->f8 == 2) {
            func_80048AD4(0);
        }
    } else if (mode & 0x20) {
    } else if (mode & 0x40) {
    } else if (mode & 0x400) {
    } else if (mode & 0x800) {
    } else if (mode & 0x2000) {
    } else if (mode & 0x1000) {
    } else if (mode & 0x80) {
    } else if (mode & 0x100) {
    } else if (mode & 0x200) {
    } else if (mode & 0x4000) {
    } else if (mode & 0x8000) {
    } else if (mode & 0x10000) {
    } else if (mode & 0x200000) {
    } else if (mode & 0x100000) {
        if (D_800BCE54->fC == 0) {
            D_800BCEDD = 0;
            if (D_800BCE60->f38C == 6) {
                pose.f0.vx = 0xC7C00000;
                pose.f0.vy = 0xFF448000;
                pose.f0.vz = 0xD7C00000;
                pose.f10.vx = 0;
                pose.f10.vy = -0x2000;
                pose.f10.vz = 0;
                func_80072780(&pose);
            } else if (D_800BCE60->f38C == 9) {
                pose.f0.vx = 0;
                pose.f0.vy = 0xFE2B4000;
                pose.f0.vz = 0;
                pose.f10.vx = 0;
                pose.f10.vy = 0;
                pose.f10.vz = 0;
                func_80072780(&pose);
            }
            func_800762F0(0);
            func_800794D8(D_800BCE60->f39F);
            func_80030464();
        }
        if (D_800BCE54->fC == 0x1E) {
            func_80056234(D_800BCEB4->f3E, 0);
        }
        if (D_800BCEDD == 0 && D_800BCE54->fC > 0x96 && func_8005650C() == 0) {
            D_800BCEDD = 1;
        }
        if (D_800BCEDD == 1) {
            D_800BCEB4->f31 = 2;
            D_800BCEB4->f30 = 1;
            D_800BCEDD = 2;
            D_800BCEB4->f32 = 0x1E;
            D_800BCEB4->f1A = 0;
        }
        if (D_800BCEDD == 2 && D_800BCEB4->f30 == 0) {
            func_80037E50();
            func_8003048C();
        }
    }
    return ret;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80037E50);

void func_80038054(int idx, int off)
{
    *(int *)((char *)D_800BCE60 + 0x1038) = D_800B0DA0[off + idx * 4];
}

int func_80038078(int a0, int a1)
{
    unsigned char *p = (unsigned char *)D_800BCE60;
    int v = D_800B0E94[a1 + a0 * 2];
    p[0x3A8] = v;
    return v;
}

void func_8003809C(void) {
    D_800C6EA0[11] &= ~1;
    func_80046600();
    func_80046854();
    func_800469EC();
    func_80046DFC();
    func_8004701C();
    func_8004833C();
    func_80049438();
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80038100);

int func_800382D4(int index)
{
    int mask;
    int v;

    mask = 0xFFEFFFFF;
    v = D_800C6FD0[index];
    v = v & ~1;
    v = v & ~0x2000;
    v = v & ~0x1000;
    v = v & ~0x4000;
    v = v & mask;
    v = v | 2;
    D_800C6FD0[index] = v;
    return v;
}

void func_80038320(int idx)
{
    Unk800BCE4C *p;
    int *q;

    p = D_800BCE5C[idx];
    p->f0 &= ~0x200;
    p->f0 &= ~0x400;
    p->f0 &= 0xFFFF7FFF;
    q = &D_800C6FD0[idx];
    *q &= 0xFF000000;
    p->f0 &= ~0x10000;
    *q |= 4;
    D_800C70D0[idx] = 0x96;
}

s32 func_80047A54(void);
void func_80030EF8(VECTOR *m, SVECTOR *r, VECTOR *v);
void func_80030F64(SVECTOR *rot, SVECTOR *delta);
void func_80081C30(VECTOR *arg0, void *arg1, s32 arg2, s32 arg3);
void func_800829BC(void *a0, void *a1, int a2);
void func_80082D38(void *a0, void *a1);

void func_800383AC(void)
{
    Unk800BCE4C *o;
    s32 i;
    s32 m;

    for (i = 2; i < 0x20; i++) {
        o = D_800BCE5C[i];
        if (~o->f0 & 0xC000) {
            continue;
        }
        if (o->f54 & 0x800000) {
            func_80030F64(&o->f18, &o->f30);
        }
        if (o->f54 & 0x400000) {
            func_80030EF8(&o->f20, &o->f30, &o->f38);
        }
        if (o->f54 & 0x200000) {
            func_80030EF8(&o->f20, &o->f18, &o->f38);
        }
        if (o->f54 < 0) {
            o->f8.vx += o->f38.vx;
            o->f8.vy += o->f38.vy;
            o->f8.vz += o->f38.vz;
        }
        o->f54 &= 0xFF000000;
    }
    if (D_800BCE54->f4 == 4) {
        func_80047A54();
    }
    m = D_800BCE60->f38C;
    if (m == 0x20 || m == 0x2F || m == 0x35) {
        for (i = 2; i < 0x20; i++) {
            Unk800BCE4C *q = D_800BCE5C[i];

            if (~q->f0 & 0xC000) {
                continue;
            }
            if (q->f8.vy < (s32)0xFF4AC000) {
                q->f8.vy = 0xFF4AC000;
            }
            if (q->f8.vy > (s32)0xFFF9C000) {
                q->f8.vy = 0xFFF9C000;
            }
        }
    }
    if (m == 6) {
        for (i = 2; i < 0x20; i++) {
            Unk800BCE4C *q = D_800BCE5C[i];

            if (~q->f0 & 0xC000) {
                continue;
            }
            func_80082E80(&q->f8, &q->f38, -D_800BCEB0->f4);
        }
    }
    if ((m == 0x11 || m == 0x1F || m == 0x26 || m == 0x2E) && D_800BCEB4->f3C >= 3) {
        for (i = 2; i < 0x20; i++) {
            Unk800BCE4C *q = D_800BCE5C[i];

            if (~q->f0 & 0xC000) {
                continue;
            }
            if (q->f48 == 0x2D && (D_800C6FD0[i] & 0x200000)) {
                func_80081C30(&q->f8, &q->f38, D_800BCE54->fC + i, 3);
                break;
            }
        }
    }
    if (m == 0x1F || m == 0x20 || m == 0x21 || m == 0x26 || m == 0x2E || m == 0x2F || m == 0x30 || m == 0x35) {
        for (i = 2; i < 0x20; i++) {
            o = D_800BCE5C[i];
            if (~o->f0 & 0xC000) {
                continue;
            }
            if (o->f48 == 0x1A) {
                if (((m == 0x21 || m == 0x30 || m == 0x35) && o->f4E <= 200 && o->f4E > 0) || (m == 0x26 && D_800BCE54->f8 == 1)) {
                    func_80081C30(&o->f8, &o->f38, D_800BCE54->fC + i, 2);
                    o->f5 &= ~8;
                } else if (~D_800BCEB4->f0 & 2) {
                    if (!(m == 0x26 && D_800BCE54->f8 > 0) && !(m == 0x30 && D_800BCE54->f8 >= 2) && (o->f5 & 8)) {
                        func_800829BC(&o->f8, &o->f38, 2);
                        o->f5 &= ~8;
                    }
                }
            }
            if (o->f48 == 0x1B) {
                if ((m == 0x21 || m == 0x2E || m == 0x35) && o->f4E <= 200 && o->f4E > 0) {
                    func_80081C30(&o->f8, &o->f38, D_800BCE54->fC + i, 2);
                    o->f5 &= ~8;
                }
            }
        }
    }
    if (m == 0x22 || m == 0x36) {
        for (i = 2; i < 0x20; i++) {
            o = D_800BCE5C[i];
            if (~o->f0 & 0xC000) {
                continue;
            }
            if (o->f48 == 0x19 && (o->f5 & 8)) {
                func_800829BC(&o->f8, &o->f38, 3);
                o->f5 &= ~8;
            }
        }
    }
    if (m == 0x1B) {
        for (i = 2; i < 0x20; i++) {
            Unk800BCE4C *q = D_800BCE5C[i];
            s32 flags;

            if (~q->f0 & 0xC000) {
                continue;
            }
            flags = D_800C6FD0[i];
            if (~flags & 1) {
                continue;
            }
            if (q->f48 == 0x27 && (flags & 0x200000)) {
                func_80082D38(&q->f8, &q->f38);
            }
        }
    }
    if (m == 0x3A) {
        for (i = 2; i < 0x20; i++) {
            Unk800BCE4C *q = D_800BCE5C[i];

            if (~q->f0 & 0xC000) {
                continue;
            }
            func_800829BC(&q->f8, &q->f38, 4);
        }
    }
}

void func_80038A3C(void)
{
    func_80038100();
    func_8003809C();
    func_800383AC();
}

void func_80038A6C(void)
{
    Unk800BCE4C *p;
    Unk800BCE4C **q;

    func_8004D84C();
    p = *D_800BCE5C;
    p->f4 = 0;
    q = D_800BCE5C;
    p->f0 = 0x1C240;
    *(s32 *)((char *)p + 8) = 0;
    *(s32 *)((char *)p + 0xC) = 0xFFB50000;
    *(s32 *)((char *)p + 0x10) = 0;
    *(s16 *)((char *)p + 0x18) = 0;
    *(s16 *)((char *)p + 0x1A) = 0;
    *(s16 *)((char *)p + 0x1C) = 0;
    q[1]->f0 = 1;
}

void func_80038AD4(void)
{
    func_8004E3A8();
}

void func_80038AF4(char *a0)
{
    Unk800BCE4C **p;
    int v;

    p = D_800BCE5C;
    *(int *)a0 |= 0x100;
    v = (int)&(*p)->f8;
    *(int *)(a0 + 0x38) = 0;
    *(int *)(a0 + 0x3C) = 0;
    *(int *)(a0 + 0x40) = 0;
    *(short *)(a0 + 0x48) = 0;
    *(short *)(a0 + 0x4A) = 0;
    *(short *)(a0 + 0x4C) = 0;
    *(int *)(a0 + 0x34) = v;
}

void func_80038B2C(void)
{
    char *p;

    p = *(char **)((char *)D_800BCE54 + 0x260);
    D_800BCF50 = p;
    if (*(int *)p == 3) {
        D_800BCF50 = D_800BCF50 + *(int *)(D_800BCF50 + (rand() % 3) * 4 + 4);
    }
    func_8004D1AC();
    func_80053E08();
    func_80053BAC();
    func_8002CBCC();
    func_80056198();
    func_8004CE9C();
    func_8005B648();
    func_8004856C();
    func_80038A6C();
    func_80038AD4();
    func_80045FF0();
    func_80038AF4((char *)D_800BCE54->f28);
    func_80048BDC();
    func_80051824();
}

void func_80038C28(void)
{
    func_80053DA0();
    func_8004DB40();
    func_8004E620();
    func_80030464();
    *(u32 *)D_800BCE60 |= 0x10000000;
}

void func_80038C78(void) {
    int off;
    int i = 0;
    u_long *p = (u_long *)D_800BCE60;

    off = 0x18C;
    *p = *p | 0x10000000;
    func_8006C530();
    D_800BCF5C = func_80027478(i);
    D_800BCF58 = func_80027410(0x98C);
    func_8002759C((int *)D_800BCF58, (int *)D_800BCE54->f28, 0x63);
    do {
        func_8002759C((int *)(D_800BCF58 + off), (int *)D_800BCE5C[i], 8);
        i++;
        off += 0x20;
    } while (i < 0x40);
}

extern void func_800849EC(void);

void func_80038D1C(int arg0)
{
    Unk800BCE54_28 *p;
    s32 temp[8];
    int i;
    int off;

    p = D_800BCE54->f28;
    func_8002759C((int *)p, (int *)D_800BCF58, 0x63);
    func_800777B0(p, p->f28, p->f2A, p->f24,
                  *(s32 *)((u8 *)D_800BCE54 + 0x288));

    if (arg0 != 0) {
        i = 0;
        off = 0x18C;
        for (; i < 0x40; i++, off += 0x20) {
            func_8002759C(temp, (int *)(D_800BCF58 + off), 8);
            {
                Unk800BCE4C *q = D_800BCE5C[i];
                q->f0 = temp[0];
                if (i == 0) {
                    func_80072780((Unk80071770 *)&q->f8);
                }
            }
        }
    } else {
        i = 0;
        off = 0x18C;
        for (; i < 0x40; i++, off += 0x20) {
            func_8002759C((int *)D_800BCE5C[i],
                          (int *)(D_800BCF58 + off), 8);
        }
    }

    func_80027538(D_800BCF5C);
    func_800849EC();
    {
        u32 *p60 = (u32 *)D_800BCE60;
        *p60 &= 0xEFFFFFFF;
        func_8006C530();
    }
    func_80037E50();
}

void func_80038E48(void)
{
    D_800BD080->f1548 = 0;
}

void func_80038E58(void) {
    int i;
    for (i = 0; i < 0x40; i++) {
        D_800BCE5C[i]->f0 &= 0xFFFEFFFF;
    }
}

void *func_80038E98(void *a0)
{
    Unk800BCE54_28 *dst = D_800BCE54->f28;

    dst->f14 = ((u16 *)a0)[2];
    dst->f16 = ((u16 *)a0)[3];
    dst->f18 = ((u16 *)a0)[4];
    dst->f4 = *(s32 *)((char *)a0 + 0xC) << 12;
    dst->f8 = *(s32 *)((char *)a0 + 0x10) << 12;
    dst->fC = *(s32 *)((char *)a0 + 0x14) << 12;
    return (char *)a0 + 0x18;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_80038F00);

typedef struct {
    u32 f0;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
    s32 fC;
    s32 f10;
    s32 f14;
} Src80039028;

typedef struct {
    s32 f0;
    u8 f4;
    u8 f5;
    u16 f6;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s16 f18;
    s16 f1A;
    s16 f1C;
    s16 f1E;
} Dst80039028;

void *func_80039028(Src80039028 *a0)
{
    Dst80039028 *a1;

    a1 = (Dst80039028 *)D_800BCE5C[(a0->f0 >> 8) & 0x3F];
    a1->f0 |= 0x14000;
    a1->f18 = a0->f4;
    a1->f1A = a0->f6;
    a1->f1C = a0->f8;
    a1->f8 = a0->fC << 12;
    a1->fC = a0->f10 << 12;
    a1->f10 = a0->f14 << 12;
    if ((a0->f0 >> 14) & 1)
        a1->f5 |= 8;
    else
        a1->f5 &= 0xF7;
    return a0 + 1;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80032518", func_800390E4);

void *func_8003916C(void *p)
{
    Unk80071770 loc;
    unsigned int *wp = (unsigned int *)p;
    unsigned short *hp = (unsigned short *)p;
    unsigned int w;

    loc.f0.vx = wp[3] << 12;
    loc.f0.vy = wp[4] << 12;
    loc.f0.vz = wp[5] << 12;
    loc.f10.vx = hp[2];
    loc.f10.vy = hp[3];
    loc.f10.vz = hp[4];

    w = wp[0];
    if (((w >> 8) & 7) == 0) {
        if ((w >> 21) & 1) {
            func_8006C6B8((w >> 11) & 0x1F, 0x1801, &loc);
        } else {
            func_8006C740((w >> 11) & 0x1F);
        }
    }
    return (int *)wp + 6;
}
