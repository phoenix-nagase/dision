#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

/* Used by this file alone; defined in another. */
extern void *D_80112E0C;
extern long *D_80112E10;
extern Unk80112E18 *D_80112E18;
extern Ovl2Cam *D_800BCE54;
extern Ovl2Unk800BD044 *D_800BD044;
extern char D_8010ED18[];
extern int (*D_80111730[])(void);
extern int D_80111700[];
extern int func_800FB330(int);
extern int func_800F770C(int);
extern LINE_F2 *func_800F6DA4(Ovl2PrimSrc2 *, LINE_F2 *, u_long *);
extern int func_800A0E88(int, int);
extern void func_800A1308(int);
extern int func_8002C63C(int, int);
extern void func_8002C82C(int, int, int, char *);
extern char D_8009B904[];
extern void (*D_8010984C[])(int);
extern int func_800FE864(unsigned int, unsigned int, int);
typedef struct {
    int w[6];
} Ovl2Blk24;
extern Ovl2Ent **D_800BCE5C;
extern int **D_800BCE4C;
extern void func_800F34B0(int);
extern void func_800F33F8(int);
extern void func_800F34C8(int, int, int);
extern void func_800F3DB4(int);
extern char D_800CD688[];
extern int func_8002C580(int);
extern void func_8002C8D8(int, int, int);
extern void func_8002C6F4(int);
extern void func_8002C71C(int);
extern Ovl2Unk80112E14 *D_80112E14;
extern int func_8002B9EC(int *, void *);
extern int func_800ACF58(int, int, void *);
extern int func_800AD398(int);
extern void func_800ACF28(int);
extern void func_8002BBE0(void *);
extern void func_800F9B10(void);
extern void func_800F7C24(int);
extern void func_800F8C0C(void);
extern int func_800F8FA8(int, int);
extern int func_800F7EA4(int);
extern void (*D_8010ECF8[])(void);
extern POLY_G4 *func_800F7244(Ovl2PolySrcG4 *, POLY_G4 *, u_long *);
extern void func_800F4A78(char *);
extern char D_800CD66C[];
extern char *D_8010EB3C[][3];
extern int func_800E2494(int);
extern void func_800A8680(unsigned long *, int);
extern UnkBig *D_80112E04;

/* Typed views of the two context globals; stores through members keep later loads of the globals liftable. */
#define OVL2_CX ((Ovl2Ctx *)D_800BCE60)
#define OVL2_GS ((Ovl2Gs *)D_80112DC4)
#define OVL2_MN ((Ovl2Menu *)D_80112E10)
#define OVL2_SN ((Ovl2Snd *)D_80112E0C)

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", func_800F5CA4);

void func_800F5FF8(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        D_80112E04->a[i].f29 = 0;
        D_80112E04->a[i].f28 = 0;
        D_80112E04->a[i].f0 = 0;
    }
    for (i = 0; i < 8; i++) {
        D_80112E04->b[i].f29 = 0;
        D_80112E04->b[i].f28 = 0;
        D_80112E04->b[i].f0 = 0;
    }
    D_80112E04->f3D0 = 0;
    D_80112E04->f3D1 = 0;
}

void func_800F60A4(void)
{
    u8 *p;
    u8 *q;
    int i;

    p = D_800BCE60;
    i = 0xB3;
    q = p + 0x95C;
    p = p + 0xA0F;
    do {
        p[0x43C] = 0;
        i = i - 1;
        p = p - 1;
    } while (i >= 0);

    i = 0x4F;
    p = q + 0x4F;
    do {
        p[0x3EC] = 0;
        i = i - 1;
        p = p - 1;
    } while (i >= 0);
}

void func_800F60E8(void) {
}

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", D_800CD184);

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", D_800CD18C);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", func_800F60F0);

int *func_800F6774(int *p, int mode) {
    short arr[4];
    int *q = p;
    int *base = q;
    int *t;

    q = q + 3;

    if (mode == 0) {
        arr[0] = 0;
        arr[1] = 0;
        arr[2] = 0x140;
        arr[3] = 0x1E0;
    } else if (mode == 1) {
        arr[0] = 0x14;
        arr[1] = 0x46;
        arr[2] = 0x80;
        arr[3] = 0xF0;
    }

    func_800A8F20(base, arr);

    t = D_80112DC4;
    *(unsigned *)base = (*(unsigned *)base & 0xFF000000) | (*(unsigned *)t[2] & 0xFFFFFF);
    *(unsigned *)t[2] = (*(unsigned *)t[2] & 0xFF000000) | ((unsigned)base & 0xFFFFFF);

    return q;
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", func_800F6848);

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", D_800CD230);

void func_800F6CB4(void) {
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", func_800F6CBC);

LINE_F2 *func_800F6DA4(Ovl2PrimSrc2 *s, LINE_F2 *p, u_long *ot)
{
    LINE_F2 *q = p;
    p++;
    setlen(q, 3);
    setcode(q, 0x40);
    setSemiTrans(q, s->abe);
    q->r0 = s->r;
    q->g0 = s->g;
    q->b0 = s->b;
    q->x0 = s->x0;
    q->y0 = s->y0;
    q->x1 = s->x1;
    q->y1 = s->y1;
    addPrim(ot, q);
    return p;
}

void func_800F6E68(int a, int b, int c)
{
    int r;

    r = (int)func_800F6DA4((Ovl2PrimSrc2 *)a, (LINE_F2 *)b, (u_long *)c);
    *(unsigned short *)(a + 2) = *(unsigned short *)(a + 2) + 1;
    *(unsigned short *)(a + 6) = *(unsigned short *)(a + 6) + 1;
    func_800F6DA4((Ovl2PrimSrc2 *)a, (LINE_F2 *)r, (u_long *)c);
}

LINE_F3 *func_800F6EC0(Ovl2LineSrc3 *s, LINE_F3 *p, u_long *ot)
{
    LINE_F3 *q = p;
    p++;
    setlen(q, 5);
    setcode(q, 0x48);
    q->pad = 0x55555555;
    setSemiTrans(q, s->abe);
    q->r0 = s->r;
    q->g0 = s->g;
    q->b0 = s->b;
    q->x0 = s->x0;
    q->y0 = s->y0;
    q->x1 = s->x1;
    q->y1 = s->y1;
    q->x2 = s->x2;
    q->y2 = s->y2;
    addPrim(ot, q);
    return p;
}

LINE_F3 *func_800F6FB0(Ovl2LineSrc3 *s, LINE_F3 *p, u_long *ot)
{
    p = func_800F6EC0(s, p, ot);
    s->y0++;
    s->y1++;
    s->y2++;
    return func_800F6EC0(s, p, ot);
}

LINE_F4 *func_800F7014(Ovl2LineSrc4 *s, LINE_F4 *p, u_long *ot)
{
    LINE_F4 *q = p;
    p++;
    setlen(q, 6);
    setcode(q, 0x4C);
    q->pad = 0x55555555;
    setSemiTrans(q, s->abe);
    q->r0 = s->r;
    q->g0 = s->g;
    q->b0 = s->b;
    q->x0 = s->x0;
    q->y0 = s->y0;
    q->x1 = s->x1;
    q->y1 = s->y1;
    q->x2 = s->x2;
    q->y2 = s->y2;
    q->x3 = s->x3;
    q->y3 = s->y3;
    addPrim(ot, q);
    return p;
}

LINE_F4 *func_800F711C(Ovl2LineSrc4 *s, LINE_F4 *p, u_long *ot)
{
    p = func_800F7014(s, p, ot);
    s->y0++;
    s->y1++;
    s->y2++;
    return func_800F7014(s, p, ot);
}

TILE *func_800F7180(Ovl2PrimSrc2 *s, TILE *p, u_long *ot)
{
    TILE *q = p;
    p++;
    setlen(q, 3);
    setcode(q, 0x60);
    setSemiTrans(q, s->abe);
    q->r0 = s->r;
    q->g0 = s->g;
    q->b0 = s->b;
    q->x0 = s->x0;
    q->y0 = s->y0;
    q->w = s->x1;
    q->h = s->y1;
    addPrim(ot, q);
    return p;
}

POLY_G4 *func_800F7244(Ovl2PolySrcG4 *s, POLY_G4 *p, u_long *ot)
{
    POLY_G4 *q = p;
    p++;
    setlen(q, 8);
    setcode(q, 0x38);
    setSemiTrans(q, s->abe);
    q->r0 = s->r0;
    q->g0 = s->g0;
    q->b0 = s->b0;
    q->r1 = s->r1;
    q->g1 = s->g1;
    q->b1 = s->b1;
    q->r2 = s->r2;
    q->g2 = s->g2;
    q->b2 = s->b2;
    q->r3 = s->r3;
    q->g3 = s->g3;
    q->b3 = s->b3;
    q->x0 = s->x0;
    q->y0 = s->y0;
    q->x1 = s->x1;
    q->y1 = s->y1;
    q->x2 = s->x2;
    q->y2 = s->y2;
    q->x3 = s->x3;
    q->y3 = s->y3;
    addPrim(ot, q);
    return p;
}

POLY_G3 *func_800F73A4(Ovl2PolySrcG3 *s, POLY_G3 *p, u_long *ot)
{
    POLY_G3 *q = p;
    p++;
    setlen(q, 6);
    setcode(q, 0x30);
    setSemiTrans(q, s->abe);
    q->r0 = s->r0;
    q->g0 = s->g0;
    q->b0 = s->b0;
    q->r1 = s->r1;
    q->g1 = s->g1;
    q->b1 = s->b1;
    q->r2 = s->r2;
    q->g2 = s->g2;
    q->b2 = s->b2;
    q->x0 = s->x0;
    q->y0 = s->y0;
    q->x1 = s->x1;
    q->y1 = s->y1;
    q->x2 = s->x2;
    q->y2 = s->y2;
    addPrim(ot, q);
    return p;
}

void func_800F74C8(void)
{
    Ovl2Snd *p;

    D_80112E0C = p = (Ovl2Snd *)func_80027410(0x101C); /* FAKE(expr): the global is stored first, then the fields through p */
    p->fC = 0x3FFF;
    p->f4 = 0;
    p->f8 = 0;
    p->f0 = 0;
    p->f10 = 0xFF;
    p->f14 = 0;
}

void func_800F7514(void *a0)
{
    *(int *)((char *)D_80112E0C + 0x1018) = (int)a0;
}

void func_800F7524(int a, int b)
{
    int r;

    r = func_8002C580(1);
    OVL2_SN->f8 = b;
    switch (a) {
    case 1:
        if (r == 0) {
            func_8002C8D8(OVL2_SN->f1018 + (b * 3 << 2), 1, 0);
            OVL2_SN->f4 = OVL2_SN->f8;
            OVL2_SN->f0 |= 1;
        }
        break;
    case 2:
        if (OVL2_SN->f0 & 2)
            func_8002C6F4(0);
        else
            func_8002C6F4(1);
        break;
    case 3:
        func_8002C71C(0);
        OVL2_SN->f0 &= ~1;
        OVL2_SN->f0 &= ~2;
        break;
    }
    if (OVL2_SN->f4 != OVL2_SN->f8 || (r == 0 && (OVL2_SN->f0 & 1))) {
        if (r < 2 && !(OVL2_CX->f128 & 0xC) && a == 0) {
            func_8002C71C(0);
            func_8002C8D8(OVL2_SN->f1018 + (OVL2_SN->f8 * 3 << 2), 1, 0);
            OVL2_SN->f4 = OVL2_SN->f8;
            OVL2_SN->f0 |= 1;
            OVL2_SN->f0 &= ~2;
        }
    }
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", func_800F770C);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", func_800F77A4);

int func_800F787C(void) {
    int *p = D_80112E0C;
    short *tbl = *(short **)((char *)p + 0x1018);
    return tbl[p[1] * 6];
}

int func_800F78B0(void)
{
    int mask;
    int i;
    int m;
    int v;

    mask = 0xF;
    for (i = 1; i < 0x38; i++) {
        if (i == 0x13 || i == 0x31 || i == 0x36)
            continue;
        v = ((unsigned char *)D_800BCE60)[i + 0xC1C];
        m = 5;
        if (v)
            m = v;
        v = ((unsigned char *)D_800BCE60)[i + 0xC58];
        if (v && v < m)
            m = v;
        v = ((unsigned char *)D_800BCE60)[i + 0xC94];
        if (v && v < m)
            m = v;
        if (m == 5)
            return 0;
        if (m >= 2)
            mask &= ~8;
        if (m >= 3)
            mask &= ~4;
        if (m >= 4)
            mask &= ~2;
    }
    return mask;
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", func_800F7994);

int func_800F7BE8(void)
{
    if (func_800DEE84(2) == 0)
        return 0;
    func_801085F8(2);
    func_80108874(1);
    return 1;
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", func_800F7C24);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", func_800F7EA4);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", func_800F8AC4);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", func_800F8C0C);

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", D_800CD398);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", func_800F8FA8);

extern int func_800FEBB8(int, int, int, int);

void func_800F9B10(void)
{
    int r;

    r = func_800FEBB8(*(short *)(D_800BCE60 + 0x38C), *(short *)(D_800BCE60 + 0x38E), 0, ((u8 *)D_80112E10)[0x14]);
    switch (r) {
    case 0:
        D_800BCE60[0x3A9] = 1;
        break;
    case 1:
        D_800BCE60[0x3A9] = 2;
        break;
    case 2:
        D_800BCE60[0x3A9] = 3;
        break;
    case 3:
        D_800BCE60[0x3A9] = 4;
        break;
    case 4:
        D_800BCE60[0x3A9] = 5;
        break;
    case 5:
        D_800BCE60[0x3A9] = 6;
        break;
    }
    r = func_800FEBB8(*(short *)(D_800BCE60 + 0x38C), *(short *)(D_800BCE60 + 0x38E), 1, ((u8 *)D_80112E10)[0x15]);
    switch (r) {
    case 0:
        D_800BCE60[0x3AA] = 0;
        D_800BCE60[0x3AB] = 0;
        break;
    case 1:
        D_800BCE60[0x3AA] = 1;
        D_800BCE60[0x3AB] = 1;
        break;
    case 2:
        D_800BCE60[0x3AA] = 2;
        D_800BCE60[0x3AB] = 2;
        break;
    case 3:
        D_800BCE60[0x3AA] = 1;
        D_800BCE60[0x3AB] = 3;
        break;
    case 4:
        D_800BCE60[0x3AA] = 4;
        D_800BCE60[0x3AB] = 4;
        break;
    case 5:
        D_800BCE60[0x3AA] = 10;
        D_800BCE60[0x3AB] = 10;
        break;
    case 6:
        D_800BCE60[0x3AA] = 7;
        D_800BCE60[0x3AB] = 7;
        break;
    case 7:
        D_800BCE60[0x3AA] = 1;
        D_800BCE60[0x3AB] = 5;
        break;
    case 8:
        D_800BCE60[0x3AA] = 6;
        D_800BCE60[0x3AB] = 6;
        break;
    }
}

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", D_800CD3E0);

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", D_800CD66C);

void func_800F9CF0(void)
{
    TILE *p;
    int i;

    p = (TILE *)OVL2_GS->f274;
    p->x0 = 0;
    p->w = 0x84;
    p->h = 0x13E;
    p->y0 = 0x1D;
    setlen(p, 3);
    p->r0 = 0;
    p->g0 = 0;
    p->b0 = 0;
    p->code = 0x60;
    setaddr(p, getaddr(OVL2_GS->f8));
    setaddr(OVL2_GS->f8, p);
    OVL2_GS->f274 = (int)(p + 1);
    i = OVL2_GS->f1E0[OVL2_GS->fC0];
    if (i <= 0) i = 1;
    if (i >= 0x25) i = 0x24;
    func_800F35B8(7);
    func_800F33D0(0, 0x80, 0);
    func_800F33A8(0xC, 0x40);
    func_800F4A78(D_800CD66C);
    func_800F33A8(0xC, 0x60);
    func_800F4A78(D_8010EB3C[i][0]);
    func_800F33A8(0xC, 0x70);
    func_800F4A78(D_8010EB3C[i][1]);
    func_800F33A8(0xC, 0x90);
    func_800F4A78(D_8010EB3C[i][2]);
}

void func_800F9E68(void)
{
    long *p = (long *)D_80112E10;
    *(short *)((char *)p + 2) = 0;
    *(short *)((char *)p + 0) = 1;
    func_800DEF94(4, 0);
    if (*(int *)((char *)D_800BCE60 + 0x96C) & 0x10)
        func_800F9CF0();
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", func_800F9EC8);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", func_800FA4E4);

void func_800FA860(void)
{
    func_800DEF94(1, 1);
    func_800DEF94(4, 0);
    if (func_800DEE84(8) == 2) {
        OVL2_MN->f0 = 4;
        OVL2_MN->f2 = 0;
    }
    if (OVL2_CX->f96C & 0x10)
        func_800F9CF0();
}

void func_800FA8E0(void)
{
    short *p;

    if (OVL2_CX->f96C & 0x10)
        func_800F9CF0();
    if (OVL2_CX->f12C & 0x10) {
        if ((OVL2_CX->f128 & 0x2F) == 0) {
            func_800DEE08(8, 3, -1, -1);
            func_800DEE08(2, 3, -1, -1);
            func_800DEE08(8, 3, -1, -1);
            func_800DEE08(1, 3, -1, -1);
            func_800DEE08(7, 3, -1, -1);
            func_8002DB4C(0x5B);
            func_8002DB4C(0x3C);
            p = (short *)D_80112E10;
            p[0] = 5;
            p[1] = 1;
        }
    }
    if (OVL2_CX->f12C & 0x20) {
        if ((OVL2_CX->f128 & 0x5F) == 0) {
            func_800DEE08(8, 3, -1, -1);
            func_8002DB4C(0x5B);
            func_8002DB4C(0x3B);
            p = (short *)D_80112E10;
            p[0] = 5;
            p[1] = 2;
        }
    }
}

void func_800FAA48(void)
{
    int n;

    if (OVL2_MN->f2 == 2)
        func_800DEF94(4, 0);
    else
        func_800DEF94(4, 1);
    if (func_800DEE84(8) == 0) {
        if (OVL2_MN->f2 == 1) {
            OVL2_MN->f10 = 0;
            OVL2_GS->f84 = 3;
            OVL2_GS->f86 = 0;
            func_800F9B10();
            func_80027538((int)D_80112E10);
            func_800F7524(3, 0);
            func_8002DB4C(0x5A);
        }
        if (OVL2_MN->f2 == 2) {
            if (!(OVL2_CX->f96C & 0x10)) {
                func_800DEE08(3, 1, 0, 0x19);
                func_800DEE08(5, 1, 0, 0x19);
                func_800DEE08(6, 1, 0, 0x19);
                n = 8;
            } else
                n = 3;
            func_800DEE08(n, 1, 0, 0x19);
            func_800DEDF0(0, 0x7701);
            func_8002DB4C(0x5A);
            OVL2_MN->f0 = 0;
            OVL2_MN->f10 |= 2;
        }
    } else
        func_800F7C24(func_800DEEA8(8));
    if (OVL2_CX->f96C & 0x10)
        func_800F9CF0();
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", func_800FABE8);

void func_800FB10C(void)
{
    if (~OVL2_CX->f96C & 0x10) {
        if (*(short *)D_80112E10 != 5)
            func_800F7524(1, 0);
    }
    if (*D_80112E10 != 0x20002) {
        func_800A8680((unsigned long *)D_800BCE54->f10, 0x40);
        setaddr(D_800BCE54->f10, getaddr(OVL2_GS->f8 + 0xC)), setaddr(OVL2_GS->f8 + 0xC, D_800BCE54->f10 + 0xFC);
        func_800F7BE8();
    }
    if ((unsigned)(*(unsigned short *)D_80112E10 - 3) < 3) {
        func_800F8C0C();
        OVL2_GS->f274 = func_800F8FA8(OVL2_GS->f274, OVL2_GS->f8);
    }
    OVL2_GS->f274 = func_800F7EA4(OVL2_GS->f274);
    D_8010ECF8[*(short *)D_80112E10]();
    func_800F7524(0, 0);
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", func_800FB2A0);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", func_800FB330);

int func_800FB4F0(void)
{
    int r;
    int one; /* FAKE(var): the constant 1 is a variable kept in a saved register across the call */

    *(int *)(D_800BCE50 + 0x60) = 0x71;
    r = func_8002C63C(D_800BCE50 + 0x60, 1);
    r = func_80027410(r);
    one = 1;
    OVL2_CX->f44 = one;
    func_8002C82C(D_800BCE50 + 0x60, 1, r, D_8009B904);
    OVL2_GS->f1C8 = one;
    OVL2_GS->f1CC = 0;
    return 1;
}

int func_800FB574(void) {
    return *(int *)(D_800BCE60 + 0x44) == 0;
}

int func_800FB58C(void)
{
    int *p;

    p = (int *)func_80027338(*(int *)(D_800BCE50 + 0x60));
    func_800ECDA8(p[0]);
    if (OVL2_GS->f80 == 0)
        func_800ECDA8(p[2]);
    if (OVL2_GS->f80 == 1)
        func_800ECDA8(p[3]);
    if (OVL2_GS->f80 == 2)
        func_800ECDA8(p[4]);
    if (OVL2_GS->f80 == 3)
        func_800ECDA8(p[5]);
    func_8002D96C(p[1]);
    func_80027538(p[1]);
    if (OVL2_GS->f1C6 == 0)
        func_800DEDF0(2, (1 << (OVL2_GS->f80 + 2)) | 2);
    OVL2_GS->f130 = func_8002DB4C(D_80111700[OVL2_GS->f80]);
    return 1;
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", func_800FB6E8);

int func_800FB7A4(void) {
    int local[2];
    int *a0;
    int *a1;
    int v1;
    int old;

    func_8002CA2C(&local);
    a0 = (int *)D_80112DC4;
    v1 = local[0];
    old = a0[0x74];
    a0[0x74] = v1;
    v1 = v1 - old;
    a0[0x73] = a0[0x73] + v1;
    a1 = (int *)D_800BCE60;
    return a1[0x11] == 0;
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", func_800FB7F4);

int func_800FB948(void)
{
    int r;

    *(int *)(D_800BCE50 + 0x60) = 0x72;
    r = func_8002C63C(D_800BCE50 + 0x60, 1);
    r = func_80027410(r);
    OVL2_GS->f1D0 = r;
    OVL2_CX->f44 = 1;
    func_8002C82C(D_800BCE50 + 0x60, 1, r, D_8009B904);
    return 1;
}

int func_800FB9C4(void)
{
    int t;
    int old;
    int *p;

    func_8002CA2C(&t);
    p = D_80112DC4;
    old = p[0x74];
    p[0x74] = t;
    p[0x73] += t - old;
    if (*(int *)(D_800BCE60 + 0x44) == 0)
    {
        func_8002DDA8(p[0x4C]);
        return 1;
    }
    return 0;
}

int func_800FBA30(void)
{
    int v;
    int a;

    v = func_80027338(*(int *)(D_800BCE50 + 0x60));
    D_80112DC4[6] = v;
    func_8002D96C(*(int *)(v + 0x20));
    func_800ECDA8(*(int *)(D_80112DC4[6] + 0x1C));
    func_80027538(*(int *)(D_80112DC4[6] + 0x1C));
    D_80112DC4[0x2B] = *(int *)(D_80112DC4[6] + 0x14);
    D_80112DC4[0x55] = func_80027410(0x80);
    a = func_80027410(0x10);
    D_80112DC4[0x6F] = a;
    func_800ECD4C(D_80112DC4[6] + 0x10, a);
    D_80112DC4[0x56] = func_80027338(*(int *)(D_80112DC4[6] + 0xC));
    a = func_80027338(*(int *)(D_80112DC4[6] + 8));
    D_80112DC4[0x57] = a;
    func_800DE908(a, 0x1B, 0);
    func_800E38DC(D_80112DC4[6], *(int *)(D_80112DC4[6] + 4));
    func_80101EE4();
    return 1;
}

int func_800FBB74(void)
{
    if (func_800DEE84(1) != 2)
    {
        char *p = D_800BCE60;
        if (!(*(int *)(p + 0x12C) & 0x10))
            return 0;
        if (*(int *)(p + 0x128) & 0x2F)
            return 0;
    }
    func_800DEDF0(2, 0);
    return 2;
}

int func_800FBBE0(void)
{
    func_800DEE08(1, 1, 0, 10);
    return 2;
}

int func_800FBC0C(void)
{
    if (func_800DEE84(1) == 2)
        return 3;
    return 0;
}

int func_800FBC40(void) { return 0; }

int func_800FBC48(void)
{
    char *p;

    ((char *)D_80112DC4)[0x7C] = 0;
    ((char *)D_80112DC4)[0x7D] = 0;
    D_80112DC4[0x9D] = *(int *)((char *)D_80112DC4 + (*(int *)(D_800BCE60 + 4) << 2) + 0x278);
    func_800DE908(func_80027338((int)D_8010ED18), 8, 2);
    func_800DEDF0(2, 0);
    func_800DEE08(1, 1, 0, 0x78);
    if (*(u8 *)(D_800BCE60 + 0x957) == 1) {
        func_800DEDF0(2, 0x40);
        D_80112DC4[0x14] = 0x78;
        p = D_800BCE60;
        *(int *)(p + (*(short *)(p + 0x38C) << 2) + 0xF3C) += *(short *)(p + 0x958);
        *(int *)(p + 0x1034) += *(short *)(p + 0x958);
    }
    if (*(int *)(D_800BCE60 + 0x96C) & 1) {
        func_800DEDF0(2, 0x80);
        D_80112DC4[0x14] = 0x78;
    }
    return 0x4000000;
}

int func_800FBD74(void)
{
    if (OVL2_CX->f96C & 8)
        return 0x4000000;
    if (OVL2_CX->f957 == 0 && !(OVL2_CX->f96C & 1))
        return 0x4000000;
    OVL2_GS->f8 = *(int *)((int)D_80112DC4 + (OVL2_CX->f4 << 2));
    func_800A8680((unsigned long *)OVL2_GS->f8, 0x10);
    setaddr(OVL2_GS->f8, getaddr(OVL2_CX->f8)), setaddr(OVL2_CX->f8, OVL2_GS->f8 + 0x3C);
    OVL2_GS->f274 = *(int *)((int)D_80112DC4 + (OVL2_CX->f4 << 2) + 0x278);
    func_800F3DB4(OVL2_GS->f8);
    func_800F35B8(7);
    func_800F33F8(-1);
    func_800F34C8(1, 1, 1);
    func_800F34B0(1);
    func_800F33D0(0x18, 0xB8, 0xD0);
    if (OVL2_CX->f957 == 1) {
        func_800F33A8(0xCA, 0x9B);
        func_800F4AE0((int)"CONNECTION LOST");
    }
    if (OVL2_CX->f96C & 1) {
        func_800F33A8(0xE9, 0x91);
        func_800F4AE0((int)D_800CD688);
    }
    if (OVL2_CX->f12C & 0x10) {
        if ((OVL2_CX->f128 & 0x2F) == 0)
            return 0x4000000;
    }
    if (OVL2_GS->f50 > 0) {
        OVL2_GS->f50--;
        OVL2_GS->f274 = func_800E2494(OVL2_GS->f274);
        return 0;
    }
    return 0x4000000;
}

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", D_800CD688);

int func_800FBF70(void)
{
    int r;
    int f;

    OVL2_GS->f274 = *(int *)((int)D_80112DC4 + (OVL2_CX->f4 << 2) + 0x278);
    OVL2_CX->f957 = 0;
    f = OVL2_CX->f96C;
    OVL2_CX->f96C = f & ~1;
    if (OVL2_GS->f1C6 != 0) {
        OVL2_GS->f88 = 0;
        OVL2_GS->f8A = 0;
        return 0x4000000;
    }
    if (f & 8) return 0x4000000;
    if (OVL2_CX->f95F == 1) return 0x4000000;
    if (OVL2_CX->f95E != 0) return 0x4000000;
    if (OVL2_CX->f38C == 0x3B) return 0x4000000;
    r = D_80111730[OVL2_GS->f7D]();
    OVL2_GS->f8 = *(int *)((int)D_80112DC4 + (OVL2_CX->f4 << 2));
    func_800A8680((unsigned long *)OVL2_GS->f8, 0x10);
    setaddr(OVL2_GS->f8, getaddr(OVL2_CX->f8)), setaddr(OVL2_CX->f8, OVL2_GS->f8 + 0x3C);
    OVL2_GS->f274 = func_800FB330(OVL2_GS->f274);
    OVL2_GS->f274 = func_800E2494(OVL2_GS->f274);
    if (r == 0) return 0;
    if (r == 1) {
        OVL2_GS->f7D++;
        return 0;
    }
    if (r == 2) {
        OVL2_GS->f88 = 0;
        OVL2_GS->f8A = 0;
        OVL2_GS->f1C6 = 1;
        return 0x4000000;
    }
    return 0;
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", func_800FC148);

void func_800FC37C(void)
{
    SVECTOR v;
    SVECTOR r;
    MATRIX m;
    short *a;
    short *b;
    int *c;
    char *p;

    v.vz = 0x1000;
    p = (char *)D_800BCE54;
    v.vx = 0;
    v.vy = 0;
    a = (short *)(p + 0x8C);
    b = (short *)(p + 0x6C);
    a[0] = 0x800;
    a[3] = 0x800;
    a[6] = 0x800;
    a[1] = 0;
    a[4] = 0;
    a[7] = 0;
    a[2] = 0;
    a[5] = 0;
    a[8] = 0;
    c = (int *)(p + 0xAC);
    b[0] = 0;
    b[1] = 0;
    b[2] = 0;
    b[3] = 0;
    b[4] = 0;
    b[5] = 0;
    b[6] = 0;
    b[7] = 0;
    b[8] = 0;
    c[0] = 0x54;
    c[1] = 0x54;
    c[2] = 0x54;
    r.vx = 0;
    r.vy = 0;
    r.vz = 0;
    func_800A7718(&r, &m);
    func_800A6E78(&m, &v, (SVECTOR *)b);
    r.vx = 0;
    r.vy = 0;
    r.vz = 0;
    func_800A7718(&r, &m);
    func_800A6E78(&m, &v, (SVECTOR *)(p + 0x72));
}

void func_800FC488(void)
{
    int buf[2];
    Ovl2Cam *p;

    func_800ADD18(buf, 0, 8);
    D_800BCE54->f28 = (Ovl2Cam_28 *)((char *)D_800BCE54 + 0xB8);
    func_80077880(D_800BCE54->f28, 200, 8000, 0x6D60, buf);
    func_800FC37C();
    p = D_800BCE54;
    p->f28->f4 = 0;
    p->f28->f8 = 0xFFE00000;
    p->f28->fC = 0;
    p->f28->f14.vx = -0x1000;
    p->f28->f14.vy = 0;
    p->f28->f14.vz = 0;
    p->f2C.t[2] = 0;
    p->f2C.t[1] = 0;
    p->f2C.t[0] = 0;
    p->f4C.t[2] = 0;
    p->f4C.t[1] = 0;
    p->f4C.t[0] = 0;
    func_80030778(&p->f28->f14, &p->f2C);
    func_800A7448(&D_800BCE54->f2C, &D_800BCE54->f4C);
    func_80102120(&D_800BCE54->f4C);
    func_800A7118(0, 0);
    func_800A7138(D_800BCE54->f28->f24);
}

void func_800FC5A8(void) {
    func_800AC898(0);
    func_800ACB34(func_800FCB44);
    func_800AD2A8((int)D_80112E18 + 0x50);
    D_80112E18->f4 = 0;
    D_80112E18->f3 = 1;
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", func_800FC600);

void func_800FC750(void)
{
    D_80112E18->f4 = 1;
}

char *func_800FC764(int a0, int a1, char *buf, unsigned a3, unsigned arg4,
                    unsigned arg5, int arg6, int arg7, int arg8, int arg9)
{
    LocalS_800FC764 s;
    int i;

    D_80112E18 = (Unk80112E18 *)buf;
    buf = buf + 0x1106C;
    a3 = ((a3 + 3) >> 2) << 2;
    s.fC = buf;
    buf = buf + a3;
    s.f4 = a0;
    s.f8 = a3;
    s.f10 = buf;
    arg4 = (arg4 + 3) >> 2;
    arg5 = (arg5 + 3) >> 2;
    buf = buf + arg4 * 4;
    s.f14 = buf;
    buf = buf + arg4 * 4;
    for (i = 0; i < 10; i++) {
        s.f18[i] = buf;
        buf = buf + arg5 * 4;
    }
    s.s50 = arg6;
    s.s52 = arg7;
    s.s54 = arg8;
    s.s56 = arg9;
    s.f0 = a1;
    func_800FC600(&s);
    func_800FC5A8();
    func_8002C6A8(0, 0);
    return buf;
}

void func_800FC854(void)
{
    int base = (int)D_80112E18 + 0x10000;

    func_8002C928(*(int *)(base + 0x1058), *(int *)(base + 0x1060),
                  *(int *)(base + 0x105C), 0x1000, func_800FC750);
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", func_800FC89C);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800F5CA4", func_800FC970);

int func_800FCA70(Unk80112E18 *a0, int a1)
{
    volatile int cnt;
    volatile int t;
    int r;

    cnt = 0x40000;
    if (a1 != 0) {
        r = a0->f3;
    } else {
        while ((r = a0->f3) == 0) {
            t = D_80112E18->f4;
            cnt = cnt - 1;
            if (cnt <= 0 || t != 0) {
                a0->f3 = 1;
                a0->f2 = (a0->f2 == 0);
                a0->f48 = a0->f38[a0->f2].a;
                a0->f4A = a0->f38[a0->f2].b;
            }
        }
    }
    return r;
}

void func_800FCB44(void)
{
    func_800A8440((int)&D_80112E18->f48, D_80112E18->f10[D_80112E18->f1]);
    if (D_80112E18->f1 < 9)
        D_80112E18->f1 = D_80112E18->f1 + 1;
    else
        D_80112E18->f1 = 0;
    D_80112E18->f48 = D_80112E18->f48 + D_80112E18->f4C;
    if ((short)D_80112E18->f48 <
        D_80112E18->f38[D_80112E18->f2].a + D_80112E18->f38[D_80112E18->f2].c) {
        func_800ACA6C(D_80112E18->f10[D_80112E18->f1],
                      *(short *)((char *)D_80112E18 + 0x11056));
    } else {
        D_80112E18->f3 = 1;
        D_80112E18->f2 = D_80112E18->f2 ^ 1;
        D_80112E18->f48 = D_80112E18->f38[D_80112E18->f2].a;
        D_80112E18->f4A = D_80112E18->f38[D_80112E18->f2].b;
    }
}

int func_800FCC7C(Unk80112E18 *p)
{
    int t;
    int v;
    int a;

    if (OVL2_GS->f118 == 1) {
        if (func_8002B9EC(&t, &D_80112E14) != 0)
            return 0;
        OVL2_GS->f118 = 0;
        if (D_80112E14->f6 == 0)
            p->f4 = 1;
        p->f11054 = D_80112E14->f6;
        a = D_80112E14->fA;
        if (p->f11052 != a) {
            p->f11052 = a;
            p->f11056 = (a * p->f4C) >> 1;
            p->f4E = a;
            p->f38[1].d = a;
            p->f38[0].d = a;
        }
        if (p->f11050 != D_80112E14->f8) {
            v = D_80112E14->f8;
            p->f11050 = v;
            if (p->f5)
                v = v * 3 >> 1;
            p->f38[1].c = v;
            p->f38[0].c = v;
        }
        p->f0 ^= 1;
        func_800ACF28(func_800AD398(t) / 4 + 1);
        if (func_800ACF58(t, p->f8[p->f0], p->f50) == 1)
            return 0;
        OVL2_GS->f118 = 1;
        func_8002BBE0(D_80112E14);
        return 1;
    }
    if (OVL2_GS->f118 != 0)
        return 1;
    if (func_800ACF58(0, 0, p->f50) != 1) {
        OVL2_GS->f118 = 1;
        func_8002BBE0(D_80112E14);
        return 1;
    }
    return 0;
}

void func_800FCE40(void)
{
    struct { short f0, f1, f2, f3; } s;
    int a, b, c, d;
    int v;
    int *f = (int *)D_800BCE60;
    int m = 0x10000000;
    char *p = D_800BCE48;
    *f |= m;
    *(int *)(p + 0x14) = 0;

    D_800BD044 = (Ovl2Unk800BD044 *)func_80027410(0x44);
    D_800BD044->f4 = (int *)func_80027410(0x400);
    D_800BD044->f8 = (int *)func_80027410(0x400);
    a = 0x340;
    b = 0x100;
    c = 0x180;
    d = 0xC0;
    D_800BD044->f0 = 0;
    D_800BD044->f24 = a;
    D_800BD044->f26 = b;
    D_800BD044->f28 = a;
    D_800BD044->f2A = c;
    D_800BD044->f2C = d;
    D_800BD044->f2E = 0x80;
    D_800BD044->f30 = 0;
    D_800BD044->f32 = 0;
    v = D_80112DC4[0x4B];
    if (v)
        D_800BD044->f34 = v;
    D_800BD044->f38 = 0;
    D_800BD044->f3C = 0;
    D_800BD044->f40 = 0x78;
    s.f0 = a;
    s.f1 = b;
    s.f2 = d;
    s.f3 = 0x80;
    func_800A8318(&s, 0, 0, 0);
    s.f0 = a;
    s.f1 = c;
    func_800A8318(&s, 0, 0, 0);
    D_80112DC4[0x45] = 0x8000;
    D_80112DC4[0x46] = 1;
}

void func_800FCF80(void) {
    struct { short f0; short f1; short f2; short f3; } s;
    int mask;

    mask = 0xEFFFFFFF;
    *(int *)D_800BCE60 = *(int *)D_800BCE60 & mask;
    s.f0 = 0x340;
    s.f1 = 0x100;
    s.f2 = 0xC0;
    s.f3 = 0x80;
    func_800A8318(&s, 0, 0, 0);
    s.f0 = 0x340;
    s.f1 = 0x180;
    func_800A8318(&s, 0, 0, 0);
    D_80112DC4[0x4A] = 1;
    func_80027538((int)D_80112E18);
}
