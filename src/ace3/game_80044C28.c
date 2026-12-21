#include "common.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

/* Used by this file alone; defined in another. */

void func_8006EC70(s32 y, s32 *out0, s32 *ground, s32 *out2);

/* The altitude limits of an aircraft type: cruise, ceiling, floor and the fastest climb. */
typedef struct {
    char pad0[4];
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} Unk80044C28;

s32 func_80044C28(s32 idx)
{
    s32 sp10;
    s32 ground;
    s32 sp18;
    Unk800BCE4C *o = D_800BCE5C[idx];
    Unk800BCEC0 *a = &D_800BCEC0[idx];
    Unk80044C28 *lim = (Unk80044C28 *)D_800BCEF8[idx].f14;
    s32 rate;
    s32 step;
    s32 lo;
    s32 hi;
    s32 tgt;
    s32 n;
    s32 d;

    if (D_800C6ED0[idx] == 0) {
        return 1;
    }
    rate = lim->f10;
    step = D_800BCEF8[idx].f18->f1 + 1;
    func_8006EC70(o->f8.vy, &sp10, &ground, &sp18);
    lo = lim->fC;
    tgt = lim->f4;
    hi = lim->f8;
    switch (a->f61) {
    case 0:
        tgt = lim->f4;
        break;
    case 1:
        tgt = lim->f8;
        break;
    case 2:
        tgt = lim->fC;
        break;
    case 3:
        tgt = ground;
        break;
    case 4: {
        Unk800BCE4C *t;

        n = a->f3F;
        t = D_800BCE5C[n];
        if (n == 0 || a->f60 == 0) {
            if (a->f8C.vz >= 0) {
                tgt = ground + a->f88 * 8;
            } else {
                tgt = ground;
            }
        } else if (o->f0 & 0x40) {
            if (a->f8C.vz >= 0) {
                tgt = t->f20.vz + a->f88 * 8;
            } else {
                tgt = lim->f4;
            }
        } else {
            tgt = lim->f4;
        }
        break;
    }
    case 5: {
        Unk800BCE4C *t;

        rate = 0x100;
        step = 8;
        n = a->f3F;
        t = D_800BCE5C[n];
        if (n == 0) {
            tgt = ground;
        } else {
            tgt = t->f20.vz;
        }
        if (a->f8C.vz < 0) {
            d = -a->f88;
        } else {
            d = a->f88;
        }
        if (a->f88 > 0x4000) {
            d <<= 3;
        }
        tgt += d;
        break;
    }
    case 6: {
        Unk800BCE4C *t;

        t = D_800BCE5C[a->f3F];
        if (a->f8C.vz < 0) {
            tgt = lim->f4;
        } else {
            s32 gap = a->f88;

            tgt = t->f20.vz + gap;
        }
        break;
    }
    case 7: {
        Unk800BCE4C *t;

        n = a->f3F;
        t = D_800BCE5C[n];
        if (n == 0) {
            tgt = ground;
        } else {
            tgt = t->f20.vz;
        }
        if (a->f8C.vz < 0) {
            d = -a->f88;
        } else {
            d = a->f88;
        }
        if (a->f88 > 0x4000) {
            d <<= 3;
        }
        tgt += d;
        break;
    }
    case 8:
        rate = 0x100;
        step = 8;
        tgt = ground - (ground >> 3);
        break;
    case 9:
        return 0;
    case 10:
        tgt = lo;
        lo = 0;
        rate = 0x100;
        step = 8;
        break;
    }
    if (hi < tgt) {
        tgt = hi;
    } else if (tgt < lo) {
        tgt = lo;
    }
    tgt -= o->f20.vz;
    if (a->f14 < tgt) {
        a->f14 += step;
    } else if (tgt < a->f14) {
        a->f14 -= step;
    }
    if (rate < a->f14) {
        a->f14 = rate;
    } else if (a->f14 < -rate) {
        a->f14 = -rate;
    }
    o->f54 |= 0x200000;
    o->f20.vz += a->f14;
    if (hi < o->f20.vz) {
        o->f20.vz = hi;
    } else if (o->f20.vz < lo) {
        o->f20.vz = lo;
    }
    return 0;
}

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
    return abs(angleAtan2(r, p[2]));
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_80045148);

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(Unk800BCE4C, f8) == 8, "object position");
_Static_assert(__builtin_offsetof(Unk800BCE4C, f18) == 24, "object angles");
#endif
s32 transformLocalPoint(Unk80071770 *pose, VECTOR *local, VECTOR *out)
{
    MATRIX m;

    func_80030778(&pose->f10, &m);
    ApplyMatrixLV(&m, local, out);

    out->vx += pose->f0.vx;
    out->vy += pose->f0.vy;
    out->vz += pose->f0.vz;

    return 0;
}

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
        c = &objectCountdowns[i];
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
            objectCountdowns[i] = 0;
            D_800C6FD0[i] &= ~4;
            *p &= ~0x4000;
        }
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_80045A40);


void func_80045FF0(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        objectLinks[i].a = 0;
        objectLinks[i].d = 0xFF;
        objectLinks[i].c = 0xFF;
        objectLinks[i].b = 0xFF;
    }
    objectLinks[0].a = 0xFF;
}

void func_80046030(void)
{
    s32 i;

    for (i = 2; i < 0x40; i++) {
        if (objectLinks[i].a == 0) {
            if (D_800C6FD0[i] & 1) {
                objectLinks[i].a = 0xFF;
            }
        } else {
            if (~D_800C6FD0[i] & 1) {
                func_8004651C(i);
            }
        }
    }

    if (objectLinks[0].b != 0xFF) {
        if (objectLinks[0].b == objectLinks[0].c) {
            func_800464B0(objectLinks[0].c);
        }
        if (objectLinks[0].b == objectLinks[0].d) {
            func_800464B0(objectLinks[0].d);
        }
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_80046124);

int attachObjectLink(s32 child, s32 parent)
{
    Unk800C6D80 *p;

    if (parent != 0xFF) {
        if (parent == 0 && objectLinks[0].b == child) {
            return 0xFF;
        }
        {
            Unk800C6D80 *base = objectLinks;
            p = base + parent;
        }
        if (p->c == 0xFF) {
            p->c = child;
        } else if (p->d == 0xFF) {
            if (D_800BCE60->difficulty == 0 && parent == 0) {
                return 0xFF;
            }
            objectLinks[parent].d = child;
        } else {
            if (child != 0) {
                return 0xFF;
            }
            func_800464B0(p->d);
            p->d = 0;
        }
        objectLinks[child].b = parent;
    }
    return parent;
}

u8 func_800464B0(s32 a0)
{
    Unk800C6D80 *q;
    int b;

    if (a0 == 0xFF) {
        return 0xFF;
    }
    b = objectLinks[a0].b;
    objectLinks[a0].b = 0xFF;
    if (b == 0xFF) {
        return 0xFF;
    }
    q = &objectLinks[b];
    if (q->c == a0) {
        q->c = 0xFF;
    } else if (q->d == a0) {
        q->d = 0xFF;
    }
    return 0xFF;
}

int func_8004651C(int a0)
{
    Unk800C6D80 *base = objectLinks;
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
            sampleDebriefPath();
        }
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_80046600);

int func_80046928(int);
void func_8004BA0C(void);
void func_8004BE34(void);

void updateObjectSteps(void)
{
    int i;

    for (i = 2; i < 32; i++) {
        u32 v = D_800BCE5C[i]->f0;
        Unk800BCEC0 *p = &D_800BCEC0[i];
        if ((~v & 0xC000) == 0) {
            u8 c = p->f1C;
            if (c == 0xFF && func_80046928(i) == 0) {
                p->f3D = c;
                p->f3C = c;
                p->f63 = c;
                p->f62 = c;
            }
        }
    }
    if (D_800BCE54->f4 & 0xE)
        func_8004BA0C();
    func_8004BE34();
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_80046928);
