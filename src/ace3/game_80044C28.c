#include "common.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

/* Used by this file alone; defined in another. */
extern unsigned char D_800C70D0[];

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_80044C28);

void func_80044F94(void *a, void *b, VECTOR *c)
{
    MATRIX m;
    VECTOR v;

    func_800308F0((SVECTOR *)((char *)a + 0x10), &m);
    v.vx = (((VECTOR *)b)->vx - ((VECTOR *)a)->vx) >> 12;
    v.vy = (((VECTOR *)b)->vy - ((VECTOR *)a)->vy) >> 12;
    v.vz = (((VECTOR *)b)->vz - ((VECTOR *)a)->vz) >> 12;
    ApplyMatrixLV(&m, &v, c);
}

void func_80045024(SVECTOR *a, MATRIX *m, SVECTOR *b, VECTOR *out)
{
    VECTOR v;

    v.vx = (((int *)b)[0] - ((int *)a)[0]) >> 12;
    v.vy = (((int *)b)[1] - ((int *)a)[1]) >> 12;
    v.vz = (((int *)b)[2] - ((int *)a)[2]) >> 12;
    ApplyMatrixLV(m, &v, out);
}

int func_80045090(int *p) {
    int x, y, s, shift, r;

    x = p[0];
    y = p[1];
    s = abs(x) + abs(y);
    if (s <= 0x57FFF) {
        if (s <= 0xAFFF) {
            shift = 0;
        } else {
            shift = 3;
        }
        r = SquareRoot0((x >> shift) * (x >> shift) + (y >> shift) * (y >> shift)) << shift;
    } else {
        r = 0x100000;
    }
    return abs(func_80030D54(r, p[2]));
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_80045148);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_800451AC);

void func_80045240(void)
{
    func_80045278();
    func_8004C5B8();
    func_800455B8();
    func_80045768();
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_80045278);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_800455B8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_80045768);

void func_80045898(void)
{
    func_800458D0();
    func_80045A40();
    func_8004C3C4();
    func_80046030();
}

void func_800458D0(void) {
    int i;
    int *p;
    int *q;
    unsigned char *c;

    for (i = 2; i < 0x40; i++) {
        p = (int *)(D_800BCE5C[i]);
        q = &D_800C6FD0[i];
        if ((~*q) & 4)
            continue;
        c = &D_800C70D0[i];
        if (*c != 0) {
            *c = *c - 1;
            if (*c != 0)
                continue;
        }
        *q = *q & ~4;
        *p = *p & ~0x4000;
    }
}

void func_8004596C(void)
{
    int i;
    int *p;

    for (i = 2; i < 0x20; i++) {
        if (D_800C6FD0[i] & 2)
            func_80038320(i);
    }
    for (i = 2; i < 0x40; i++) {
        p = (int *)(D_800BCE5C[i]);
        if (D_800C6FD0[i] & 4) {
            D_800C70D0[i] = 0;
            D_800C6FD0[i] &= ~4;
            *p &= ~0x4000;
        }
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_80045A40);

typedef struct { u8 a, b, c, d; } Unk800C6D80;
extern Unk800C6D80 D_800C6D80[];

void func_80045FF0(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        D_800C6D80[i].a = 0;
        D_800C6D80[i].d = 0xFF;
        D_800C6D80[i].c = 0xFF;
        D_800C6D80[i].b = 0xFF;
    }
    D_800C6D80[0].a = 0xFF;
}

void func_80046030(void)
{
    s32 i;

    for (i = 2; i < 0x40; i++) {
        if (D_800C6D80[i].a == 0) {
            if (D_800C6FD0[i] & 1) {
                D_800C6D80[i].a = 0xFF;
            }
        } else {
            if (~D_800C6FD0[i] & 1) {
                func_8004651C(i);
            }
        }
    }

    if (D_800C6D80[0].b != 0xFF) {
        if (D_800C6D80[0].b == D_800C6D80[0].c) {
            func_800464B0(D_800C6D80[0].c);
        }
        if (D_800C6D80[0].b == D_800C6D80[0].d) {
            func_800464B0(D_800C6D80[0].d);
        }
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_80046124);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_800463B8);

u8 func_800464B0(s32 a0)
{
    Unk800C6D80 *q;
    int b;

    if (a0 == 0xFF) {
        return 0xFF;
    }
    b = D_800C6D80[a0].b;
    D_800C6D80[a0].b = 0xFF;
    if (b == 0xFF) {
        return 0xFF;
    }
    q = &D_800C6D80[b];
    if (q->c == a0) {
        q->c = 0xFF;
    } else if (q->d == a0) {
        q->d = 0xFF;
    }
    return 0xFF;
}

int func_8004651C(int a0)
{
    Unk800C6D80 *base = D_800C6D80;
    Unk800C6D80 *p = base + a0;
    int index;

    index = p->c;
    p->a = 0;
    p->c = 0xFF;
    if (index != 0xFF)
        base[index].b = 0xFF;

    index = p->d;
    p->d = 0xFF;
    if (index != 0xFF)
        base[index].b = 0xFF;

    func_800464B0(a0);
    return 0xFF;
}

void func_8004658C(void) {
    void *a0;

    func_8004BED4();
    func_80045240();
    a0 = D_800BCE54;
    if (*(int *)((char *)a0 + 4) & 4) {
        if (*(short *)((char *)D_800BCE60 + 0x38C) != 9 ||
            *(int *)((char *)a0 + 8) <= 0) {
            func_80048658();
        }
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_80046600);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_80046854);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_80046928);
