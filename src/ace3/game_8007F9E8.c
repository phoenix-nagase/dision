#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

/* Used by this file alone; defined in another. */
extern char D_80024804[];
Unk800BCF90 *D_800BCF90;
extern char D_8002479C[];
Unk800BCEB0 *D_800BCEB0;
extern Unk800BD098 *D_800BD098;
extern char D_80024874[];

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_8007F9E8", D_8002479C);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_8007F9E8", D_800247AC);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_8007F9E8", D_80024804);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8007F9E8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8007FB24);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8007FCA0);

Unk800BCF90_33C0 *func_8007FDB4(s32 *p, int n, int stride)
{
    char *end;
    int i;
    int bit;
    s32 w;

    end = (char *)(p + n);
    for (i = 0; i < n; i++) {
        w = *p;
        if (w != -1) {
            bit = 1;
            while (w & bit) {
                bit <<= 1;
                end += stride * 4;
            }
            *p = w | bit;
            return (Unk800BCF90_33C0 *)end;
        }
        p++;
        end += stride * 128;
    }
    return 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8007FE28);

void func_800800E0(void *a0, int a1)
{
    int *p = func_8007ECE8(0, a0);
    int v = (p[2] & 0xFFFFF00F) | ((a1 & 0xFF) << 4);
    p[2] = v;
    func_8007FE28(a0, a1, v);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80080140);

void func_800804B8(int x, int a1, int a2)
{
    int *p;

    a1 &= 0xF;
    p = func_8007ECE8(1, (void *)x);
    p[2] = (((p[2] & ~0xFF0) | ((a2 & 0xFF) << 4)) & ~0xF) | a1;
    func_80080140(x, a1, a2);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80080534);

void func_8008074C(void *a, void *b, int c)
{
    void *p;

    p = func_8007ED9C(0, a, b);
    *(char *)((char *)p + 2) = c;
    func_80080534(a, b);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_800807A4);

void func_800809F0(void *a0, void *a1, void *a2, int a3)
{
    S_800809F0 *p;
    int r;

    r = func_80089E48(a2);
    p = (S_800809F0 *)func_8007EEAC(0, a0, a1);
    p->b2 = a3;
    p->x = r;
    p->y = r >> 16;
    func_800807A4(a0, a1, r);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80080A94);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80080C08);

void func_80080EB4(int *arg, int sel)
{
    void (*tbl[2])() = { func_80080A94, func_80080C08 };
    tbl[sel & 1](arg[0], arg[1], arg[2]);
}

void func_80080F10(int a0, int a1)
{
    int *p;
    int t;

    p = func_8007ECE8(5, (void *)a0);
    t = (p[2] & ~0xFF0) | ((a1 & 0xFF) << 4);
    p[2] = t;
    ((void (*)(int, int, int))func_80080EB4)(a0, a1, t); /* PROTO: the definition takes two arguments */
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80080F70);

void func_80081298(void *a0, void *a1, int a2)
{
    int flag;
    void *p;

    flag = a2;
    if (D_800BCE54->f0 & 0x100)
        flag = 1;

    p = func_8007ED9C(1, a0, a1);
    *(u8 *)((char *)p + 2) = flag;
    func_80080F70(a0, a1, flag);
}

s32 func_8008130C(VECTOR *p, s32 b)
{
    int *v;
    unsigned int a2;

    v = func_8007ECE8(4, p);
    a2 = v[2] & ~0xFF0;
    a2 |= (b & 0xFF) << 4;
    v[2] = a2;
    func_80089BB4(p, b, a2);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008136C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008158C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80081760);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80081994);

void func_80081BC8(int a0, int a1, unsigned int a2)
{
    Fns_80081BC8 fns;

    *(Fns_80081BC8 *)&fns = *(Fns_80081BC8 *)D_8002479C;

    if (a2 < 4)
        fns.f[a2](a0, a1);
}

void func_80081C30(void *a0, void *a1, u32 a2, u32 a3)
{
    u8 *p;

    if (a3 < 2) {
        if (D_800BCE54->f0 & 0x100) {
            a3 = 1;
            a2 = 0;
        }
    }

    switch (a3) {
    case 0:
        if (a2 & 3) return;
        break;
    case 1:
        if (a2 & 1) return;
        break;
    case 2:
        if (a2 & 3) return;
        if (rand() & 1) return;
        break;
    case 3:
        if (a2 & 1) return;
        if ((rand() & 3) == 0) return;
        break;
    }

    p = func_8007ED9C(2, a0, a1);
    p[2] = a3;
    func_80081BC8((int)a0, (int)a1, a3);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80081D4C);

void func_80081F94(void *a0, void *a1)
{
    void *s0 = a0;
    void *s1 = a1;

    func_8007ED9C(3, s0, s1);
    func_80081D4C(s0, s1);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80081FDC);

extern void func_800829BC(void *, void *, int);
extern void func_80081FDC(void *, void *, int);

void func_800821EC(void *a0, void *a1, int a2)
{
    int *p;
    int t;

    if (D_800BCE54->f0 & 0x100) {
        func_800829BC(a0, a1, 9);
        func_80081C30(a0, a1, 0, 1);
        return;
    }
    if (a2 & 1)
        return;
    p = func_8007ED9C(4, a0, a1);
    t = (*p & 0xFFFF01FF) | ((a2 & 0x7F) << 9);
    *p = t;
    func_80081FDC(a0, a1, a2);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_800822A4);

void func_80082504(void *a0, void *a1, int mode, void *a3)
{
    if (!(mode & 1)) {
        u32 *p = func_8007ED9C(5, a0, a1);
        u32 w;

        *(u8 *)((char *)p + 2) = mode;
        w = (*p & 0xFFFF01FF) | (((u32)a3 & 0x7F) << 9);
        *p = w;
        func_800822A4(a0, a1, a3, w);
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80082594);

void func_8008276C(void *arg0, void *arg1)
{
    int *p;

    if (D_800BCE54->f0 & 0x100)
        return;

    p = func_8007ECE8(2, arg0);
    p[1] = (p[1] & ~0xF00) | (((int)arg1 & 0xF) << 8);
    func_80082594(arg0, arg1);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_800827E0);

void func_800829BC(void *a0, void *a1, int a2)
{
    void *p;

    if (a2 == 1) {
        if (*(short *)((char *)D_800BCE60 + 0x38C) != 0x2A) {
            a2 = 10;
        }
    }

    p = func_8007ED9C(6, a0, a1);
    *(char *)((char *)p + 2) = a2;
    func_800827E0(a0, a1, a2);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80082A3C);

void func_80082B54(int *a0, int a1, int a2)
{
    char *p;

    p = func_8007ED9C(7, a0, (void *)a1);
    p[2] = a2;
    func_80082A3C(a0, a1);
}

void func_80082BAC(int *a, int unused, int *b, int arg)
{
    int v[3];
    int x0, y0, x1, x2;

    x0 = a[0];
    y0 = b[0];
    x1 = a[1];
    x2 = a[2];
    v[0] = x0 + ((y0 - x0) >> 2);
    v[1] = x1 + ((b[1] - x1) >> 2);
    v[2] = x2 + ((b[2] - x2) >> 2);

    func_80082B54(v, unused, arg);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80082C1C);

void func_80082D38(void *a0, void *a1)
{
    func_8007ED9C(8, a0, a1);
    func_80082C1C(a0, a1);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80082D80);

void func_80082E80(VECTOR *a, VECTOR *b, s32 c)
{
    s32 h;
    s32 d;
    s32 w;
    VECTOR v;
    int *r;

    if (D_800BCE54->f0 & 0x100)
        return;
    h = ((a->vy - c) >> 12) + 0x400;
    if (h < 0)
        return;
    if ((D_800BD098->f38 & 0xF) != 1)
        return;
    d = func_80083F40(b->vx >> 4, b->vy >> 4, b->vz >> 4) << 4;
    if (d > 0x88BF) {
        h = (h - (h >> 2)) + ((d - 0x2ABC2) >> 9);
        if (h < 0)
            return;
        if (h < 0x400) {
            h = (0x1000 - rcos(h)) >> 4;
        }
        if (h < 0x50)
            return;
        if (h >= 0x100)
            h = 0xFF;
        v.vx = a->vx - (b->vx << 1);
        v.vy = c;
        v.vz = a->vz - (b->vz << 1);
        r = func_8007ECE8(3, &v);
        w = (r[2] & 0xFFFFF00F) | ((h & 0xFF) << 4);
        r[2] = w;
        func_80082D80(&v, h);
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80082FF0);

void func_80083054(void *a0, void *a1, int a2, int a3)
{
    Unk800BCF90_3968 *p;
    int t0, t1, t2;

    p = func_80082FF0();
    if (p != 0) {
        p->f0 = a2;
        p->f2 = a3;

        t0 = ((int *)a0)[0];
        t1 = ((int *)a0)[1];
        t2 = ((int *)a0)[2];
        p->f4 = t0;
        p->f8 = t1;
        p->fC = t2;

        t0 = ((int *)a1)[0];
        t1 = ((int *)a1)[1];
        t2 = ((int *)a1)[2];
        p->f10 = t0;
        p->f14 = t1;
        p->f18 = t2;
    }
}

void func_800830DC(int *a0, int *a1, int a2, int a3)
{
    struct { int x, y, z; } local;
    int d0, d1, d2, mode;
    int *r;

    d0 = a1[0] - a0[0];
    d1 = a1[1] - a0[1];
    d2 = a1[2] - a0[2];

    if ((unsigned)(d0 + 0x800000) > 0x1000000 || d1 > 0x800000 || d1 < -0x800000
        || d2 > 0x800000 || d2 < -0x800000) {
        d0 >>= 4;
        d1 >>= 4;
        d2 >>= 4;
        mode = 4;
    } else {
        mode = 0;
    }

    local.z = d2;
    local.y = d1;
    local.x = d0;

    r = func_8007EEAC(1, a0, &local);

    *((char *)r + 2) = a3;
    r[4] = (((r[4] & ~0xFFF) | mode) & 0xFF000FFF) | ((a2 & 0xFFF) << 12);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_800831D0);

void func_800833C8(s32 *a0, s32 *a1)
{
    Unk800928F4 *s;
    s32 x, z, y, hx, hz;
    VECTOR v;

    s = (Unk800928F4 *)&D_800BCF90->f3B28;
    s->f0 = 1;
    s->f6 = 0;
    x = a1[0];
    y = a1[1];
    z = a1[2];
    x = a0[0] + x * 8;
    y = a0[1] + y * 8;
    hx = x >> 8;
    z = a0[2] + z * 8;
    s->f8 = x;
    s->fC = y;
    *(s32 *)s->f14 = x - hx;
    *(s32 *)(s->f14 + 4) = y - 0x2710000;
    hz = z >> 8;
    *(s32 *)(s->f14 + 8) = z - hz;
    *(s32 *)s->f20 = x + hx;
    *(s32 *)(s->f20 + 4) = y + 0x2710000;
    s->f10 = z;
    *(s32 *)(s->f20 + 8) = z + hz;
    if (func_8009A800((VECTOR *)s->f14, (VECTOR *)s->f20, &v, 0x1F800000) <= 0x7FFFFFFE) {
        *(s32 *)s->f20 = v.vx;
        *(s32 *)(s->f20 + 4) = v.vy;
        *(s32 *)(s->f20 + 8) = v.vz;
    }
    *(s32 *)s->f14 = x - (hx << 3);
    *(s32 *)(s->f14 + 4) = y - 0x13880000;
    *(s32 *)(s->f14 + 8) = z - (hz << 3);
}

void func_8008350C(void *a0, void *a1)
{
    func_8007ED9C(9, a0, a1);
    func_800833C8(a0, a1);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80083554);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80083764);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80083844);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80083A40);

void func_80083C3C(int a0, int a1, unsigned int a2)
{
    Unk80083C3C t;

    t = *(Unk80083C3C *)D_80024804;
    if (a2 < 4) {
        t.f[a2](a0, a1);
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80083CA4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80083D88);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80083DFC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80083F40);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80083FE0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80084318);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80084474);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80084560);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_800846CC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_800847A8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008488C);

void func_80084978(int *base, int n)
{
    int v1;
    int a3;
    int t0;
    int *p;

    v1 = (int)(((unsigned)base << 8) >> 8);
    a3 = 0;
    t0 = 1;
    if (t0 < n) {
        p = base + 1;
        do {
            if (*p == v1) {
                a3 += 4;
            } else {
                if (a3 >= 5) {
                    p[-1] = v1 - a3;
                }
                a3 = 0;
            }
            p++;
            t0++;
            v1 += 4;
        } while (t0 < n);
    }
    if (a3 != 0) {
        base[t0 - 1] = v1 - a3;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_800849EC);

void func_80084A6C(void)
{
    s16 a0;
    u16 a1;

    func_80084B84(D_800BCF90 = func_80027410(0x3B54));
    func_8008B178((char *)D_800BCF90 + 0x5C8);
    func_800900A4((char *)D_800BCF90 + 0x3948);
    func_800849EC();

    if ((*(u32 *)((char *)D_800BCE60 + 0x96C) & 0x10) == 0)
        return;

    a0 = *(s16 *)((char *)D_800BCE60 + 0x38C);
    a1 = *(u16 *)((char *)D_800BCE60 + 0x5E);

    if (a0 == 0xD || a0 == 0x2A || a0 == 0x38)
        return;

    if ((a1 & 0x1008) == 0x1008) {
        if (a0 != 0x20 && a0 != 0x2F && a0 != 0x35 && a0 != 0x37) {
            *(u8 *)((char *)D_800BCE60 + 0x3AA) = 7;
            *(u8 *)((char *)D_800BCE60 + 0x3AB) = 7;
            return;
        }
    }

    if ((a1 & 0x4008) == 0x4008) {
        *(u8 *)((char *)D_800BCE60 + 0x3AA) = 0xA;
        *(u8 *)((char *)D_800BCE60 + 0x3AB) = 0xA;
        return;
    }

    if ((a1 & 0x8008) == 0x8008) {
        *(u8 *)((char *)D_800BCE60 + 0x3AA) = 5;
        *(u8 *)((char *)D_800BCE60 + 0x3AB) = 5;
        return;
    }

    if ((a1 & 0x2008) == 0x2008) {
        *(u8 *)((char *)D_800BCE60 + 0x3AB) = 9;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80084B84);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80084D04);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80084E6C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80084F6C);

void func_800850D8(void)
{
    Unk800BCE4C *e;

    if (D_800BCE54->f0 & 2) {
        e = *D_800BCE5C;
        func_80082E80(&e->f8, (VECTOR *)&e->f38, -D_800BCEB0->f4);
        if ((*D_800BCE5C)->f4E > 0)
            func_80084F6C(D_800BCE60->f38C, D_800BCE60->f38E);
    }
    if (D_800BCE60->f38C == 0x2A) {
        e = *D_800BCE5C;
        if (e->f4E > 0)
            func_80084E6C(&e->f8, (VECTOR *)&e->f38);
    }
    func_80089D70(&D_800BCF90->f36C4);
    func_80084D04(&D_800BCF90->f600, 3);
    func_80084D04(&D_800BCF90->f1098, 10);
    func_80089ED8(&D_800BCF90->f33C0);
    func_80090148(D_800BCF90->f3948);
    func_80091654((u16 *)&D_800BCF90->f3964);
    func_800928F4((Unk800928F4 *)&D_800BCF90->f3B28);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80085204);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_800854B8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008591C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80085A94);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80085C8C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80085EAC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_800860A4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80086320);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_800867E4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80086948);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80086A0C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008700C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80087168);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008721C);

void func_800873E0(s32 x, s32 y, s32 z)
{
    Unk800BCF90_1098 *e;
    s32 r;
    s32 i;
    s32 c, d;

    for (i = 0; i < 16; i++) {
        e = (Unk800BCF90_1098 *)func_8007FDB4(&D_800BCF90->f1098, 10, 7);
        if (e == 0)
            break;
        r = rand();
        c = (r & 0xFF) - 0x80;
        e->f8 = y + (c << 8);
        e->f10 = c << 2;
        c = ((r >> 6) & 0xFF) - 0x80;
        e->f4 = x + (c << 8);
        e->f14 = c << 2;
        d = (r >> 3) & 0xFF;
        c = d - 0x80;
        e->fC = z + (c << 8);
        c = (d - 0xE0) << 2;
        if (i < 8) {
            c -= 0x180;
            e->f2 = (r & 0xF) + 0x18;
            e->f18 = 0x1604;
            e->f0 = 0;
            e->f1A = (r & 0xF) * 4 + 0x258;
            e->f16 = 0x8B;
        } else {
            e->f0 = 0;
            e->f2 = (r & 0xF) + 0x1E;
            e->f1A = (r & 0xF) + 0x19;
            e->f18 = 0;
            e->f16 = 0x195;
        }
        e->f12 = c;
    }
}

void func_80087520(int *a, int *b, int *c)
{
    func_8008721C(a, b, c);
    func_800873E0((s32)a, (s32)b, (s32)c);
    func_80087168(a, b, c, 0x5140010);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80087584);

void func_8008762C(s32 x, s32 y, s32 z)
{
    Unk800BCF90_1098 *e;
    s32 r;
    s32 i;
    s32 c, d;

    for (i = 0; i < 8; i++) {
        e = (Unk800BCF90_1098 *)func_8007FDB4(&D_800BCF90->f1098, 10, 7);
        if (e == 0)
            break;
        r = rand();
        c = (r & 0xFF) - 0x80;
        e->f10 = c;
        e->f8 = y + (c << 8);
        c = ((r >> 6) & 0xFF) - 0x80;
        e->f14 = c;
        e->f4 = x + (c << 8);
        d = (r >> 3) & 0xFF;
        c = d - 0x80;
        e->fC = z + (c << 8);
        c = d - 0x110;
        if (i < 4) {
            e->f2 = (r & 0xF) + 0x1A;
            e->f18 = 0x1804;
            e->f1A = (r & 0x7F) + 0x118;
            e->f0 = 0;
            e->f16 = 0x8D;
        } else {
            e->f0 = 0;
            e->f2 = (r & 0xF) + 0x1E;
            e->f1A = (r & 0xF) + 0x19;
            e->f18 = 0;
            e->f16 = 0x190;
        }
        e->f12 = c;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008775C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_800877FC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_800878B4);

void func_80087AD0(s32 x, s32 y, s32 z)
{
    Unk800BCF90_1098 *e;
    s32 r;
    s32 i;
    s32 c, a, t, u, w;

    for (i = 0; i < 20; i++) {
        e = (Unk800BCF90_1098 *)func_8007FDB4(&D_800BCF90->f1098, 10, 7);
        if (e == 0)
            break;
        r = rand();
        a = r & 0xFF;
        c = a - 0x80;
        e->f8 = y + (c << 8);
        e->f10 = c << 2;
        c = ((r >> 6) & 0xFF) - 0x80;
        e->f4 = x + (c << 8);
        e->f14 = c << 2;
        c = ((r >> 3) & 0xFF) - 0x80;
        e->fC = z + (c << 8);
        c = (c << 2) - 0x180;
        if (i >= 15) {
            e->f0 = 0;
            e->f2 = (r & 0xF) + 0x1E;
            e->f1A = (r & 0xF) + 0x19;
            e->f18 = 0;
            e->f16 = 0x195;
        } else {
            t = (i << 6) + 0x190;
            c -= t;
            e->f0 = 0;
            w = r & 0xF;
            u = i + 0x18;
            e->f2 = w + u;
            e->f18 = 0x1804;
            e->f1A = a + 0x2BC;
            e->f16 = 0x8D;
        }
        e->f12 = c;
    }
}

void func_80087C18(int a0, int a1, int a2)
{
    func_800878B4();
    func_80087AD0(a0, a1, a2);
    func_80087168(a0, a1, a2, 0x7080018);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80087C7C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80087EE0);

void func_8008812C(int a0, unsigned short *a1)
{
    int t;

    t = ((0x18 - a0) * 0xA00) / 24;
    if (t < 0x100) {
        a1[0] = a1[1];
    } else {
        D_800BCE54->f14 = func_80093C90(D_800BCE54->f10 + 2, D_800BCE54->f14, t);
        D_800BCF90->f5C8 = 1;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_800881BC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80088254);

void func_80088454(s32 c, Unk800BCF90_36C4 *r)
{
    Unk800BCF90_1098 *e;
    s32 v;
    s32 i;
    s32 x, y, z, w;

    if (c < 0x26 && (c & 3) == 0) {
        v = rand();
        e = (Unk800BCF90_1098 *)func_8007FDB4(&D_800BCF90->f1098, 10, 7);
        if (e != 0) {
            e->f0 = 0;
            e->f2 = (v & 0x1F) + 0x1E;
            e->f4 = r->f4 - 0x800000;
            e->f8 = r->f8;
            w = r->fC;
            e->f10 = (v & 0xFF) - 0x80;
            e->f12 = ((v >> 3) & 0xFF) - 0x90;
            e->f14 = ((v >> 6) & 0xFF) - 0x80;
            e->f16 = 0x88;
            e->f18 = 0x1704;
            e->f1A = (v & 0xFF) + 0xC8;
            e->fC = w;
        }
    }
    if (c == 0x5A) {
        z = r->fC;
        x = r->f4 - 0x200000;
        y = r->f8 + 0x5E6000;
        for (i = 0; i < 5; i++) {
            func_80088254(x, y, z);
            x -= 0x140000;
            y -= 0x78000;
        }
        if (D_800BCE54->f0 & 2)
            func_8002F460(0x18, &r->f4, 1);
    }
}

void func_800885DC(s32 x, s32 y, s32 z)
{
    Unk800BCF90_1098 *e;
    Unk800BCF90_36C4 *g;
    s32 r;
    s32 i;

    func_80087584(x + 0x1E000, y + 0x17C000, z);
    for (i = 0; i < 8;) {
        r = rand();
        e = (Unk800BCF90_1098 *)func_8007FDB4(&D_800BCF90->f1098, 10, 7);
        if (e == 0)
            break;
        e->f2 = (r & 0xF) + 0x28;
        e->f0 = 0;
        if (i & 1)
            e->f4 = x + 0x400000;
        else
            e->f4 = x - 0x800000;
        i++;
        e->f10 = (r & 0xFF) - 0x80;
        e->f12 = ((r >> 3) & 0xFF) - 0xB0;
        e->f14 = ((r >> 6) & 0xFF) - 0x80;
        e->f16 = 0x88;
        e->f18 = 0x1804;
        e->f8 = y;
        e->fC = z;
        e->f1A = (r & 0xFF) + 0x12C;
    }
    g = (Unk800BCF90_36C4 *)func_8007FDB4(&D_800BCF90->f36C4, 1, 5);
    if (g != 0) {
        *(s32 *)g = 0x5BFFFF;
        g->f4 = x;
        g->f8 = y;
        g->fC = z;
        g->f10 = func_80088454;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80088748);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80088968);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80088A84);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80088B48);

void func_80088D60(s32 x, s32 y, s32 z)
{
    Unk800BCF90_1098 *e;
    s32 r;
    s32 i;
    s32 c, a, t, u, w;

    for (i = 0; i < 18; i++) {
        e = (Unk800BCF90_1098 *)func_8007FDB4(&D_800BCF90->f1098, 10, 7);
        if (e == 0)
            break;
        r = rand();
        a = r & 0xFF;
        c = a - 0x80;
        e->f8 = y + (c << 8);
        e->f10 = c << 2;
        c = ((r >> 6) & 0xFF) - 0x80;
        e->f4 = x + (c << 8);
        e->f14 = c << 2;
        c = ((r >> 3) & 0xFF) - 0x80;
        e->fC = z + (c << 8);
        c = (c << 2) - 0x180;
        if (i >= 12) {
            e->f0 = 0;
            e->f2 = (r & 0xF) + 0x24;
            e->f1A = (r & 0xF) + 0x19;
            e->f18 = 0;
            e->f16 = 0x195;
        } else {
            t = i << 5;
            c -= t;
            e->f0 = 8;
            w = r & 0xF;
            u = i + 0x2C;
            e->f2 = w + u;
            e->f18 = 0x1804;
            e->f1A = a + 0x258;
            e->f16 = 0x8D;
        }
        e->f12 = c;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80088EA8);

void func_80088FBC(int a0, int a1, int a2)
{
    Unk800BCF90_33C0 *p;

    func_8008721C(a0, a1, a2);
    func_800873E0(a0, a1, a2);
    func_80087168(a0, a1, a2, 0x7080018);

    p = func_8007FDB4(&D_800BCF90->f36C4, 1, 5);
    if (p != 0) {
        p->f0 = 0x8DFFFF;
        p->f4 = a0 + 0xFFDA8000;
        p->f8 = a1 + 0x3E8000;
        p->fC = a2 + 0x190000;
        p->f10 = (s32)func_80088A84;
    }

    if (D_800BCE54->f0 & 2) {
        p = func_8007FDB4(&D_800BCF90->f36C4, 1, 5);
        if (p != 0) {
            ((Unk800BCF90_36C4 *)p)->f2 = 0xE10;
            ((Unk800BCF90_36C4 *)p)->f0 = 0;
            ((Unk800BCF90_36C4 *)p)->f4 = a0;
            ((Unk800BCF90_36C4 *)p)->f8 = a1;
            ((Unk800BCF90_36C4 *)p)->fC = a2;
            ((Unk800BCF90_36C4 *)p)->f10 = func_80089C40;
        }
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_800890D8);

void func_800891EC(int a0, Unk800BCE54 *a1)
{
    int v0;
    int r;
    int t;
    int p;
    int q;
    int x;
    int y;
    int z;

    if (a0 < 0x28) {
        if ((a0 & 3) == 0) {
            r = rand();
            t = r & 0xFF;
            if (a0 < 0x14 || (r & 1)) {
                p = (t - 0x80) << 11;
                func_8008762C(a1->f4 + p, a1->f8, *(s32 *)((char *)a1 + 0xC) + ((r & 1) << 22));
            } else {
                v0 = 0x52;
                goto L; /* FAKE(goto): the three 0x52 tails share one store */
            }
        } else {
            v0 = 0x52;
            goto L;
        }
    }
    v0 = 0x52;
L:
    if (a0 == v0) {
        if (D_800BCE54->f0 & 2) {
            func_8002F460(0x18, &a1->f4, 1);
        }
    }
    x = a0 - 0x52;
    if ((unsigned)x < 0xB && (a0 & 1)) {
        q = (x << 22) / 10;
        y = a1->f8 + 0x2D0000;
        z = a1->f4;
        func_80088254(z, y, *(s32 *)((char *)a1 + 0xC) + q);
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_800892FC);

void func_80089378(int a0, Unk800BCF90_36C4 *a1)
{
    int r;
    int x;

    if (a0 < 0x28 && (a0 & 3) == 0) {
        r = rand();
        if (a0 < 0x14 || (r & 1)) {
            func_8008762C(a1->f4 + ((r & 1) << 22),
                          a1->f8,
                          a1->fC + (((r & 0xFF) - 0x80) << 11));
        }
    }
    if (a0 == 0x52) {
        if (D_800BCE54->f0 & 2) {
            func_8002F460(0x18, &a1->f4, 1);
        }
    }
    x = a0 - 0x52;
    if ((unsigned)x < 0xB && (a0 & 1)) {
        func_80088254(a1->f4 + (x << 22) / 10,
                      a1->f8 + 0x2D0000,
                      a1->fC);
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80089488);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80089504);

void func_8008978C(int a0, int a1, int a2)
{
    Unk800BCF90_33C0 *p;
    Unk800BCF90_33C0 *q;

    func_80087520((int *)a0, (int *)a1, (int *)a2);
    p = func_8007FDB4(&D_800BCF90->f36C4, 1, 5);
    if (p != 0) {
        p->f0 = 0x5BFFFF;
        p->f4 = a0 + 0xC8000;
        p->f8 = a1 + 0xB4000;
        p->fC = a2 - 0x190000;
        p->f10 = (s32)func_80088A84;
    }
    if (D_800BCE54->f0 & 2) {
        q = func_8007FDB4(&D_800BCF90->f36C4, 1, 5);
        if (q != 0) {
            q->f0 = 0x12C0001;
            q->f4 = a0;
            q->f8 = a1;
            q->fC = a2;
            q->f10 = (s32)func_80089C40;
        }
    }
}

void func_80089880(int a, int b, int c)
{
    Unk800BCF90_33C0 *r;
    Unk800BCF90_33C0 *r2;

    func_80087520((int *)a, (int *)b, (int *)c);

    r = func_8007FDB4((s32 *)D_800BCF90 + 0xDB1, 1, 5);
    if (r != 0) {
        r->f0 = 0x59FFFF;
        r->f4 = a + 0xFA000;
        r->f8 = b + 0x226000;
        r->fC = c + (s32)0xFFE70000;
        r->f10 = (s32)func_80088A84;
    }

    if (*(s32 *)D_800BCE54 & 2) {
        r2 = func_8007FDB4((s32 *)D_800BCF90 + 0xDB1, 1, 5);
        if (r2 != 0) {
            r2->f0 = 0x3840001;
            r2->f4 = a;
            r2->f8 = b;
            r2->fC = c;
            r2->f10 = (s32)func_80089C40;
        }
    }
}

extern void func_800877FC(int, int, int);

void func_80089974(int a0, int a1, int a2)
{
    int *p;

    func_800877FC(a0, a1, a2);
    if (D_800BCE54->f0 & 2) {
        p = (int *)func_8007FDB4(&D_800BCF90->f36C4, 1, 5);
        if (p != 0) {
            p[0] = 0x03840000;
            p[1] = a0;
            p[2] = a1;
            p[3] = a2;
            p[4] = (int)func_80089C40;
        }
    }
}

void func_80089A04(s32 a0, s32 a1, s32 a2)
{
    Unk800BCF90_33C0 *p;

    func_80087520((int *)a0, (int *)a1, (int *)a2);
    if (D_800BCE54->f0 & 2) {
        p = func_8007FDB4(&D_800BCF90->f36C4, 1, 5);
        if (p != 0) {
            p->f0 = 0x3840000;
            p->f4 = a0;
            p->f8 = a1;
            p->fC = a2;
            p->f10 = (s32)func_80089CD8;
        }
    }
}

void func_80089A94(int a0, int a1, int a2)
{
    Unk800BCF90_33C0 *p;

    func_80087520((int *)a0, (int *)a1, (int *)a2);
    if (D_800BCE54->f0 & 2) {
        p = func_8007FDB4(&D_800BCF90->f36C4, 1, 5);
        if (p != 0) {
            p->f0 = 0x23280000;
            p->f4 = a0;
            p->f8 = a1;
            p->fC = a2;
            p->f10 = (s32)func_80089C40;
        }
    }
}

void func_80089B24(s32 a0, s32 a1, s32 a2)
{
    Unk800BCF90_33C0 *p;

    func_80087C18(a0, a1, a2);
    if (D_800BCE54->f0 & 2) {
        p = func_8007FDB4(&D_800BCF90->f36C4, 1, 5);
        if (p != 0) {
            p->f0 = 0x15180000;
            p->f4 = a0;
            p->f8 = a1;
            p->fC = a2;
            p->f10 = (s32)func_80089CD8;
        }
    }
}

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_8007F9E8", D_80024874);

void func_80089BB4(void *p, int idx, unsigned int x)
{
    Tbl80089BB4 t;

    t = *(Tbl80089BB4 *)D_80024874;
    if ((unsigned int)idx < 0x15) {
        ((void (*)(int, int, int))t.w[idx])(((int *)p)[0], ((int *)p)[1], ((int *)p)[2]);
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80089C40);

void func_80089CD8(int a0, int a1)
{
    int x;
    int p;

    x = a0;
    if (x & 7)
        return;
    x = (x >> 3) & 1;
    if (D_800BCE54->f0 & 2) {
        p = a1 + 4;
        if (func_80083DFC((void *)p, (u8 *)*D_800BCE5C + 8) > 0x7FFF)
            return;
        func_80083CA4((VECTOR *)p, (Unk800BCE60_28 *)x, 2);
    } else {
        func_80083C3C((int)((VECTOR *)(a1 + 4)), (int)((Unk800BCE60_28 *)x), 2);
    }
}

void func_80089D70(int *base)
{
    Unk80089D70 *r;
    unsigned int flags;
    int i;
    short c;

    flags = *(unsigned int *)base;
    if (flags == 0)
        return;

    r = (Unk80089D70 *)(base + 1);
    i = 0;
    while (flags != 0) {
        if (flags & 1) {
            c = r->count + 1;
            r->count = c;
            if (c >= r->limit) {
                *base &= ~(1 << i);
            } else if (r->cb) {
                (*r->cb)(c, r);
            }
        }
        flags >>= 1;
        i++;
        r++;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80089E48);

void func_80089ED8(int *flags) {
    struct S { unsigned short a; short b; char pad[0x14]; };
    unsigned m = *flags;
    struct S *p = (struct S *)(flags + 1);
    int i = 0;

    if (m == 0) return;
    do {
        if (m & 1) {
            int v = p->a + 1;
            p->a = v;
            if ((short)v >= p->b) {
                *flags &= ~(1 << i);
            }
        }
        i++;
        p++;
        m = m >> 1;
    } while (m != 0);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80089F44);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008A61C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008ABF0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008B048);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008B178);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008B310);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008B7AC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008BA8C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008C0A0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008C644);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008C9D4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008CD80);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008CEFC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008D140);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008D244);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008D348);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008D4E8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008D678);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008D9F4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008DE18);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008E038);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008E4F8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008EB58);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008F1B8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008F580);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008F950);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008FAA8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_8008FC9C);

void func_8008FFAC(int *arg)
{
    int *p = arg;
    int f;
    unsigned short m;
    int t;

    f = *(short *)((char *)D_800BCE60 + 0x3AE);
    m = *(unsigned short *)((char *)D_800BCE60 + 0x60);
    if (f & 4) {
        int *q = (int *)D_800BCF90;
        t = q[0x172];
        f &= -5;
        q[0x172] = t | 1;
        *(short *)((char *)D_800BCE60 + 0x3AE) = f;
    }
    if (m & 0x300) {
        if (m & 0x200)
            f ^= 1;
        if (m & 0x100) {
            if (f & 2)
                f |= 4;
            f ^= 2;
        }
        *(short *)((char *)D_800BCE60 + 0x3AE) = f;
    }
    if (f & 1) {
        p[1] = func_8008F950(p[0] - 4, p[1], 0);
    }
    if (f & 6) {
        ((int *)D_800BCF90)[0x172] |= 1;
        if (f & 2)
            p[1] = func_8008488C(p[0], p[1], 0x400);
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_800900A4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8007F9E8", func_80090110);

extern void func_800831D0(VECTOR *v, SVECTOR *s, s32 a, s32 b);

void func_80090148(s32 *p)
{
    s32 x;
    s32 y;
    Unk800BCE4C *q;

    x = p[0];
    if (x <= 0)
        return;

    y = p[1];
    if (x >= (y >> 16)) {
        p[0] = 0;
    } else {
        p[0] = x + 1;
    }

    if ((D_800BCE54->f0 & 2) == 0)
        return;

    if ((y & 0xFFFF) != 5)
        return;

    x = (x - 1) << 6;
    y = (D_800BCE54->f28->f50 == 1);

    if ((D_800BCE60->input.buttons & 0x800) == 0) {
        x += 0x100;
        if (x >= 0x401)
            x = 0x400;
    }

    q = *D_800BCE5C;
    func_800831D0(&q->f8, &q->f18, x, y);
}
