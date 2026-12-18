#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

/* Used by this file alone; defined in another. */
s32 D_800BCE14;
Unk800B3B94 *D_800BCE18;
Unk800B3E6C *D_800BCE1C;
Unk800B3EBC *D_800BCE20;
extern Unk800B3B94 D_800B3B94[];
extern Unk800B3E6C D_800B3E6C[];
extern Unk800B3EBC D_800B3EBC[];
Unk800BD050 *D_800BD050;
Unk800BCDA0 *D_800BCDA0;
Unk800BD098 *D_800BD098;
Unk800BCE50 *D_800BCE50;
extern Unk80071770 D_800C7BC8;
extern Unk800C6D60 D_800C6D60;
extern Unk80024718 D_80024718;
extern Unk800BD094 *D_800BD094;
extern Unk80024718 D_800246E0;
Unk80071770 *D_800BD0A0;
extern Unk800246F8 D_800246F8;
int *D_800BD074;
int D_800BD078;
extern char D_800BCE24[];
Unk800BD054 *D_800BD054;
extern u16 *D_800BD0C0;
extern s32 D_800BD0C4;
extern s16 *D_800B2334[];
extern S12 D_800B4334[];
Unk800BD0B8 *D_800BD0B8;
Unk800BD0B0 *D_800BD0B0;
s32 D_800BD058;
Unk800BCEB4 *D_800BCEB4;
extern char D_8002474C[];
struct BF {
    unsigned a : 4;
    unsigned b : 3;
    unsigned c : 2;
    unsigned d : 8;
    unsigned e : 12;
    unsigned f : 3;
};
char *D_800BD080;
struct Elem_8006C99C {
    int f;
    int pad[14];
};

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800581C4);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_800581C4", D_80024420);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800582F8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005860C);

void func_800586AC(Unk800586AC *a)
{
    int i, j, k;
    D_800BD054->fCC = a->f4;
    D_800BD054->fD0 = a->f8;
    D_800BD054->fD4 = a->fC;
    D_800BD054->fA1 = a->f0;
    D_800BD054->f9E = 0;
    D_800BD054->f9F = 0;
    D_800BD054->fA0 = 0;
    D_800BD054->fA = 0;
    D_800BD054->f4 = D_800BD054->fC = D_800BD054->f1 = 0;
    D_800BD054->f0 = 0;
    D_800BD054->f10 = 0;
    D_800BD054->f8 = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            D_800BD054->f12[i][j].f0 = 0;
            D_800BD054->f12[i][j].f2 = 0;
            D_800BD054->f12[i][j].f4 = 0;
            for (k = 0; k < 4; k++) {
                D_800BD054->f12[i][j].f6[k] = -1;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 20; j++) {
            D_800BD054->fA2[i][j] = 0;
        }
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80058800);

void func_80058854(void)
{
    D_800BD054->fA0 = 1;
}

int func_80058864(void)
{
    func_8002C6A8(0, 0);
    return 1;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80058888);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005889C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80058938);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005911C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800592E0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80059488);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800598BC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80059BD8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80059E1C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005A034);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005A2C4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005AE8C);

void func_8005B124(void)
{
    if (D_800BCE54->f4 == 0x20000) {
        func_8005AE8C();
    } else if (D_800BCE54->f4 == 0x80000) {
        func_8005B234();
    } else {
        s32 i = D_800BCE60->f4;
        Unk800BD050 *p = D_800BD050;

        p->f38 = p->fC[i];
        p->f34 = p->f4[i];
        ClearOTagR(p->f38, 5);
        if (func_800582F8() != 0) {
            func_80032F18(0x80000, D_800BCE54->f8);
        } else {
            if (D_800BCDA0->f4 != 0) {
                D_800BD050->f34 = func_8002D3F4(D_800BD050->f38, D_800BD050->f34);
            }
            DrawOTag(D_800BD050->f38 + 4);
        }
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005B234);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005B308);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005B4E4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005B5BC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005B648);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005B654);

void func_8005BC64(void)
{
    s32 pad = D_800BD058;
    s32 id;
    if (D_800BCEB4->f3F == 1 && (pad & 0x6000)) {
        if (*(s32 *)&D_800BCE54->fC < 0x10) {
            D_800BCE54->f14 = func_80084560((u_long *)((char *)D_800BCE54->f10 + 8), D_800BCE54->f14, 0x1000 - (*(s32 *)&D_800BCE54->fC << 8));
        }
    }
    if (*(s32 *)&D_800BCE54->fC > 0x3C) {
        if (func_8005650C() == 0) {
            if (pad & 0x8000)
                func_800762D0();
            else
                func_80076F04();
            if (pad & 0x300)
                id = 0xB;
            else if (pad & 0x400)
                id = 0x13;
            else if (pad & 0x800)
                id = 0x1D;
            else if (pad & 0x2000)
                id = 0xF;
            else if (pad & 0x4000)
                id = 0x1B;
            else if (pad & 0x1000)
                id = 0x27;
            else if (pad & 0x8000)
                id = 0x2D;
            func_8004CEB0(id);
            func_80032F18(0x800, D_800BCE54->f8);
        }
    }
    if (func_8006CB30() & 0x7000) {
        func_80056518();
        D_800BCEB4->f25 = D_800BCEB4->f28;
        func_80032F18(0x2000, 1);
        D_800BCE60->f0 |= 0x10000000;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005BE0C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005C270);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005C5B0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005C680);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005C990);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005CB48);

void func_8005CEDC(SPRT *arg0)
{
    SPRT *p = arg0;
    s32 i = 2;

    setSprt(p);
    p->clut = 0x7F98;
    setSemiTrans(p, 1);
    p->u0 = 0x44;
    p->v0 = 0x19;
    p->w = 0x3C;
    p->h = 0xE;
    p->x0 = 0xC;
    p->y0 = 0xCE;
    p++;
    setSprt(p);
    p->clut = 0x7F98;
    setSemiTrans(p, 1);
    p->u0 = 0x32;
    p->v0 = 0x31;
    p->w = 5;
    p->h = 6;
    p->x0 = 0xE;
    p->y0 = 0xD2;
    p++;
    for (; i < 7; i++) {
        setSprt(p);
        p->clut = 0x7F98;
        setSemiTrans(p, 1);
        p++;
    }
    p = arg0;
    for (i = 0; i < 6; i++) {
        setaddr(p, p + 1);
        p++;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005D000);

void func_8005D344(SPRT *arg0)
{
    s32 i;

    setSprt(arg0);
    setSemiTrans(arg0, 1);
    arg0->clut = 0x7F98;
    arg0->u0 = 0xDC;
    arg0->v0 = 0;
    arg0->w = 0x24;
    arg0->h = 0x11;
    arg0->x0 = 0xEE;
    arg0->y0 = 0xD2;
    setaddr(arg0, arg0 + 1);
    arg0++;
    setSprt(arg0);
    setSemiTrans(arg0, 1);
    arg0->clut = 0x7E18;
    arg0->u0 = 0xD8;
    arg0->v0 = 0xA0;
    arg0->w = 0x25;
    arg0->h = 0x30;
    arg0->x0 = 0x112;
    arg0->y0 = 0xB6;
    arg0++;
    setSprt(arg0);
    setSemiTrans(arg0, 1);
    arg0->clut = 0x7F5B;
    arg0->u0 = 0xD8;
    arg0->v0 = 0xD0;
    arg0->w = 0x28;
    arg0->h = 0x28;
    arg0->x0 = 0x107;
    arg0->y0 = 0xAC;
    arg0++;
    for (i = 3; i < 6; i++) {
        setSprt(arg0);
        setSemiTrans(arg0, 1);
        arg0->clut = 0x7F98;
        arg0++;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005D468);

void func_8005D844(Unk8005D844 *p)
{
    int i;

    p->f3 = 4;
    p->f7 = 0x66;
    p->fE = 0x7F98;
    p->fC = 0x9E;
    p->fD = 0x21;
    p->f10 = 0x19;
    p->f12 = 0x14;
    p->f8 = 0xEE;
    p->fA = 0xBE;
    p++;
    for (i = 1; i < 5; i++) {
        p->f3 = 4;
        p->f7 = 0x66;
        p->fE = 0x7F98;
        p->fC = 0x38;
        p->fD = 0x30;
        p->f10 = 5;
        p->f12 = 7;
        p->f8 = 0xED + i * 5;
        p->fA = 0xB6;
        p++;
    }
    for (i = 5; i < 7; i++) {
        p->f3 = 4;
        p->f7 = 0x66;
        p->fE = 0x7F98;
        p->fC = 0x38;
        p->fD = 0x30;
        p->f10 = 5;
        p->f12 = 7;
        p->f8 = 0xE3 + i * 5;
        p->fA = 0xAD;
        p++;
    }
    for (i = 7; i < 10; i++) {
        p->f3 = 4;
        p->f7 = 0x66;
        p->fE = 0x7F98;
        p++;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005D998);

void func_8005DCA8(Unk8005DCA8 *arg0)
{
    LINE_F2 *line;
    SPRT *sprt;

    setSprt(&arg0->f0);
    arg0->f0.clut = 0x7F18;
    arg0->f0.u0 = 0xDA;
    arg0->f0.v0 = 0x11;
    arg0->f0.w = 0x26;
    arg0->f0.h = 0x27;
    arg0->f0.x0 = 0xE6;
    arg0->f0.y0 = 0xA4;
    setSemiTrans(&arg0->f0, 1);
    sprt = &arg0->f14;
    sprt->u0 = 0x2A;
    sprt->v0 = 0x2F;
    sprt->w = 8;
    sprt->h = 8;
    setSprt(sprt);
    sprt->clut = 0x7F18;
    sprt->x0 = 0xDF;
    sprt->y0 = 0xDB;
    setSemiTrans(sprt, 1);
    line = &arg0->f28;
    setLineF2(line);
    line->x0 = 0;
    line->y0 = 0xE2;
    line->x1 = 0xDE;
    line->y1 = 0xE2;
    setSemiTrans(line, 1);
    line = &arg0->f38;
    setLineF2(line);
    line->x0 = 0xE6;
    line->y0 = 0xDA;
    line->x1 = 0xE6;
    line->y1 = 0xCB;
    setSemiTrans(line, 1);
    line = &arg0->f48;
    setLineF2(line);
    line->x0 = 0x10C;
    line->y0 = 0xA4;
    line->x1 = 0x140;
    line->y1 = 0xA4;
    setSemiTrans(line, 1);
    CatPrim(&arg0->f0, sprt);
    CatPrim(sprt, &arg0->f28);
    CatPrim(&arg0->f28, &arg0->f38);
    CatPrim(&arg0->f38, line);
}

void func_8005DE40(s32 *arg0, u_long *arg1, void *arg2)
{
    u_long *ot;
    char *d;
    int i;

    ot = arg1;
    i = 0;
    d = (char *)arg2 + 6;
loop1:
    d[-2] = ((unsigned char *)arg0)[0x20];
    d[-1] = ((unsigned char *)arg0)[0x21];
    d[0] = ((unsigned char *)arg0)[0x22];
    i = i + 1;
    d += 0x14;
    if (i < 2) goto loop1; /* FAKE(goto): closes the first copy loop; a do-while here does not match */

    i = 0;
    d = (char *)arg2 + 0x2E;
loop2:
    d[-2] = ((unsigned char *)arg0)[0x1C] >> 1;
    d[-1] = ((unsigned char *)arg0)[0x1D] >> 1;
    d[0] = ((unsigned char *)arg0)[0x1E] >> 1;
    i = i + 1;
    d += 0x10;
    if (i < 3) goto loop2;

    *(u32 *)((char *)arg2 + 0x48) = (*(u32 *)((char *)arg2 + 0x48) & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)arg2 & 0xFFFFFF);
}

void func_8005DEFC(Unk8005DEFC *arg0)
{
    LINE_F2 *line;
    SPRT *sprt;

    line = &arg0->f28;
    setLineF2(line);
    setSemiTrans(line, 1);
    line->x0 = 0;
    line->y0 = 0x2D;
    line->x1 = 4;
    line->y1 = 0x2D;
    line = &arg0->f38;
    setLineF2(line);
    setSemiTrans(line, 1);
    line->x0 = 0x55;
    line->y0 = 0xE;
    line->x1 = 0x140;
    line->y1 = 0xE;
    setSprt(&arg0->f0);
    setSemiTrans(&arg0->f0, 1);
    arg0->f0.clut = 0x7F98;
    arg0->f0.x0 = 5;
    arg0->f0.y0 = 0xC;
    arg0->f0.u0 = 0;
    arg0->f0.v0 = 0x37;
    arg0->f0.w = 0x50;
    arg0->f0.h = 0x49;
    sprt = &arg0->f14;
    setSprt(sprt);
    setSemiTrans(sprt, 1);
    sprt->clut = 0x7F98;
    sprt->x0 = 9;
    sprt->y0 = 0xC;
    sprt->u0 = 0x18;
    sprt->v0 = 0x2D;
    sprt->w = 0xC;
    sprt->h = 0xA;
    CatPrim(&arg0->f28, line);
    CatPrim(line, &arg0->f0);
    CatPrim(&arg0->f0, sprt);
}

void func_8005E018(s32 *arg0, u_long *arg1, void *arg2)
{
    u8 *s = (u8 *)arg0;
    u8 *d = (u8 *)arg2;
    u8 *p;

    p = d + 0x28;
    p[4] = s[0x1C] >> 1;
    p[5] = s[0x1D] >> 1;
    p[6] = s[0x1E] >> 1;

    p = d + 0x38;
    p[4] = s[0x1C] >> 1;
    p[5] = s[0x1D] >> 1;
    p[6] = s[0x1E] >> 1;

    d[4] = s[0x20] >> 1;
    d[5] = s[0x21] >> 1;
    d[6] = s[0x22] >> 1;

    p = d + 0x14;
    p[4] = s[0x20] >> 1;
    p[5] = s[0x21] >> 1;
    p[6] = s[0x22] >> 1;

    *(u32 *)p = (*(u32 *)p & 0xFF000000) | (*(u32 *)arg1 & 0xFFFFFF);

    d += 0x28;
    *(u32 *)arg1 = (*(u32 *)arg1 & 0xFF000000) | ((u32)d & 0xFFFFFF);
}

void func_8005E10C(void *arg) {
    void *p = arg;
    func_8005C5B0(p + 0x8);
    func_8005C990(p + 0x9C);
    func_8005CEDC(p + 0x1B8);
    func_8005D344(p + 0x30C);
    func_8005D844(p + 0x244);
    func_8005DCA8(p + 0x384);
    func_8005DEFC(p + 0x3DC);
    SetDrawTPage(p, 0, 1, 0x36);
}

void func_8005E178(s32 *arg0, u_long *arg1, Unk8005E178 *arg2)
{
    if (*arg0 & 1) {
        func_8005C680(arg0, arg1, arg2->f8);
    }
    if (*arg0 & 2) {
        func_8005CB48(arg0, arg1, arg2->f9C);
    }
    if (*arg0 & 4) {
        func_8005D000(arg0, arg1, arg2->f1B8);
    }
    if (*arg0 & 0x10) {
        func_8005D468(arg0, arg1, arg2->f30C);
    }
    if (*arg0 & 8) {
        func_8005D998(arg0, arg1, arg2->f244);
    }
    if (*arg0 & 0x40) {
        func_8005DE40(arg0, arg1, arg2->f384);
    }
    if (*arg0 & 0x80) {
        func_8005E018(arg0, arg1, arg2->f3DC);
    }
    addPrim(arg1, arg2);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005E2C0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005E31C);

void *func_8005E40C(void *a0, void *a1, void *a2)
{
    void *s0 = a0;
    void *s2 = a1;
    void *s1 = a2;

    func_8005E10C(s1);
    func_8005E178(s0, s2, s1);
    return (char *)s1 + 0x424;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005E460);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005E4CC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005E6DC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005E7EC);

int func_8005EAB8(int a0, int a1, int a2) {
    short *p;
    int d;
    int i;
    int n;
    int v;

    p = (short *)a2;
    d = a1 - a0;
    i = 0;
    do {
        n = i + 1;
        v = ((n * d) / 16 + a0) >> 3;
        if (v >= 0xFFE) {
            v = 0xFFD;
        }
        if (v < 0) {
            v = 0;
        }
        *p = v;
        i = n;
        p++;
    } while (i < 16);
    *p = 0xFFE;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005EB20);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005EBB8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005EDC8);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_800581C4", D_80024580);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005EFF0);

void func_8005F0E4(int a0) {
    if (a0 != 0) {
        D_800BCE54->f0 |= 4;
    } else {
        D_800BCE54->f0 &= ~4;
    }
}

int func_8005F124(int *arg0, int arg1)
{
    int t;
    int i;

    t = 0;
    for (i = 1; i < arg1; i++)
    {
        if (arg0[t * 4] < arg0[i * 4])
        {
            t = i;
        }
    }
    return t;
}

int func_8005F174(int (*a)[4], int n)
{
    int i;
    int r;

    r = 0;
    for (i = 1; i < n; i++)
    {
        if (*a[r] > *a[i])
            r = i;
    }
    return r;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005F1C4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005F2B4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005F510);

VECTOR *func_8005F734(VECTOR *v, VECTOR *out, int unused, int d) {
    short *p = (short *)v;
    VECTOR t;
    t.vx = p[0] * p[2] / d;
    t.vy = p[1] * p[2] / d;
    t.vz = p[2];
    return ApplyRotMatrixLV(&t, out);
}

void func_8005F7FC(VECTOR *arg0, s16 *arg1)
{
    VECTOR v;
    long ofx;
    long ofy;
    s32 h = func_800A70E8();

    ReadGeomOffset(&ofx, &ofy);
    ApplyRotMatrixLV(arg0, &v);
    if (v.vz == 0) {
        v.vz = 1;
    }
    arg1[0] = ofx + v.vx * h / v.vz;
    arg1[1] = ofy + v.vy * h / v.vz;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005F90C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80060CB8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80061534);

void func_80061614(int a, int b, int c, void *s)
{
    u16 *p, *q;
    int i;

    func_8005F90C(c, a, b);
    i = 0;
    /* FAKE(goto): the loop is entered and closed from outside the body */
    /* FAKE(expr): volatile reloads the count at the entry test and each pass */
    if (*(volatile int *)((char *)s + 0x18) <= 0) goto end;
    p = (u16 *)s;
    q = (u16 *)s;
loop:
    q[112] = p[14];
    q[113] = -*(u16 *)((char *)s + 4);
    i++;
    q[114] = p[15];
    p += 2;
    q += 4;
    /* FAKE(expr): volatile reload of the count, as at the entry test */
    if (i < *(volatile int *)((char *)s + 0x18)) goto loop;
end:
    func_80061534(s);
    func_80060CB8(s);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800616B0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80061768);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800619E0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80061C3C);

void func_80061E50(AvgS *dst, AvgS *a, AvgS *b)
{
    dst->f0 = (a->f0 + b->f0) >> 1;
    dst->f2 = (a->f2 + b->f2) >> 1;
    dst->f4 = (a->f4 + b->f4) >> 1;
    dst->f8 = ((a->f8 & (int)0xFEFEFEFF) + (b->f8 & (int)0xFEFEFEFF)) >> 1;
    dst->f6 = ((a->f6 & (int)0xFEFEFEFF) + (b->f6 & (int)0xFEFEFEFF)) >> 1;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80061ED4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80061FA8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006258C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800626E0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80062828);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800628BC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80062A38);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80062BD4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80062D68);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80062EC8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006305C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800631F8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800633D8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006358C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800637B0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80063AF0);

void func_80063E4C(Unk80063E4C *arg0)
{
    s32 h;
    s32 idx;

    func_80063F80();
    if (arg0->f34->f50 & 0x401) {
        func_80064400(arg0, 0);
        func_80064CB4(0);
        h = func_800A70E8();
        func_8006447C(arg0, 0);
        func_80064D98(arg0, 0);
        func_800A7138(0x78);
        func_80065598(arg0, 0);
        func_800A7138(h);
        func_800660F8(arg0, 0);
    }
    if (D_800BCE54->f4 & 4) {
        idx = D_800C6D60.fE;
        func_80065D8C(arg0, 0);
        if (idx != 0xFF) {
            if (~D_800BCE5C[idx]->f0 & 0x40) {
                func_800662B4();
            }
        }
        if (D_800C6D60.f10 == 1) {
            func_80066590(arg0);
        }
    }
    func_80063FCC();
}

void func_80063F80(void)
{
    int *p;
    int idx;

    p = D_800BD074;
    p[9] = 0;
    p[8] = 0;
    p[7] = 0;
    p[6] = 0;
    p[5] = 0;
    p[4] = 0;
    p[3] = 0;
    p[2] = 0;
    idx = ((int *)D_800BCE60)[1];
    p += idx;
    D_800BD078 = *p;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80063FCC);

void func_80064400(Unk80063E4C *arg0, s32 arg1)
{
    unsigned short *p = ((Unk80064400Arg *)arg0)->f10;

    if ((unsigned short)(p[0] + 2) < 5 &&
        (unsigned short)(p[1] + 2) < 5 &&
        (unsigned short)(p[2] + 2) < 5)
        return;

    ((void (*)(void *, s32))func_8006466C)(arg0, 0); /* PROTO: the definition takes no arguments */
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006447C);

void func_8006466C(void)
{
    MATRIX m0;
    MATRIX m1;
    MATRIX m2;
    SVECTOR r;

    r.vx = D_800BCE54->f28->f14;
    r.vy = D_800BCE54->f28->f16;
    r.vz = D_800BCE54->f28->f18;
    func_800308F0(&r, &m2);
    r.vx = D_800BCE5C[0]->f18.vx;
    r.vy = D_800BCE5C[0]->f18.vy;
    r.vz = D_800BCE5C[0]->f18.vz;
    func_80030778(&r, &m1);
    r.vy = 0;
    func_80030778(&r, &m0);
    m2.t[0] = 0;
    m0.t[0] = 0;
    m1.t[0] = 0;
    m2.t[1] = 0;
    m0.t[1] = 0;
    m1.t[1] = 0;
    m2.t[2] = 0x400;
    m0.t[2] = 0x400;
    m1.t[2] = 0x400;
    SetMulMatrix(&m2, &m1);
    SetTransMatrix(&m1);
    func_8006477C(0xA0, 0xC8);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006477C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80064CB4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80064D98);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80065598);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800657B0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80065D8C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800660F8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800662B4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80066590);

int func_80066A74(int a0, int a1)
{
    int sum;
    int i;

    sum = 0;
    i = 0;
    if (a0 > 0)
    {
        do
        {
            a1 += 0x29D;
            sum += a1;
            i++;
        } while (sum < a0);
    }
    return i;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80066A9C);

void func_80066C18(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6)
{
    func_80066A9C(arg0, (s32 *)arg3, (s32 *)arg4, (u_long *)arg6);
    func_80066A9C(arg1, (s32 *)arg2, (s32 *)arg6, (u_long *)arg5);
}

void func_80066C80(Unk80066C80 *arg0, Unk1F800000 *arg1)
{
    s32 lod;
    s32 frac;
    s32 next;
    s32 *m0;
    s32 *m1;
    s32 *dst;

    for (; arg0->f10 != 0; arg0++) {
        if (~arg0->f0 & 4) {
            continue;
        }
        lod = (s16)arg0->f2 >> 12;
        frac = arg0->f2 & 0xFFF;
        if (lod < 0) {
            lod = 0;
        }
        if (lod > 4) {
            lod = 4;
        }
        if (frac != 0) {
            next = 4;
            if (lod < 4) {
                next = lod + 1;
            }
            m0 = arg0->f4[lod];
            m1 = arg0->f4[next];
            dst = (s32 *)arg1->f4;
            arg1->f4 = (u_long *)(dst + 9);
            func_8002759C(dst, m0, 9);
            dst[1] = (s32)arg1->f4;
            arg1->f4 = func_80066A9C(frac, (s32 *)m0[1], (s32 *)m1[1], arg1->f4);
            arg0->f10 = dst;
        } else {
            arg0->f10 = arg0->f4[lod];
        }
    }
}

void func_80066DCC(Unk80066DCC *arg0, Unk1F800000 *arg1)
{
    s32 lod;
    s32 frac;
    s32 next;
    s32 *m0;
    s32 *m1;

    for (; arg0->f8 >= 0; arg0++) {
        if (~arg0->f0 & 4) {
            continue;
        }
        lod = arg0->f2 >> 12;
        frac = arg0->f2 & 0xFFF;
        if (lod < 0) {
            lod = 0;
        }
        if (lod > 4) {
            lod = 4;
        }
        m0 = arg0->f4[lod].f0;
        arg0->f10 = m0;
        if (frac == 0) {
            continue;
        }
        next = 4;
        if (lod < 4) {
            next = lod + 1;
        }
        m1 = arg0->f4[next].f0;
        if (arg0->f8 == 0) {
            m0 = (s32 *)m0[1];
            m1 = (s32 *)m1[1];
        } else if (arg0->f8 == 1) {
            m0 = (s32 *)m0[2];
            m1 = (s32 *)m1[2];
        } else {
            m0 = (s32 *)m0[3];
            m1 = (s32 *)m1[3];
        }
        arg0->fC = arg1->f4;
        arg1->f4 = func_80066A9C(frac, m0, m1, arg1->f4);
    }
}

void func_80066EF8(s32 arg0, s32 arg1, s32 *arg2, s32 arg3, s32 arg4)
{
    s32 base = arg2[0];
    s32 a;
    s32 b;
    s32 t;
    s32 len;

    if (arg0 < 0) {
        a = arg2[2];
        arg0 = -arg0;
    } else {
        a = arg2[1];
    }
    if (arg1 < 0) {
        b = arg2[4];
        arg1 = -arg1;
    } else {
        b = arg2[3];
    }
    if (arg0 == arg1) {
        t = 0x800;
    } else if (arg1 < arg0) {
        t = (arg1 << 11) / arg0;
    } else {
        t = 0x1000 - (arg0 << 11) / arg1;
    }
    arg0 += arg1;
    if (t < 0x800) {
        len = (arg0 * (0x1000 - t)) >> 12;
    } else {
        len = (arg0 * t) >> 12;
    }
    if (len > 0x1000) {
        len = 0x1000;
    }
    func_80066C18(t, len, base, a, b, arg3, arg4);
}

u_long *func_8006701C(s32 arg0, s32 *arg1, s32 *arg2, u_long *arg3) {
    return func_80066A9C(arg0, (s32 *)*(s32 *)arg1, (s32 *)*((s32 *)arg1 + 1), (u_long *)arg2);
}

u_long *func_8006704C(int arg0, s32 *arg1, s32 *arg2, u_long *arg3) {
    s32 b;

    if (arg0 < 0) {
        arg0 = -arg0;
        b = arg1[2];
    } else {
        b = arg1[1];
    }
    return func_80066A9C(arg0, (s32 *)arg1[0], (s32 *)b, (u_long *)arg2);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80067088);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80067144);

Unk80067380 *func_80067380(Unk80067380 *arg0)
{
    s32 i;
    s32 skip = D_800BCE54->f28->fC4 - 0x20;
    s32 sel = D_800BCE54->f28->fC8;

    for (i = 0; i < 0x20; i++) {
        Unk800BCE4C *obj = D_800BCE4C[i];

        if ((obj->f0 & 0x14000) == 0x14000 && skip != i) {
            if (obj->f5 & 2) {
                arg0->f4 = 8;
            } else {
                arg0->f4 = 0x10;
            }
            arg0->f0 = obj->f4;
            arg0->f1 = obj->f5;
            arg0->f2 = obj->f6;
            arg0->f8 = &obj->f8;
            arg0->fC = obj->f0;
            arg0->f6 = 0;
            arg0->f7 = 0;
            if (obj->f48 == 0x2B) {
                arg0->f6 = 3;
            } else if (obj->f48 == 0x23) {
                arg0->f6 = 4;
            } else if (obj->f48 == 0x24) {
                arg0->f6 = 5;
            }
            if (sel == i) {
                arg0->f5 = 1;
            } else {
                arg0->f5 = 0;
            }
            arg0++;
        }
    }
    arg0->f0 = 0xFF;
    return arg0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80067494);

u_long *func_80068334(s32 arg0, u_long *arg1, u_long *arg2, s32 *arg3)
{
    Unk1F800000 *sp = (Unk1F800000 *)0x1F800000;
    Unk80067380 buf0[0x60];
    Unk80066DCC buf1[0x41];
    char buf2[0x1E0];
    char buf3[0x1E0];
    char buf4[0x298];
    Unk80067380 *list = buf0;

    *arg3 = 0;
    func_80067380(func_80067144(list));
    func_80067494(arg0, list, buf1, buf2, buf3, buf4, arg3);
    sp->f0 = arg1;
    sp->f4 = arg2;
    func_80066C80((Unk80066C80 *)buf4, sp);
    func_80066DCC(buf1, sp);
    func_80067088(buf2, sp);
    SetRotMatrix(&D_800BCE54->f4C);
    func_800626E0(buf4, sp);
    func_80062BD4(buf1, sp);
    sp->f3F4 = D_800BCE54->fC;
    func_800637B0(buf2, sp);
    func_800637B0(buf3, sp);
    return sp->f4;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80068454);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800684D4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800685C0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80068800);

Unk800BD080_C8 *func_800689E8(s32 arg0, void *arg1, void *arg2, s32 arg3)
{
    Unk800BD080_C8 *p = func_800685C0(arg0, arg1, arg2, arg3);
    s32 f0;

    if (p == 0)
        return 0;

    p->f1A = 0x2000;
    p->f34 = 4;
    p->f5 = 2;
    p->f18 = 0x12C;
    p->f9C = 0x190;
    f0 = p->f0;
    p->f6 = 0;
    p->f7 = 0;
    p->fA0 = 0xC0;
    p->f0 = f0 | 0x10;
    return p;
}

Unk800BD080_C8 *func_80068A58(s32 arg0, void *arg1, void *arg2, s32 arg3)
{
    Unk800BD080_C8 *p;

    p = func_800685C0(arg0, arg1, arg2, arg3);
    if (p == 0)
    {
        return 0;
    }
    p->f1A = 0x200;
    p->f34 = 4;
    p->f5 = 2;
    p->f7 = 3;
    p->f18 = 0xF0;
    p->f9C = 0x400;
    p->fA0 = 0xC0;
    p->f6 = 0;
    p->f38 = p->f38 + (p->f38 >> 1);
    p->f3C = p->f3C + (p->f3C >> 1);
    p->f40 = p->f40 + (p->f40 >> 1);
    p->f0 |= 0x10;
    return p;
}

Unk800BD080_C8 *func_80068AFC(s32 arg0, void *arg1, void *arg2, s32 arg3)
{
    Unk800BD080_C8 *p;

    p = func_800685C0(arg0, arg1, arg2, arg3);
    if (p == 0) {
        return 0;
    }
    p->f1A = 0x400;
    p->f34 = 4;
    p->f5 = 2;
    p->f7 = 1;
    p->f18 = 0xF0;
    p->f9C = 0x4EC;
    p->fA0 = 0xC0;
    p->f38 += p->f38 >> 1;
    p->f3C += p->f3C >> 1;
    p->f6 = 0;
    p->f0 |= 0x10;
    p->f40 += p->f40 >> 1;
    p->f0 |= 0x40;
    return p;
}

Unk800BD080_C8 *func_80068BA8(s32 arg0, void *arg1, void *arg2, s32 arg3)
{
    Unk800BD080_C8 *p;

    p = func_800685C0(arg0, arg1, arg2, arg3);
    if (p == 0)
    {
        return 0;
    }
    p->f1A = 0x1000;
    p->f5 = 3;
    p->f84 = 0x1400;
    p->f88 = 0x1400;
    p->f6 = 0;
    p->f7 = 0;
    p->f80 = 0x12C000;
    p->f18 = 0x5A;
    return p;
}

Unk800BD080_C8 *func_80068C0C(s32 arg0, void *arg1, void *arg2, s32 arg3)
{
    Unk800BD080_C8 *p;
    u8 v;

    p = func_800685C0(arg0, arg1, arg2, arg3);
    if (p == 0)
    {
        return 0;
    }
    p->f18 = 0x53;
    p->f7C = 0x14;
    p->f7E = 1;
    p->f80 = 0xA0000;
    v = p->f35;
    p->f30 = 0;
    p->f6 = 0;
    p->f7 = 0;
    p->f5 = 0;
    p->f84 = 0x5A00;
    p->f88 = 0x5A00;
    p->f35 = v | 0x18;
    return p;
}

int func_80068C80(void)
{
    Unk800BD080_C8 *p;

    /* PROTO: declared with four arguments; the original call passes none (callee reads garbage in $a0-$a3) */
    p = ((Unk800BD080_C8 *(*)(void))func_800685C0)();

    if (p == 0) {
        return 0;
    }
    p->f1A = 0x80;
    p->f34 = 3;
    p->f6 = 2;
    p->f5 = 1;
    p->f18 = 0x96;
    p->f7C = 0x12;
    p->f7E = 7;
    p->f80 = 0x3E000;
    p->f7 = 0;
    p->f84 = 0x5A00;
    p->f88 = 0x5A00;
    p->f35 = p->f35 | 0x18;
    return (int)p;
}

Unk800BD080_C8 *func_80068D0C(s32 arg0, void *arg1, void *arg2, s32 arg3)
{
    Unk800BD080_C8 *p = func_800685C0(arg0, arg1, arg2, arg3);
    s32 d;

    if (p == 0) {
        return 0;
    }
    p->f1A = 0x100;
    p->f34 = 2;
    p->f6 = 3;
    p->f5 = 1;
    p->f18 = 0x96;
    p->f7C = 0x1E;
    p->f7E = 7;
    p->f84 = 0x1200;
    p->f80 = 0x48000;
    p->f7 = 0;
    p->f88 = 0xA00;
    p->f35 |= 0x18;
    if (arg3 != -1) {
        d = func_80083DFC(arg1, &D_800BCE5C[arg3 & 0x3F]->f8);
        if (arg3 & 0x20) {
            p->f98 = (d >> 2) + (d >> 1);
        } else {
            p->f98 = (d * 972) >> 10;
        }
        p->f68 = d;
    }
    return p;
}

Unk800BD080_C8 *func_80068E28(s32 arg0, void *arg1, void *arg2, s32 arg3)
{
    Unk800BD080_C8 *p = func_800685C0(arg0, arg1, arg2, arg3);
    s32 r;
    s16 t; /* FAKE(var): keeps the constant with the field, apart from the random term */

    if (p == 0) {
        return 0;
    }
    p->f1A = 0x100;
    p->f34 = 2;
    p->f6 = 4;
    p->f7 = 0;
    p->f5 = 0;
    p->f35 |= 0x18;
    p->f7E = rand() & 3;
    r = rand() & 0x3FF;
    t = p->f30 - 0x200;
    p->f30 = t + r;
    if (arg3 & 0x20) {
        p->f18 = 0x96;
        p->f7C = 0x18;
        p->f84 = 0x1000;
        p->f88 = 0x1000;
        p->f9C = 0x280;
        p->f80 = 0x3C000;
        p->fA0 = 0xC0;
        p->f0 |= 0x10;
    } else {
        p->f18 = 0xF0;
        p->f7C = 0x30;
        p->f84 = 0x200;
        p->f80 = 0x6E000;
        p->f88 = 0xC00;
    }
    return p;
}

Unk800BD080_C8 *func_80068F34(s32 arg0, void *arg1, void *arg2, s32 arg3)
{
    Unk800BD080_C8 *p;

    p = func_800685C0(arg0, arg1, arg2, arg3);
    if (p == 0)
    {
        return 0;
    }
    p->f1A = 0x800;
    p->f5 = 4;
    p->f7 = 2;
    p->f9C = 0x10;
    p->f34 = 0;
    p->f18 = 0;
    p->f38 = 0;
    p->f3C = 0;
    p->f40 = 0;
    p->fA0 = 1;
    p->f0 |= 0x20;
    return p;
}

Unk800BD080_C8 *func_80068FA8(void)
{
    /* PROTO: declared with four arguments; this call passes none */
    Unk800BD080_C8 *p = ((Unk800BD080_C8 *(*)(void))func_800685C0)();

    if (p == 0) {
        return 0;
    }
    p->f1A = 0x4000;
    p->f5 = 4;
    p->f7 = 3;
    p->f34 = 0;
    p->f18 = 0;
    p->f38 = 0;
    p->f3C = 0;
    p->f40 = 0;
    p->f9C = 1;
    p->fA0 = 1;
    p->f0 |= 0x20;
    return p;
}

void func_80069018(int *a0, int *a1)
{
    a0[0x12] = a1[0];
    a0[0x13] = a1[1];
    a0[0x14] = a1[2];
}

void func_8006903C(Unk800BD080_C8 *arg0)
{
    switch (arg0->f8) {
    case 0:
        arg0->f8++;
    case 1:
        if (arg0->fA > arg0->f7E) {
            if (arg0->f0 & 1) {
                arg0->f8++;
            } else {
                arg0->f4 = 1;
                arg0->f8 = 0;
                arg0->fA = -1;
            }
        }
        arg0->f60 += arg0->f84;
        arg0->f50 = arg0->f60 + arg0->f64;
        arg0->f0 |= 0x4000;
        break;
    case 2:
        break;
    }
    if (arg0->f0 & 8) {
        s32 lim = arg0->f7C << 2;
        s32 v = arg0->f30;

        if (abs(v) > lim) {
            arg0->f5C = lim;
            if (v >= 0) {
                arg0->f5C = -lim;
            }
        } else {
            arg0->f5C = -arg0->f30;
            arg0->f0 &= ~8;
        }
        arg0->f0 |= 0x2000;
    }
}

void func_80069158(Unk800BD080_C8 *r)
{
    s32 lim;
    s32 sv;
    s32 uv;

    if (r->f8 == 1) {
        goto L; /* FAKE(goto): enters the f8 == 0 arm past its increment */
    }
    if (r->f8 < 2) {
        if (r->f8 == 0) {
            r->f8++;
        L:
        if (r->fA > r->f7E) {
            if (r->f0 & 1) {
                r->f8++;
            } else {
                r->f4 = 1;
                r->f8 = 0;
                r->fA = -1;
            }
            r->f4C = 0;
        }
        if (r->fA < 7) {
            r->f4C += 0x29D;
        } else {
            if (r->f50 < r->f80) {
                r->f60 += r->f84;
            }
            r->f50 = r->f60 + r->f64;
        }
        r->f0 |= 0x4000;
        }
    }
    if (r->f0 & 8) {
        lim = r->f7C << 2;
        sv = r->f30;
        uv = (u16)r->f30;
        if (lim < (sv >= 0 ? sv : -sv)) {
            r->f5C = lim;
            if (sv >= 0) {
                r->f5C = -lim;
            }
        } else {
            r->f5C = -uv;
            r->f0 &= ~8;
        }
        r->f0 |= 0x2000;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800692C4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800694CC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800696D4);

void func_80069900(Unk8006A978 *p)
{
    Unk8007A260_A0 a;
    func_800694CC(p);
    if (p->f68 < p->f98) {
        a.f0[0] = p->f1C.vx;
        a.f0[1] = p->f1C.vy;
        a.f0[2] = p->f1C.vz;
        a.f10 = p->f2C[0];
        a.f12 = p->f2C[1];
        a.f14 = p->f2C[2];
        if (p->f70 & 0x20) {
            a.f10 += 0x2AA;
            a.f12 += 0x2AA;
            func_80068E28(p->f6C, &a, p->f38, p->f70);
            a.f12 -= 0x555;
            func_80068E28(p->f6C, &a, p->f38, p->f70);
            a.f10 -= 0x2AA;
            func_80068E28(p->f6C, &a, p->f38, p->f70);
            a.f12 += 0x555;
            func_80068E28(p->f6C, &a, p->f38, p->f70);
        } else {
            a.f14 = 0;
            func_80068E28(p->f6C, &a, p->f38, p->f70);
            a.f10 += 0x471;
            func_80068E28(p->f6C, &a, p->f38, p->f70);
            a.f10 -= 0x8E3;
            a.f12 += 0x800;
            func_80068E28(p->f6C, &a, p->f38, p->f70);
            a.f12 -= 0x1000;
            func_80068E28(p->f6C, &a, p->f38, p->f70);
        }
        p->f18 = 0;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80069A9C);

void func_80069C8C(int *s)
{
    if (*s & 4) {
        func_800809F0((char *)s + 0x1C, (char *)s + 0x8C, (char *)s + 0x10, 0);
        func_8002F3C0(0x1D, (char *)s + 0x1C, 0);
    } else {
        func_8008074C((char *)s + 0x1C, (char *)s + 0x8C, 0);
        if ((*(int *)((char *)s + 0x70) & 0x3F) < 2)
            func_8002F3C0(0x1C, (char *)s + 0x1C, 0);
    }
}

void func_80069D18(F69D18 *s)
{
    switch (s->a) {
    case 0:
        s->a++;
    case 1:
        s->c += 0x29D;
        if (s->b >= -0x7FF) {
            s->b -= 0x20;
        }
        break;
    }
}

void func_80069D6C(void *a0)
{
    short v = *(short *)((char *)a0 + 8);
    if (v == 0)
        *(unsigned short *)((char *)a0 + 8) = v + 1;
}

void func_80069D88(char *p)
{
    if (*(int *)p & 4)
    {
        char *q = p + 0x1C;
        func_80080F10((int)q, 0);
        func_8002F3C0(0x25, q, 0);
    }
    else
    {
        char *r = p + 0x1C;
        func_80080F10((int)r, 0);
        if ((*(int *)(p + 0x70) & 0x3F) < 2)
        {
            func_8002F3C0(0x1C, r, 0);
        }
    }
}

void func_80069E10(Unk800BCE4C *arg)
{
    char *src;
    char *a3;

    a3 = (char *)arg;
    if (*(s32 *)(a3 + 0x0) & 1)
        return;
    src = (char *)D_800BCE5C[(*(s32 *)(a3 + 0x70) & 0x3F)];
    *(s32 *)(a3 + 0x1C) = *(s32 *)(src + 0x8);
    *(s32 *)(a3 + 0x20) = *(s32 *)(src + 0xC);
    *(s32 *)(a3 + 0x24) = *(s32 *)(src + 0x10);
    *(u16 *)(a3 + 0x2C) = *(u16 *)(src + 0x18);
    *(u16 *)(a3 + 0x2E) = *(u16 *)(src + 0x1A);
    *(u16 *)(a3 + 0x30) = *(u16 *)(src + 0x1C);
    func_800809F0(a3 + 0x1C, a3 + 0x8C, a3 + 0x10, 0);
    func_8002F3C0(0x1D, a3 + 0x1C, 0);
}

void func_80069EC0(int *arg)
{
    if (*arg & 4) {
        arg += 7;
        func_80080F10((int)arg, 1);
        func_8002F3C0(0x1D, arg, 0);
    } else {
        int *q = arg + 7;
        func_80080F10((int)q, 1);
        if ((arg[0x1C] & 0x3F) < 2) {
            func_8002F3C0(0x1C, q, 0);
        }
    }
}

void func_80069F48(S69F48 *x) {
    switch (x->s) {
    case 0:
        x->s = *(unsigned short *)&x->s + 1;
    case 1:
        if (x->f50 < x->f80) {
            x->f60 = x->f60 + x->f84;
        }
        x->f50 = x->f60 + x->f64;
        x->flags |= 0x4000;
        break;
    }
}

void func_80069FC0(void) {
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80069FC8);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_800581C4", D_800245C8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006A11C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006A978);

void func_8006AAFC(char *q)
{
    char *p = q;
    int a1;
    int a0;
    int m;

    if (*(int *)(p + 0x00) & 1)
        return;

    a1 = D_800BCE5C[*(int *)(p + 0x70) & 0x3F]->f0;
    if ((a1 & 0x4200) != 0x4200)
        return;

    a0 = *(int *)(p + 0x6C);
    m = a0 & 0x1C0;
    if (a1 & m)
        return;

    func_80068454(a0, a1, *(unsigned short *)(p + 0x1A),
                  *(int *)(p + 0x9C) / *(int *)(p + 0xA0));
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006ABB8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006AC34);

void func_8006AF20(void)
{
    func_8006A11C();
    func_8006ABB8();
    func_80069FC8();
    func_8006AC34();
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006AF58);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006B034);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006B110);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006B504);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006C20C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006C530);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006C588);

void func_8006C5B4(void)
{
    func_8006B110();
    func_8006B504();
    func_8006AF20();
    func_800684D4();
}

void func_8006C5EC(u_long *ot, u_long *prim)
{
    Unk80090A74 buf1[129];
    Unk80090A74 buf2[129];
    Unk80090A74 buf3[129];
    Unk80090A74 buf4[129];
    Unk80090A74 buf5[129];
    Unk80090A74 buf6[129];
    u_long *r;

    func_8006C20C(buf1, buf2, buf3, buf4, buf5, buf6);
    r = func_80090A74(buf1, ot, prim);
    r = func_80090BF8(buf2, ot, (POLY_FT4 *)r);
    r = func_80090ED0(buf3, ot, (POLY_FT4 *)r);
    r = func_800911B0(buf4, ot, r);
    func_80091370(buf6, ot, (POLY_FT4 *)r);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006C6B8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006C740);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006C760);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_800581C4", D_80024630);

void func_8006C99C(int a0)
{
    ((struct Elem_8006C99C *)(D_800BD080 + 0x15D4))[a0].f = 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006C9B8);

void func_8006CB10(void)
{
    func_8006C9B8();
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006CB30);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006CB44);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006CCE0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006CD6C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006CE70);

void func_8006D078(void)
{
    Unk800BCE4C *s0 = *D_800BCE5C;
    char *r;

    s0->f0 |= 0x1C000;
    r = func_8006CD6C(s0->f48);
    s0->f4E = *(u16 *)(r + 0x84);
    if (*(int *)((char *)D_800BCE60 + 0x394) >= 2)
        s0->f4E = 0x1E;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006D0DC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006D678);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006DD5C);

void func_8006E7E0(int a0, short *a1)
{
    int m;
    int a, b, c;

    if (a0 <= 0x14FFF)
        m = a0 / 21;
    else
        m = 0x1000;

    a = a1[2];
    b = a1[3];
    c = a1[4];

    a = a * m / 4096;
    b = b * m / 4096;
    c = c * m / 4096;

    a1[2] = a;
    a1[3] = b;
    a1[4] = c;
}

void func_8006E874(int n, s16 *p)
{
    int scale;
    int y, z, x;

    if (n <= 0x14FFF)
        scale = n / 21;
    else
        scale = 0x1000;

    y = p[1];
    z = p[2];
    x = p[0];

    y = y * scale / 4096;
    z = z * scale / 4096;
    x = x * scale / 4096;

    p[1] = y;
    p[2] = z;
    p[0] = x;
}

s32 func_8006E908(s32 x, s32 hi, s32 mid, s32 a3, s32 y, s32 p, s32 n)
{
    s32 u;

    if (x < 0) {
        x = 0;
    }
    if (x > hi) {
        x = hi;
    }
    if (x > mid) {
        mid = ((x - mid) << 12) / (hi - mid);
        mid = (mid >> 1) + 0x800;
    } else {
        mid = (x << 12) / mid;
        mid >>= 1;
    }
    if (mid > 0x1000) {
        mid = 0x1000;
    }
    if (mid < -0x1000) {
        mid = -0x1000;
    }
    u = ((a3 + 0x1000) >> 1) - mid;
    mid = (u > 0 ? p * u : n * u) / 4096;
    y >>= 12;
    if (y < -0xD626) {
        y = -0xD626;
    }
    return (mid * (0x1000 - y * 2867 / -54822)) / 4096;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006EA88);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006EC70);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006EE38);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006EF30);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800702D8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007084C);

void func_80070A34(void *arg)
{
    Unk80070A34 *a = (Unk80070A34 *)arg;

    if (a->f54 < 0)
    {
        a->f8 += a->f38;
        a->fC += a->f3C;
        a->f10 += a->f40;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80070A80);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80070CF4);

s32 func_800711FC(V3_800711FC *a0, s16 *a1, s32 *a2) {
    s32 x, z;
    u16 *tab;
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 r;
    s32 lim;
    u16 *p;

    x = (a0->x >> 23) + 0x80;
    z = (a0->z >> 23) + 0x80;
    tab = *(u16 **)((char *)D_800BCE54 + 0x248);
    if (x < 0) x &= 7;
    if (z < 0) z &= 7;
    if (x >= 0x100) x = (x & 7) + 0xF8;
    if (z >= 0x100) z = (z & 7) + 0xF8;
    if ((tab[x + (z << 8)] & 0x1FF) == 0) {
        if (a1) {
            a1[0] = 0;
            a1[1] = -0x1000;
            a1[2] = 0;
        }
        if (a2) {
            *a2 = 1;
        }
        return 0;
    }
    lim = 0xFF448000;
    if (lim < a0->y) lim = a0->y;
    buf0[0] = a0->x;
    buf0[1] = lim;
    buf0[2] = a0->z;
    buf1[0] = a0->x;
    buf1[1] = 0;
    buf1[2] = a0->z;
    r = func_8009A5D0(buf0, buf1, buf2, 0x1F800000);
    if (r <= 0x7FFFFFFE) {
        if (a1) {
            p = D_800BD0C0;
            a1[0] = p[0];
            a1[1] = p[1];
            a1[2] = p[2];
        }
        if (a2) {
            *a2 = D_800BD0C4;
        }
        return buf2[1];
    }
    if (a1) {
        a1[0] = 0;
        a1[1] = -0x1000;
        a1[2] = 0;
    }
    if (a2) {
        *a2 = 0;
    }
    return 0;
}

void func_800713B0(s32 arg0)
{
    MATRIX m;
    Unk800BCE4C *obj = D_800BCE5C[0];
    SVECTOR *v = &D_800BCE50->fC->f90;

    func_80030778(&obj->f18, &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(v);
    gte_rtv0();
    gte_stlvnl(&D_800C7BC8.f0);
    D_800C7BC8.f0.vx <<= 4;
    D_800C7BC8.f0.vy <<= 4;
    D_800C7BC8.f0.vz <<= 4;
    D_800C7BC8.f0.vx += obj->f8.vx;
    D_800C7BC8.f0.vy += obj->f8.vy;
    D_800C7BC8.f0.vz += obj->f8.vz;
    D_800C7BC8.f10.vx = obj->f18.vx;
    D_800C7BC8.f10.vy = obj->f18.vy;
    D_800C7BC8.f10.vz = obj->f18.vz;
    func_8006B034(obj->f0, &D_800C7BC8, obj->f38, arg0);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800714E0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80071544);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800715AC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80071614);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007167C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80071708);

void func_80071770(Unk800BCE4C *arg0, Unk80071770 *arg1)
{
    MATRIX m;
    SVECTOR *v = &D_800BCE50->fC->f98[D_800BD098->f1C & 1];

    func_80030778(&arg0->f18, &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(v);
    gte_rtv0();
    gte_stlvnl(&arg1->f0);
    arg1->f0.vx <<= 4;
    arg1->f0.vy <<= 4;
    arg1->f0.vz <<= 4;
    arg1->f0.vx += arg0->f8.vx;
    arg1->f0.vy += arg0->f8.vy;
    arg1->f0.vz += arg0->f8.vz;
    arg1->f10.vx = arg0->f18.vx;
    arg1->f10.vy = arg0->f18.vy;
    arg1->f10.vz = arg0->f18.vz;
}

int func_800718A0(char *p, int n, char c)
{
    int i;
    int count;

    count = 0;
    for (i = 0; i < n; i++, p++)
    {
        if (*p == 0)
        {
            *p = c;
            c = 0;
            count++;
        }
    }
    return count;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800718E0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80071950);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80071A00);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80071AB0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80071B54);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80071BF8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80071C9C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80071D40);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80071DE4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80071EBC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80071F60);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80072004);

void func_80072094(int index)
{
    int (*f)(void) = D_800B3B44[index];

    if (f != 0)
    {
        f();
    }
}

void func_800720D4(int idx, int arg)
{
    void (*fn)();
    fn = D_800B3B60[idx];
    if (fn != 0) {
        fn(arg);
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80072114);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80072178);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80072780);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80072938);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800729DC);

void func_80073928(s32 arg0)
{
    s32 kind = D_800BCE5C[0]->f48;
    s32 idx = arg0 & 0xFF;

    if (arg0 & 0x100) {
        D_800BCE14 = 0;
        D_800BCE18 = &D_800B3B94[idx];
    } else if (arg0 & 0x200) {
        D_800BCE14 = 1;
        D_800BCE18 = &D_800B3B94[idx];
    } else if (arg0 & 0x400) {
        D_800BCE14 = 2;
        D_800BCE1C = &D_800B3E6C[idx];
        D_800BCE20 = &D_800B3EBC[kind];
    } else if (arg0 & 0x800) {
        D_800BCE14 = 3;
        D_800BCE1C = &D_800B3E6C[idx];
        D_800BCE20 = &D_800B3EBC[kind];
    } else if (arg0 & 0x1000) {
        D_800BCE14 = 4;
    } else if (arg0 & 0x2000) {
        D_800BCE14 = 5;
        D_800BCE18 = &D_800B3B94[idx];
    } else if (arg0 & 0x4000) {
        D_800BCE14 = 6;
        D_800BCE18 = &D_800B3B94[idx];
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80073A30);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80073B18);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007407C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80074560);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80074878);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80074BA8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80074E64);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80075084);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007542C);

void func_8007599C(Unk8007599C_A *a0, Unk8007599C_B *a1, s32 *a2)
{
    u16 *t;
    s32 v[3];
    s32 w[3];

    a1->f48 = 0;
    v[0] = a2[0];
    v[1] = a2[1] - 0x64000;
    v[2] = a2[2];
    w[0] = a2[0];
    w[1] = a2[1] + 0x64000;
    w[2] = a2[2];
    if (func_8009A5D0(v, w, &a1->f1C, 0x1F800000) <= 0x7FFFFFFE) {
        t = D_800BD0C0;
        a1->f14 = t[0];
        a1->f16 = t[1];
        a1->f18 = t[2];
        a1->f2C = D_800BD0C4;
    } else {
        a1->f1C = a2[0];
        a1->f20 = a2[1];
        a1->f24 = a2[2];
    }
    a0->fC = a1->f20 - 0x42000;
    a0->f8 = a1->f1C;
    a0->f10 = a1->f24;
    a0->f18 = 0;
    a0->f1A = ((u16 *)a2)[9];
    a0->f1C = 0;
    a1->f40 = a0->f18;
    a1->f42 = a0->f1A;
    a1->f44 = a0->f1C;
    func_8006EE38(a0, a1);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80075B04);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80075E08);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007601C);

void func_80076274(void)
{
    int *p = (int *)D_800BD094;

    p[0] = 1;
    p[1] = 1;
    p[2] = 0;
}

void func_80076290(void)
{
    D_800BD094->f0 = 1;
    D_800BD094->f4 = 0x1000000;
    D_800BD094->f8 = 0;
}

void func_800762B0(void)
{
    D_800BD094->f0 = 1;
    D_800BD094->f4 = 0x2000000;
    D_800BD094->f8 = 0;
}

void func_800762D0(void)
{
    D_800BD094->f0 = 0x800;
    D_800BD094->f4 = 4;
    D_800BD094->f8 = 0;
}

void func_800762F0(int arg)
{
    if (arg) {
        Unk800BD094 *p = D_800BD094;
        int f0 = p->f0;
        p->f4 = 2;
        p->f8 = 0;
        p->f0 = f0 | 0x40;
    } else {
        Unk800BD094 *p = D_800BD094;
        int f0 = p->f0;
        p->f4 = 0x400000;
        p->f8 = 0;
        p->f0 = f0 | 0x40;
    }
}

void func_80076338(void)
{
    Unk800BD094 *p = D_800BD094;
    p->f4 = 0x200000;
    p->f8 = 0;
    p->f0 |= 0x40;
}

void func_80076360(int arg)
{
    if (arg == 0)
    {
        D_800BD094->f0 = 0x10;
        D_800BD094->f4 = 0x4000000;
        D_800BD094->f8 = 0;
        *(s16 *)((char *)D_800BD094 + 0x4E) = 0;
        *(s16 *)((char *)D_800BD094 + 0x50) = 0;
    }
    else if (arg == 1)
    {
        D_800BD094->f4 = 0x8000000;
        D_800BD094->f0 |= 0x40;
    }
    else
    {
        D_800BD094->f4 = 0x10000000;
    }
}

void func_800763CC(void)
{
    int a0;

    a0 = D_800BD094->f0;
    D_800BD094->f4 = 0x100000;
    D_800BD094->f8 = 0;
    a0 |= 0x1000;
    D_800BD094->f0 = a0;
    ((void (*)(int))func_800301A8)(a0); /* PROTO: the definition takes no argument */
}

void func_80076408(void)
{
    D_800BD094->f0 = 0x20;
    D_800BD094->f4 = 0x20000000;
    D_800BD094->f8 = 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80076428);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800765B0);

s32 func_80076924(char *arg0, s32 *arg1, s32 arg2, Unk80076924 *arg3)
{
    s32 ret;
    s32 a;
    s32 b;

    func_800765B0(&D_800BCE5C[arg1[0]]->f8, arg1 + 1, arg0 + 8, arg2, arg3);
    a = abs(arg3->f34);
    b = abs(arg3->f36);
    ret = a < 0x16D;
    if (b >= 0x16D) {
        ret = 0;
    }
    if (abs(arg3->f38) >= 0x16D) {
        ret = 0;
    }
    if (abs(arg3->f24) > 0x32000) {
        ret = 0;
    }
    if (abs(arg3->f28) > 0x50000) {
        ret = 0;
    }
    if (abs(arg3->f2C) > 0x96000) {
        ret = 0;
    }
    return ret;
}

int func_80076A38(int *p, int *q) {
    int x = p[0];
    int t = q[6];
    int h = q[8];
    int y = p[2];
    int r = 0;

    if (x < t) r = 1;
    if (t + h < x) r = 1;
    if (y < q[7]) r = 1;
    if (q[7] + q[9] < y) r = 1;
    if (p[1] - q[1] < -0x64000) r = 1;
    return r;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80076AC0);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_800581C4", D_800246E0);

void func_80076B18(s32 arg0, s32 arg1)
{
    /* A local array's initialiser in the original; a struct copy from the
       program's read-only block until the unit owns its read-only data. */
    Unk80024718 tbl = D_800246E0;
    s32 i = arg1 * 2 + arg0;

    if (tbl.v[i] == 8) {
        D_800BD094->f0 = 4;
    }
    if (tbl.v[i] == 0x10) {
        D_800BD094->f0 |= 0x40;
    } else if (tbl.v[i] == 0x20 || tbl.v[i] == 0x40) {
        D_800BD094->f0 |= 0x200;
        D_800BD094->f0 &= ~0x40;
    }
    D_800BD0A0->f0.vx = D_800BCE18->f0.vx;
    D_800BD0A0->f0.vy = D_800BCE18->f0.vy;
    D_800BD0A0->f0.vz = D_800BCE18->f0.vz;
    D_800BD0A0->f10.vx = D_800BCE18->f10.vx;
    D_800BD0A0->f10.vy = D_800BCE18->f10.vy;
    D_800BD0A0->f10.vz = D_800BCE18->f10.vz;
    D_800BD094->f4 = tbl.v[i];
    D_800BD094->f8 = 0;
}

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_800581C4", D_800246F8);

void func_80076C54(s32 arg0, s32 arg1)
{
    /* A local array's initialiser in the original; a struct copy from the
       program's read-only block until the unit owns its read-only data. */
    Unk800246F8 tbl = D_800246F8;
    s32 i = arg1 * 2 + arg0;

    if (tbl.v[i] == 0x100) {
        D_800BD094->f0 = 8;
    }
    if (tbl.v[i] == 0x200 || tbl.v[i] == 0x400 || tbl.v[i] == 0x1000) {
        D_800BD094->f0 |= 0x40;
    } else if (tbl.v[i] == 0x800) {
        D_800BD094->f0 &= ~0x40;
    }
    if (tbl.v[i] == 0x800 || tbl.v[i] == 0x1000) {
        D_800BD094->f0 |= 0x200;
    }
    D_800BD0A0->f0.vx = 0;
    D_800BD0A0->f0.vy = 0;
    D_800BD0A0->f0.vz = 0;
    D_800BD0A0->f10.vx = 0;
    D_800BD0A0->f10.vy = 0;
    D_800BD0A0->f10.vz = 0;
    D_800BD094->f4 = tbl.v[i];
    D_800BD094->f8 = 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80076DBC);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_800581C4", D_80024718);

void func_80076DEC(s32 arg0, s32 arg1)
{
    /* A local array's initialiser in the original; a struct copy from the
       program's read-only block until the unit owns its read-only data. */
    Unk80024718 tbl = D_80024718;
    s32 i = arg1 * 2 + arg0;

    if (tbl.v[i] == 0x4000 || tbl.v[i] == 0x8000) {
        D_800BD094->f52 = -1;
    }
    D_800BD094->f0 = 2;
    if (tbl.v[i] == 0x10000) {
        D_800BD094->f0 |= 0x40;
        if (D_800BD094->f52 >= 0) {
            func_8002DDA8(D_800BD094->f52);
        }
    } else if (tbl.v[i] == 4) {
        func_80076274();
        D_800BD094->f0 |= 0x280;
        if (D_800BD094->f52 >= 0) {
            func_8002DDA8(D_800BD094->f52);
        }
    }
    D_800BD094->f4 = tbl.v[i];
    D_800BD094->f8 = 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80076F04);

void func_80076FA4(void) {
    if ((D_800BD094->f0 & 0x7000) == 0) {
        Unk800BCE4C *q = *D_800BCE5C;
        q->f4E = q->f4E - 1;
        func_80029588();
        func_8006CB44(2);
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80077004);

void func_80077460(char *arg)
{
    char *p;

    p = func_80027608(0xE6, 0xB4, D_800BCE24) + 0xC;
    func_800277F0(p, 0xB4, *(int *)(arg + 0x00), 8);
    func_800277F0(p, 0xBA, *(int *)(arg + 0x50), 8);
    func_800276C8(p, 0xC0, *(int *)(arg + 0x04) >> 12, 0x207);
    func_800276C8(p, 0xC6, *(int *)(arg + 0x08) >> 12, 0x207);
    func_800276C8(p, 0xCC, *(int *)(arg + 0x0C) >> 12, 0x207);
    func_800276C8(p, 0xD2, *(short *)(arg + 0x14), 0x207);
    func_800276C8(p, 0xD8, *(short *)(arg + 0x16), 0x207);
    func_800276C8(p, 0xDE, *(short *)(arg + 0x18), 0x207);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007754C);

void func_80077768(int arg0, int arg1)
{
    int s0 = arg0;
    int s1 = arg1;

    *(short *)(s0 + 0x24) = (short)s1;
    func_800A7138(s1);
    func_8005E7EC(*(short *)(s0 + 0x28), *(short *)(s0 + 0x2A), s1);
}

int func_800777B0(void *arg0, int arg1, int arg2, int arg3, int arg4)
{
    char *p = arg0;
    int a = arg1;
    int b = arg2;
    int c = arg3;

    if (b < a)
        return 0;

    if (a < 1000)
        a = 1000;
    if (a >= 31768)
        a = 31767;

    if (b < 1000)
        b = 1000;
    if (b >= 31768)
        b = 31767;

    func_8005EAB8(a, b, arg4);

    *(short *)(p + 0x28) = a;
    *(short *)(p + 0x2A) = b;

    if (c == 0)
        c = *(short *)(p + 0x24);

    func_80077768((int)p, c);
    return 1;
}

void func_8007786C(Unk800BCE54_28 *arg0)
{
    arg0->f0 |= 0x400;
}

void func_80077880(Unk800BCE54_28 *arg0, s32 arg1, s32 arg2, s32 arg3, SVECTOR *arg4)
{
    arg0->f0 = 0;
    arg0->f24 = arg1;
    arg0->fC4 = 0;
    arg0->fC8 = 0;
    arg0->f1C = -0xA0;
    arg0->f1E = -0x78;
    arg0->f20 = 0x140;
    arg0->f22 = 0xF0;
    arg0->f28 = arg2;
    arg0->f2A = arg3;
    arg0->f2C = arg4->vx << 6;
    arg0->f2E = arg4->vy << 6;
    arg0->f30 = arg4->vz << 6;
    arg0->f4 = 0;
    arg0->f8 = 0xFFB50000;
    arg0->fC = 0;
    arg0->f14 = 0;
    arg0->f16 = 0;
    arg0->f18 = 0;
    arg0->fB4 = 0;
    arg0->fB6 = 0;
    arg0->fB8 = 0;
    arg0->fBC = -1;
    arg0->fC0 = -1;
    arg0->fEC = 0;
    arg0->fF0 = 0;
    arg0->f11C = 0;
    arg0->f11E = 0;
    arg0->f120 = 0;
    arg0->f10C = 0;
    arg0->f110 = 0;
    arg0->f114 = 0;
    arg0->f144 = 0;
    arg0->f146 = 0;
    arg0->f148 = 0;
    arg0->f134 = 0;
    arg0->f138 = 0;
    arg0->f13C = 0;
    arg0->f124 = 0;
    arg0->f128 = 0;
    arg0->f12C = 0;
    arg0->f14C = 0;
    arg0->f150 = 0;
    arg0->f154 = 0;
    arg0->f15C = 0;
    arg0->f15E = 0;
    if (D_800BCE60->f39F != 0) {
        arg0->f50 = 2;
    } else {
        arg0->f50 = 1;
    }
    func_800793C4(arg0, arg0->f50, D_800BCE5C[arg0->fC8]);
}

void func_800779C8(s32 a0, s32 n, short *out)
{
    Unk800BCE4C *p;

    if (n > 0 && ((p = D_800BCE5C[n])->f0 & 0x4000)) {
        func_800317F0(a0, &p->f8, out);
        out[2] = 0;
    } else {
        out[0] = 0;
        out[1] = 0;
        out[2] = 0;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80077A30);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80077DD0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80078234);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007867C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007895C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80078B28);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80078D70);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80078FDC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800791E8);

void func_800793C4(Unk800BCE54_28 *arg0, s32 arg1, Unk800BCE4C *arg2)
{
    s32 sel = -1;
    s32 idx = -1;

    func_8007786C(arg0);
    if (arg1 & 0x401) {
        sel = arg2->f0 & 0x3F;
    }
    if (arg1 & 0xDFF) {
        arg0->f0 &= ~0x3F;
        arg0->f0 |= (arg2->f0 & 0x3F) | 0x100;
        arg0->fC8 = arg2->f0 & 0x3F;
        arg0->f34 = &arg2->f8;
        arg0->f38 = 0;
        arg0->f3C = 0;
        arg0->f40 = 0;
        arg0->f48 = 0;
        arg0->f4A = 0;
        arg0->f4C = 0;
        idx = arg2->f0 & 0x3F;
        arg0->fC8 = idx;
        arg0->fC4 = sel;
    } else {
        arg0->fC4 = idx;
        arg0->f0 &= ~0x100;
    }
    arg0->f50 = arg1;
    arg0->fD0 = 0;
    arg0->fCC = 0;
    arg0->fD4 = 0;
    arg0->fD6 = 0;
    arg0->fD8 = 0;
    arg0->fDC = 0;
    arg0->fE0 = 0;
    arg0->fE4 = 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800794D8);

int func_8007953C(void) {
    return func_800794D8(*(unsigned char *)((char *)D_800BCE60 + 0x39F));
}

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_800581C4", D_8002474C);

void func_80079564(s32 arg0)
{
    Tbl80079564 local;

    local = *(Tbl80079564 *)D_8002474C;
    func_800793C4(D_800BCE54->f28, local.a[arg0], *D_800BCE5C);
    func_80035740(0);
}

void func_800795C8(s32 arg0)
{
    s32 n;
    s32 a;

    if (arg0 != 0) {
        n = 0x100;
        a = 0;
    } else {
        n = 0x80;
        a = 1;
    }
    func_80035740(a);
    func_800793C4(D_800BCE54->f28, n, *D_800BCE5C);
}

void func_8007961C(s32 arg0)
{
    s32 arg1;

    arg0 &= 0x6300;
    if (arg0 != 0) {
        arg1 = 0x400;
    } else {
        if (D_800BCE60->f39F != 0) {
            arg1 = 2;
        } else {
            arg1 = 1;
        }
    }

    func_800793C4(D_800BCE54->f28, arg1, D_800BCE5C[0]);
    func_80035740(1);
}

void func_80079680(void) {
    func_800793C4(D_800BCE54->f28, 0x200, *D_800BCE5C);
    func_80035740(0);
}

void func_800796B8(T_796B8 *p, T2_796B8 *q)
{
    Unk800BCE54_28 *d = D_800BCE54->f28;
    D_796B8 *v;
    T2_796B8 *r;

    d->f10C = p->w0;
    v = (D_796B8 *)&d->f10C;
    v->w4 = p->w4;
    v->w8 = p->w8;
    v->h10 = p->h10;
    v->h12 = p->h12;
    v->h14 = p->h14;

    d->f124 = q->w0;
    r = (T2_796B8 *)&d->f124;
    r->w4 = q->w4;
    r->w8 = q->w8;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80079730);

void func_800797FC(s32 arg0)
{
    Unk800BCE4C **tbl;
    Unk800BCE54_28 *p;
    s32 idx;

    if (~D_800BD094->f0 & 1)
        return;
    if (arg0 < 0)
        return;
    idx = arg0 & 0x3F;
    if (((u8 *)D_800BCE60)[0x39D] == 0)
        return;
    tbl = D_800BCE5C;
    if (~tbl[idx]->f0 & 0x4000)
        return;
    p = D_800BCE54->f28;
    p->fC0 = idx;
    func_800793C4(p, 0x800, tbl[0]);
    func_80035740(0);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800798A8);

void func_800798EC(void) {
    func_800793C4(D_800BCE54->f28, 0x1000, *D_800BCE5C);
    func_80035740(0);
}

void func_80079924(void) {
    func_800793C4(D_800BCE54->f28, 0x2000, *D_800BCE5C);
    func_80035740(0);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007995C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800799D4);

int func_80079AE8(void *arg)
{
    int *p = *(int **)((char *)arg + 8);
    return func_80083F40(p[0], p[1], p[2]) * 8;
}

s32 func_80079B1C(s32 *a0, s16 *a1, s32 *a2) {
    s32 x;
    s32 a;
    s32 b;
    s32 r;
    s32 v0[4];
    s32 v1[4];
    s32 out[4];
    u16 *p;
    u16 *t;

    x = a0[0];
    a = (x >> 23) + 0x80;
    b = a0[2] >> 23;
    t = (u16 *)D_800BCE54->f244.f4;
    b = b + 0x80;
    if (a < 0) {
        a &= 7;
    }
    if (b < 0) {
        b &= 7;
    }
    if (a >= 256) {
        a = (a & 7) + 0xF8;
    }
    if (b >= 256) {
        b = (b & 7) + 0xF8;
    }
    if ((t[a + (b << 8)] & 0x1FF) == 0) {
        if (a1 != 0) {
            a1[0] = 0;
            a1[1] = -0x1000;
            a1[2] = 0;
        }
        return 0;
    }
    v0[0] = x;
    v0[1] = 0xFF448000;
    v0[2] = a0[2];
    v1[0] = a0[0];
    v1[1] = 0;
    v1[2] = a0[2];
    r = func_8009A5D0(v0, v1, out, 0x1F800000);
    if (r <= 0x7FFFFFFE) {
        if (a1 != 0) {
            p = D_800BD0C0;
            a1[0] = p[0];
            a1[1] = p[1];
            a1[2] = p[2];
        }
        if (a2 != 0) {
            *a2 = D_800BD0C4;
        }
        return out[1];
    }
    if (a1 != 0) {
        a1[0] = 0;
        a1[1] = -0x1000;
        a1[2] = 0;
    }
    if (a2 != 0) {
        *a2 = 0;
    }
    return 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80079CB0);

void func_80079CFC(int *min, int *max, int *v)
{
    if (v[0] < min[0]) {
        v[0] = min[0];
    }
    if (v[1] < min[1]) {
        v[1] = min[1];
    }
    if (v[2] < min[2]) {
        v[2] = min[2];
    }
    if (v[0] > max[0]) {
        v[0] = max[0];
    }
    if (v[1] > max[1]) {
        v[1] = max[1];
    }
    if (v[2] > max[2]) {
        v[2] = max[2];
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80079DAC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80079F2C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007A060);

s32 func_8007A0F0(Unk8007A260_A *a0, Unk8007A260 *p, s32 n)
{
    s32 ret = 0;
    s32 a;

    switch (p->f0) {
    case 0:
        p->f1C = 0;
        p->f14 = a0->f0->f10;
        p->f16 = a0->f0->f12;
        p->f18 = a0->f0->f14;
        if (n > 0) {
            a = 0xC;
            if (n < 0xD) {
                a = n >> 1;
            }
            p->f20 = n - a;
        } else {
            a = D_800BCE60->f24 & 0xF;
            p->f20 = a + 0x32;
        }
        func_8007995C(a0, a << 5, &p->f4);
        p->f4 += a0->fC[0] << 6;
        p->f8 += a0->fC[1] << 6;
        p->fC += a0->fC[2] << 6;
        p->f0 = 1;
        break;
    case 1:
        p->f1C++;
        if (p->f1C >= p->f20) {
            if (n > 0) {
                ret = 1;
            } else {
                p->f0 = 0;
            }
        }
    }
    return ret;
}

s32 func_8007A260(Unk8007A260_A *a0, Unk8007A260 *p, s32 n)
{
    s32 ret = 0;
    s32 a;

    switch (p->f0) {
    case 0:
        p->f1C = 0;
        if (n > 0) {
            a = 0x1E;
            if (n < 0x1F) {
                a = n >> 1;
            }
            p->f20 = n - a;
        } else {
            a = D_800BCE60->f24 & 0x1F;
            a += 0x1E;
            p->f20 = a + 0x5A;
        }
        func_8007995C(a0, a << 5, &p->f4);
        p->f4 += a0->fC[0] << 5;
        p->f8 += a0->fC[1] << 5;
        p->fC += a0->fC[2] << 5;
        p->f0 = 1;
    case 1:
        func_8007A060(a0, &p->f4, &p->f4);
        p->f1C++;
        if (p->f1C >= p->f20) {
            if (n > 0) {
                ret = 1;
            } else {
                p->f0 = 0;
            }
        }
    }
    return ret;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007A3B4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007A52C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007A6CC);

int func_8007A8C4(Unk8007A260_A *a0, s32 *a1, s32 a2)
{
    s32 *p;
    s32 t;
    s32 x;
    s32 v;
    int ret;

    v = a1[0];
    ret = 0;
    if (v != 0) {
        if (v != 1)
            return ret;
    } else {
        a1[7] = 0;
        a1[0] = 1;
        if (a2 > 0) {
            a1[8] = a2;
        } else {
            a1[8] = 0xF0;
        }
        a1[10] = func_80079AE8(a0);
        t = *(s32 *)((char *)D_800BCE60 + 0x24);
        a1[9] = t & 0xF;
        if (t & 1) {
            if (a1[10] < 0x4000)
                a1[10] = 0x4000;
        } else {
            if (!(a1[10] > 0x30FFF))
                a1[10] = 0x31000;
        }
    }

    if (a1[9] & 1)
        x = -0x80;
    else
        x = 0x80;
    p = a1 + 1;
    func_800799D4(a0, a1[10], -x, p);
    a1[1] = a1[1] - (a0->fC[0] << 6);
    a1[2] = a1[2] - (a0->fC[1] << 6);
    a1[3] = a1[3] - (a0->fC[2] << 6);
    func_8007A060(a0, p, p);
    if (a1[9] & 8) {
        if (a1[9] & 4)
            *(s16 *)(a1 + 6) = a0->f0->f14;
        else
            *(s16 *)(a1 + 6) = -a0->f0->f14;
    }
    a1[7] = a1[7] + 1;
    if (a2 > 0) {
        if (!(a1[7] < a1[8]))
            ret = 1;
    }
    return ret;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007AAB4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007AC50);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007AE40);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007AFFC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007B438);

int func_8007BC88(int ch, Unk800BD0B0_Msg2 *m)
{
    u32 mask = D_800BD0B0->f0;
    Unk800BD0B0_Chan2 *c;
    Unk800BD0B0_Msg2 *e;
    s32 h;
    if (ch == -1) {
        if (mask == -1) return -1;
        ch = 0;
        while (mask & (1 << ch)) ch++;
        mask |= 1 << ch;
        c = &D_800BD0B0->f4[ch];
        c->f4 = 0;
        c->f0 = 0;
        D_800BD0B0->f0 = mask;
    } else {
        if (~mask & (1 << ch)) return -1;
        c = &D_800BD0B0->f4[ch];
    }
    if (c->f0 - c->f4 >= 0x20) return ch;
    c->f8[c->f0 & 0x1F] = 0;
    c->f88[c->f0 & 0x1F] = 0x5A;
    h = c->f0;
    c->f0 = h + 1;
    e = &c->f108[h & 0x1F];
    e->f0 = m->f0;
    e->f4 = m->f4;
    e->f8 = m->f8;
    e->f10 = m->f10;
    e->f14 = m->f14;
    e->f18 = m->f18;
    e->f20 = m->f20;
    e->f24 = m->f24;
    e->f28 = m->f28;
    e->f30 = m->f30;
    e->f34 = m->f34;
    e->f38 = m->f38;
    return ch;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007BE3C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007BF30);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007C00C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007C9E8);

int func_8007CC6C(int ch, Unk800BD0B0_Msg *m)
{
    u32 mask = D_800BD0B0->f12124;
    Unk800BD0B0_Chan *c;
    Unk800BD0B0_Msg *e;
    s32 h;
    if (ch == -1) {
        if (mask == -1) return -1;
        ch = 0;
        while (mask & (1 << ch)) ch++;
        mask |= 1 << ch;
        c = &D_800BD0B0->f12128[ch];
        c->f4 = 0;
        c->f0 = 0;
        D_800BD0B0->f12124 = mask;
    } else {
        if (~mask & (1 << ch)) return -1;
        c = &D_800BD0B0->f12128[ch];
    }
    if (c->f0 - c->f4 >= 0x20) return ch;
    {
        c->f8[c->f0 & 0x1F] = 0;
        c->f88[c->f0 & 0x1F] = 0x3F;
        h = c->f0;
        c->f0 = h + 1;
        e = &c->f108[h & 0x1F];
        e->f0 = m->f0;
        e->f4 = m->f4;
        e->f8 = m->f8;
        e->f10 = m->f10;
        e->f14 = m->f14;
        e->f18 = m->f18;
    }
    return ch;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007CDF8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007CEB0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007CFA4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007D7E0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007DA1C);

void func_8007DA98(void)
{
    D_800BD0B0 = func_80027410(0x1C248);
    func_8007DA1C();
}

void func_8007DAC8(void) {
    func_8007C9E8();
    func_8007BF30();
    func_8007D7E0();
    func_8007CEB0();
}

int func_8007DB00(int arg0)
{
    return func_8007CFA4(arg0, func_8007C00C(arg0));
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007DB30);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007DBC4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007DC3C);

void func_8007DD58(int *a0, char *a1)
{
    unsigned int v = *a0;

    if ((v >> 7) & 3)
        return;

    a1 += (v >> 4) & 0x7E0;

    *(int *)(a1 + 0x8) = (a0[1] >> 12) << 12;
    *(int *)(a1 + 0xC) = (a0[2] >> 12) << 12;
    *(int *)(a1 + 0x10) = (a0[3] >> 12) << 12;

    *(short *)(a1 + 0x18) = (a0[1] << 20) >> 18;
    *(short *)(a1 + 0x1A) = (a0[2] << 20) >> 18;
    *(short *)(a1 + 0x1C) = (a0[3] << 20) >> 18;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007DDF4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007DE64);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007DF28);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007DFC4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007E1CC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007E2B0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007E530);

s32 func_8007E5BC(Unk800BCE4C *arg0, Unk800BCE4C *arg1)
{
    s32 ret;
    s32 x0, y0, z0;
    s32 x1, y1, z1;

    x0 = *(s16 *)&arg0->f4;
    x1 = *(s16 *)&arg1->f4;
    ret = (arg0->f0 & 0x14000) != (arg1->f0 & 0x14000);
    if (x0 != x1) {
        ret |= 4;
    }
    if (arg1->f5 & 4) {
        x0 = (s16)arg0->f6;
        x1 = (s16)arg1->f6;
        if (x0 != x1) {
            ret |= 8;
        }
    }
    x0 = arg0->f8.vx;
    y0 = arg0->f8.vy;
    z0 = arg0->f8.vz;
    x1 = arg1->f8.vx;
    y1 = arg1->f8.vy;
    z1 = arg1->f8.vz;
    x0 >>= 12;
    y0 >>= 12;
    z0 >>= 12;
    x1 >>= 12;
    y1 >>= 12;
    z1 >>= 12;
    if (x0 != x1) {
        ret |= 0x10;
    }
    if (y0 != y1) {
        ret |= 0x10;
    }
    if (z0 != z1) {
        ret |= 0x10;
    }
    x0 = arg0->f18.vx >> 2;
    y0 = arg0->f18.vy >> 2;
    z0 = arg0->f18.vz >> 2;
    x1 = arg1->f18.vx >> 2;
    y1 = arg1->f18.vy >> 2;
    z1 = arg1->f18.vz >> 2;
    if (x0 != x1) {
        ret |= 0x10;
    }
    if (y0 != y1) {
        ret |= 0x10;
    }
    if (z0 != z1) {
        ret |= 0x10;
    }
    return ret;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007E6D8);

void func_8007E720(void)
{
    Unk800BD0B8_818 *s4;
    Unk800BD0B8_818 *s1;
    u32 fl;
    s32 r;
    s32 i;

    for (i = 0; i < 0x40; i++) {
        r = 0;
        s1 = (Unk800BD0B8_818 *)D_800BCE5C[i];
        s4 = (Unk800BD0B8_818 *)((char *)D_800BD0B8 + 0x818 + i * 0x20);
        if (i == (D_800BD0B8->f184C & 0x3F)) {
            r = (u32)~D_800BD0B8->f184C >> 31;
        }
        if ((s4->f0 & 0x14000) == 0x14000 || (s1->f0 & 0x14000) == 0x14000 || r) {
            r = func_8007E5BC((Unk800BCE4C *)s4, (Unk800BCE4C *)s1);
            fl = s1->f0;
            if ((~fl & 0x2000) && (~r & 1)) {
                continue;
            }
            if (r & 1) {
                func_8007DFC4(1, i, (fl & 0x14000) == 0x14000, 0);
            }
            if (r & 4) {
                func_8007DFC4(2, i, s1->f4, s1->f5);
            }
            if (r & 8) {
                func_8007DFC4(3, i, s1->f6, 0);
            }
            if (r & 0x10) {
                func_8007E1CC(0, i, s1->f8);
            }
        }
        func_8007E6D8(s1, s4);
    }
}

void func_8007E890(int arg)
{
    D_800BD0B8->f184C = arg;
    func_8007DFC4(4, arg, 0, 0);
}

void func_8007E8C4(void *a, int b, int c, int d)
{
    func_8007E2B0(0, a, b, c, d);
}

void func_8007E900(void *a0)
{
    func_8007E2B0(1, a0, 0, 0, 0);
}

void func_8007E930(int a0, void *a1, int a2)
{
    func_8007E2B0(2, (void *)a0, (int)a1, a2, 0);
}

void func_8007E968(void *a0)
{
    func_8007E2B0(3, a0, 0, 0, 0);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007E998);

int func_8007EB30(void)
{
    return func_8007E530();
}

void func_8007EB50(int *arg) {
    int a2 = arg[0];
    unsigned char a0 = *(unsigned char *)((char *)arg + 4);
    unsigned char a1 = *(unsigned char *)((char *)arg + 5);
    func_8005E460(a0, a1, ((unsigned)a2) >> 23);
}

int func_8007EB80(void *arg) {
    unsigned int a2 = *(unsigned int *)arg;
    unsigned char a0 = ((unsigned char *)arg)[4];
    unsigned char a1 = ((unsigned char *)arg)[5];
    return func_8005E460(a0, a1, (a2 >> 14) & 0x1FF);
}

int *func_8007EBB4(int *p, int *out, int flag)
{
    unsigned w;
    int *s1;

    *out = 0;
    w = *p;
    s1 = p;

    switch ((w >> 4) & 7) {
    case 0:
        if (((w >> 7) & 7) == 0) {
            *out = 1;
        }
        break;
    case 4:
        if (flag) {
            func_8007EB50(p);
        } else {
            func_8007EB80(p);
        }
        break;
    default:
        break;
    }

    return p + (*s1 & 0xF);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007EC54);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007ECE8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007ED9C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007EEAC);

void func_8007EFBC(int a0, int a1)
{
    struct BF *p;

    p = func_8007DF28(1);
    p->a = 1;
    p->b = 3;
    p->c = 0;
    p->d = a0;
    p->e = a1;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007F048);

void func_8007F0F8(void)
{
    int i;
    int s2;
    int s3;
    int *p;
    int *b;

    b = (int *)D_800BD0B8;
    i = 0;
    if (b[0] == 0) {
        s3 = 0x818;
        s2 = 0x18;
        b[3] = b[4] = b[1];
        for (; i < 0x40; i++) {
            p = (int *)D_800BCE5C[i];
            func_8002759C((int *)((char *)D_800BD0B8 + s2), p, 8);
            s2 += 0x20;
            func_8002759C((int *)((char *)D_800BD0B8 + s3), p, 8);
            s3 += 0x20;
        }
    }
    func_8007E720();
    func_8007DFC4(0, 0, 0, 0);
    b = (int *)D_800BD0B8;
    b[0] = b[0] + 1;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007F1D4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007F298);

void func_8007F448(void)
{
    s16 *p;
    s32 i;
    s32 off;
    s32 k;

    func_8002937C();
    D_800BCE60->f0 |= 0x10000000;
    if (D_800BCE60->f3A5 != 0) {
        i = func_80056964((char *)(s32)D_800BCE60->f38C);
        p = D_800B2334[i];
        if (func_8002CB58(*p) == 0) {
            k = (s16)D_800BCE60->f38C % 6;
            k += 1;
            p = (s16 *)&D_800B4334[k];
        }
        func_8002C8D8(p, 0, 0);
    } else {
        func_8002C8D8(D_800B4334, 0, 0);
    }
    func_8006C530();
    func_80079680();
    i = 0;
    off = 0x1850;
    for (; i < 0x40; i++) {
        func_8002759C((int *)((char *)D_800BD0B8 + off), (int *)D_800BCE5C[i], 8);
        off += 0x20;
    }
    func_8007F298();
    func_8007EC54(0);
    D_800BCE54->f0 &= ~0x10000000;
    func_80032F18(0x100, D_800BCE54->f8);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007F5B4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007F808);

void func_8007F8E4(void)
{
    s32 r;
    s32 t;
    char *p;

    t = D_800BCE54->f4;
    if (t == 0x80) {
        func_8007F448();
    } else if (t == 0x200) {
        func_8007F808();
    } else {
        r = func_8007F5B4();
        p = (char *)D_800BCE60;
        if (*(u8 *)(p + 0x3A5) != 0) {
            if ((*(s32 *)(p + 0x12C) & 0x10) || r == 1) {
                goto call; /* FAKE(goto): shares the 0x40 branch's call */
            }
        } else if (*(s32 *)(p + 0x12C) & 0x40) {
        call:
            func_80032F18(0x200, D_800BCE54->f8);
        } else if (r == 1) {
            func_80079680();
            func_8007F298();
            func_8007EC54(0);
        }
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8007F9CC);
