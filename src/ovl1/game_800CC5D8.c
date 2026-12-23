#include "common.h"
#include "psyq/string.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(Unk800DDA18) == 0x24, "small font state");
_Static_assert(__builtin_offsetof(Unk800DDA18, sprite) == 8, "sprite cursor");
_Static_assert(__builtin_offsetof(Unk800DDA18, drawMode) == 0x14, "draw mode cursor");
_Static_assert(sizeof(Unk800DD9D0) == 0xE4, "menu allocation");
_Static_assert(__builtin_offsetof(Unk800DD9D0, ranks) == 0x94, "mission ranks");
_Static_assert(__builtin_offsetof(Unk800BCE60, f95C.bestRank) == 0xC1C, "rank table");
#endif
extern Unk800BCE48 *D_800BCE48;
extern Unk800BCE50 *D_800BCE50;
extern Unk800DD9DC *volatile D_800DD9DC;
extern char initialMenuScript[];
extern Unk800DDA18 *D_800DDA18;
extern MenuKey lowerKeys[51];
extern MenuKey upperKeys[51];
extern u32 menuArenaCursor;
extern u32 menuArenaLast;
extern u32 menuArenaBase;
extern u32 menuArenaUsed;
extern char *D_800DDA30;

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
    initMenuAudio();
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
    D_800DD9D0->pages[0] = lowerKeys;
    D_800DD9D0->pages[1] = upperKeys;
    D_800DD9D0->f5C = 0;
    D_800DD9D0->f5B = 0;
    D_800DD9D0->fD0 = 0;
    D_800DD9D0->fD1 = 1;
    D_800BCE60->f95C.f15 = 0;
    allocateCardBuffers();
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
    beginMenuOrderingTable(ot + 1);
    beginMenuText(func_800DA6FC() + 1);
    func_800D7C40(0x32, 0x12C);
    func_800D7C60(0x40, 0x40, 0x40);
    if (D_800DD9D0->f18 != 0) {
        func_800D5F6C();
    }
    func_800DCAA4();
    if (menuGroups[D_800DD9D0->fC] != 0) {
        menuGroups[D_800DD9D0->fC][D_800DD9D0->fE]();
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

u8 *sortMissionRanks(u8 *buf)
{
    /* Ranks are 1 through 5. Zero is an empty record. */
    int counts[6];
    int i, out, best, rank;

    for (i = 5; i >= 0; i--)
        counts[i] = 0;
    for (i = 1; i < 0x38; i++) {
        if (i == 0x13 || i == 0x31 || i == 0x36)
            continue;
        rank = D_800BCE60->f95C.bestRank[0][i];
        best = 5;
        if (rank)
            best = rank;
        rank = D_800BCE60->f95C.bestRank[1][i];
        if (rank && rank < best)
            best = rank;
        rank = D_800BCE60->f95C.bestRank[2][i];
        if (rank && rank < best)
            best = rank;
        counts[best]++;
    }

    out = 0;
    for (i = 0; i < counts[1]; ) {
        i++;
        buf[out] = 1;
        out++;
    }
    for (i = 0; i < counts[2]; ) {
        i++;
        buf[out] = 2;
        out++;
    }
    for (i = 0; i < counts[3]; ) {
        i++;
        buf[out] = 3;
        out++;
    }
    for (i = 0; i < counts[4]; ) {
        i++;
        buf[out] = 4;
        out++;
    }
    for (i = 0; i < counts[5]; ) {
        i++;
        buf[out] = 5;
        out++;
    }
    while (out < 0x34) {
        buf[out] = 5;
        out++;
    }
    return buf;
}

TILE *drawRankPulse(u_long *ot, TILE *p)
{
    s32 t;
    s16 r, g, b;

    setTile(p);
    p->x0 = 0x6E;
    p->y0 = 0xE5;
    p->w = 8;
    p->h = 16;
    t = abs(D_800BCE60->f20 % 120 - 60);
    r = t * -29 / 60 + 0xE5;
    g = t * -132 / 60 + 0xE4;
    b = t * -198 / 60 + 0xDE;
    p->r0 = r;
    p->g0 = g;
    p->b0 = b;
    addPrim(ot, p);
    return p + 1;
}

void func_800CCC90(void)
{
    Unk800DD9D0 *p;
    int i, n;

    p = D_800DD9D0;
    p->f48 = 0;
    p->f10 = 0;
    p->fE = 1;
    func_800DA828(1);
    D_800BCE48->f0 |= 8;
    D_800BCE48->f10 = 0xE5;
    D_800BCE48->f11 = 0xE4;
    D_800BCE48->f12 = 0xDE;
    sortMissionRanks(D_800DD9D0->ranks);
    i = 0;
    do {
        n = i + 1;
        func_800DA9A8(n, D_800DD9D0->ranks[i]);
        i = n;
    } while (i < 0x34);
}

void updateRankDisplay(void)
{
    int i;

    drawRankPulse(D_800BCE60->f8, D_800DD9D0->f8);
    if (D_800BCE60->input.fC & 0x40) {
        D_800DD9D0->fC = 2;
        D_800DD9D0->fE = 0;
        D_800DD9D0->f10 = 0;
        D_800BCE48->f0 |= 8;
        D_800BCE48->f10 = 0;
        D_800BCE48->f11 = 0x70;
        D_800BCE48->f12 = 0x78;
        func_8002DB4C(0x58);
        i = 1;
        do {
            func_800DA9A8(i, 0);
            i++;
        } while (i < 0x38);
        D_800DD9D0->f78 = 0;
    } else {
        D_800DD9D0->f78 = D_800DD9D0->f78 + 1;
    }
}

int func_800CCE38(int **pp, int **out) {
    int *a = *pp;
    int n = *a;
    int i;

    for (i = 0; i < *a; i++) {
        out[i] = a + a[i + 1] / 4;
    }
    return n;
}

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
    D_800DD9DC->f24 = (s32)relocateOffsetList(initialMenuScript);
    if (D_800BCE60->f95C.f10 & 2) {
        func_800DA828(1);
    } else {
        func_800DA828(0);
    }
    func_800D80C0();
    D_800BCE50->f60 = 0x70;
    t = (s32)func_80027410(func_8002C63C(&D_800BCE50->f60, 1));
    D_800BCE60->f44 = 1;
    func_8002C82C(&D_800BCE50->f60, 1, t, D_8009B904);
    D_800DD9D0->f48 = 0x78;
    return 0x04000000;
}

int func_800CCFA4(void)
{
    char *s0;

    s0 = (char *)relocateOffsetList((char *)D_800BCE50->f60);
    loadSampleBank(*(char **)(s0 + 0x20));
    func_8002DA94();
    *(s32 *)D_800DD9DC = *(s32 *)*(s32 *)s0;
    D_800DD9DC->f24 = (s32)relocateOffsetList(*(char **)s0);
    buildCardHeader((s32 **)(s0 + 4), *(s32 **)(s0 + 8));
    func_800D8BA8(*(int **)(s0 + 0x10));
    func_800D8CEC(*(s32 *)(s0 + 0x18));
    func_80027538(*(s32 *)(s0 + 0x10));
    func_800DA418(*(s32 *)(s0 + 0xC));
    *(s32 *)((char *)D_800BCE60 + 0x96C) &= ~2;
    return 0x04000000;
}

s32 func_800CD07C(void)
{
    D_800DD9D0->f48--;
    if (D_800BCE60->f44 == 0) {
        if (!(D_800BCE60->f95C.f10 & 2) || (D_800BCE60->input.fC & 0x10) || D_800DD9D0->f48 < 0) {
            return func_800CCFA4();
        }
    }
    beginMenuText(D_800BCE60->f8);
    func_800D7D08(7);
    func_800D7C88(-1);
    func_800D7CE4(1, 1, 1);
    func_800D7CD4(1);
    func_800D7C60(0x18, 0xB8, 0xD0);
    if (D_800BCE60->f95C.f10 & 2) {
        func_800D7C40(0xE9, 0x91);
        func_800D8AA0("LOG OUT");
    }
    beginMenuOrderingTable(D_800BCE60->f8);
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
            SetDrawMode(m, 0, 0, getTPage(0, 0, 704, 256), 0);
            m++;
        }
    }
}

extern u8 menuGlyphAdvances[92];

typedef struct {
    u8 r, g, b;
} MenuTextColor;

/* Small-font text at (x, y). flags: 1 proportional, 2 pulsing, 4 a bright run sweeping in, 8 one dark letter sweeping. */
void drawSmallMenuText(s32 x, s32 y, u8 *str, u_long *ot, MenuTextColor col, u8 flags)
{
    MenuTextColor c;
    s16 n;
    s16 len;
    u8 px;
    u8 line;
    s32 ch;

    n = 0;
    len = strlen((char *)str);
    px = 0;
    line = 0;

    while ((ch = *str) != 0) {
        if (ch == '\n') {
            px = 0;
            line++;
            str++;
            continue;
        }
        if ((u32)(ch - 0x21) >= 0x5A) {
            *str = ' ';
        }
        if (*str == ' ') {
            if (flags & 1) {
                px += 4;
            } else {
                px += 6;
            }
        } else {
            c.r = col.r;
            c.g = col.g;
            c.b = col.b;
            if (flags & 2) {
                c.r = col.r + abs(D_800DDA18->f20 % 120 - 60) * col.r / 60 - col.r / 2;
                c.g = col.g + abs(D_800DDA18->f20 % 120 - 60) * col.g / 60 - col.g / 2;
                c.b = col.b + abs(D_800DDA18->f20 % 120 - 60) * col.b / 60 - col.b / 2;
            }
            if (flags & 4) {
                if (n < D_800DDA18->f20 / 4 % (len + 4)) {
                    c.r = col.r * 2;
                    c.g = col.g * 2;
                    c.b = col.b * 2;
                } else {
                    c.r = col.r / 4;
                    c.g = col.g / 4;
                    c.b = col.b / 4;
                }
            }
            if (flags & 8) {
                if (n == D_800DDA18->f20 / 5 % (len + 4)) {
                    c.r = col.r / 4;
                    c.g = col.g / 4;
                    c.b = col.b / 4;
                } else {
                    c.r = col.r * 2;
                    c.g = col.g * 2;
                    c.b = col.b * 2;
                }
            }
            D_800DDA18->sprite->r0 = c.r;
            D_800DDA18->sprite->g0 = c.g;
            D_800DDA18->sprite->b0 = c.b;
            D_800DDA18->sprite->x0 = px + x;
            D_800DDA18->sprite->y0 = line + y;
            D_800DDA18->sprite->u0 = (*str - 0x41) % 32 * 8;
            D_800DDA18->sprite->v0 = (*str - 0x21) / 32 * 14;
            addPrim(ot, D_800DDA18->sprite);
            D_800DDA18->sprite++;
            if (flags & 1) {
                px += menuGlyphAdvances[*str - 0x21];
            } else {
                px += 6;
            }
        }
        str++;
        n++;
    }
    addPrim(ot, D_800DDA18->drawMode);
    D_800DDA18->drawMode++;
}

void func_800CD8C8(void) {
    int *p = (int *)D_800BCE60;
    Unk800DDA18 *q = D_800DDA18;
    DR_MODE *b;

    q->sprite = q->f0[p[1]];
    b = q->fC[p[1]];
    q->f20 = q->f20 + 1;
    q->drawMode = b;
}

void resetMenuArena(u32 base)
{
    menuArenaCursor = base;
    menuArenaBase = base;
    menuArenaUsed = 0;
}

u32 allocMenuBytes(unsigned int size)
{
    unsigned int words;
    u32 previous;

    previous = menuArenaCursor;
    menuArenaLast = previous;
    words = size + 3;
    words >>= 2;
    menuArenaCursor += words * 4;
    menuArenaUsed += words * 4;
    return menuArenaLast;
}

u32 menuBytesUsed(void)
{
    return menuArenaUsed;
}

void releaseMenuBytes(unsigned size)
{
    unsigned t = (size + 3) >> 2;
    menuArenaUsed = menuArenaUsed - t * 4;
    menuArenaCursor = menuArenaCursor - t * 4;
}

void func_800CD9A8(void)
{
    MenuGradient gradient;
    u_long *ot;
    Unk800DD9D0_7C *p;

    D_800DD9D0->fE = 1;
    D_800DD9D0->f48 = 0;
    D_800DD9D0->f5E = 0;
    if (D_800DD9D0->f18 == 0) {
        func_800D56E0();
        resetCardPorts();
    }
    D_800DD9D0->f18 = 1;
    func_800DA838(1, 1, 0, 0x3C);
    func_800DA838(3, 1, 0, 0x3C);
    func_800DA838(0xF, 1, 0, 0x3C);
    ot = func_800DA6FC();
    gradient.quad.x0 = 0x10A;
    gradient.quad.y0 = 0x1C;
    gradient.quad.x1 = 0x137;
    gradient.quad.y1 = 0x1C;
    gradient.quad.x2 = 0x10A;
    gradient.quad.y2 = 0x94;
    gradient.quad.x3 = 0x137;
    gradient.quad.y3 = 0x94;
    gradient.quad.semi = 0;
    gradient.quad.r0 = 0;
    gradient.quad.g0 = 0x70;
    gradient.quad.b0 = 0x78;
    gradient.quad.r1 = 0;
    gradient.quad.g1 = 0x70;
    gradient.quad.b1 = 0x78;
    gradient.quad.r2 = 0;
    gradient.quad.g2 = 0x70;
    gradient.quad.b2 = 0x78;
    gradient.quad.r3 = 0;
    gradient.quad.g3 = 0x70;
    gradient.quad.b3 = 0x78;
    D_800DD9D0->f8 = func_800D94C4(&gradient.quad, D_800DD9D0->f8, ot + 14);
    if (D_800BCE60->input.f4 & 0x10) {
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

void updateIntroMenu(void)
{
    MenuGradient gradient;
    s32 card0, card1;
    s32 thirdEnabled;
    u_long *ot;
    s32 i, j;
    s32 t;
    s32 phase;
    s32 inputPhase;
    s32 previous;

    card0 = func_800D3D90(0);
    card1 = func_800D3D90(1);
    ot = func_800DA6FC();
    thirdEnabled = D_800BCE60->f95C.f8 & 1;
    gradient.quad.semi = 0;
    gradient.quad.r0 = 0;
    gradient.quad.g0 = 0x70;
    gradient.quad.b0 = 0x78;
    gradient.quad.r1 = 0;
    gradient.quad.g1 = 0x70;
    gradient.quad.b1 = 0x78;
    gradient.quad.r2 = 0;
    gradient.quad.g2 = 0x70;
    gradient.quad.b2 = 0x78;
    if (D_800DD9D0->f5E < 30) {
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 5; j++) {
                t = (j + i) * 2 - (D_800DD9D0->f5E - 30);
                if (t >= 0) {
                    gradient.quad.x0 = 0x113 + j * 9 - t;
                    gradient.quad.y0 = 100 - i * 18;
                    gradient.quad.x1 = 0x113 + j * 9;
                    gradient.quad.y1 = 100 - i * 18;
                    gradient.quad.x2 = 0x113 + j * 9;
                    gradient.quad.y2 = 100 - i * 18 + t * 2;
                    D_800DD9D0->f8 = func_800D9624(&gradient.quad, D_800DD9D0->f8, ot + 14);
                }
            }
        }
        D_800DD9D0->f5E++;
    }
    D_800DD9D0->f8 = func_800D9A08(0x46, 0x19A, (D_800BCE60->f20 % 64) << 6, D_800DD9D0->f8);
    phase = func_800DA898(1);
    if ((D_800BCE60->input.fC & 0x10) || phase == 0) {
        if (phase == 1 || phase == 2) {
            func_800DA838(1, 3, -1, -1);
            func_800DA838(3, 3, -1, -1);
            func_800DA838(8, 3, -1, -1);
            func_8002DB4C(0x59);
        } else {
            func_800DA838(1, 0, 0, 0);
            func_800DA838(3, 0, 0, 0);
            func_800DA838(8, 0, 0, 0);
            if (D_800DD9D0->f59 != 2) {
                D_800DD9D0->fC = D_800DD9D0->f59 + 3;
                D_800DD9D0->fE = 0;
                D_800DD9D0->f10 = 0;
            } else {
                D_800DD9D0->fE++;
            }
        }
    } else if (D_800BCE60->input.fC & 0x20) {
        D_800DD9D0->fC = 1;
        D_800DD9D0->fE = 0;
        D_800DD9D0->f78 = 0;
        func_8002DB4C(0x3B);
        func_8002C6A8(0, 0);
        D_800DD9D0->f18 = 0;
        func_800D58B0();
        resetCardPorts();
        return;
    }
    previous = D_800DD9D0->f59;
    inputPhase = func_800DA898(1);
    if ((D_800BCE60->input.fC & 2) && inputPhase == 2) {
        if (D_800DD9D0->f59 < 2) {
            D_800DD9D0->f59++;
        } else {
            D_800DD9D0->f59 = 0;
        }
        if (D_800DD9D0->f59 == 1 && card0 != 5 && card1 != 5 && inputPhase == 2) {
            D_800DD9D0->f59 = 2;
        }
        if (D_800DD9D0->f59 == 2 && thirdEnabled == 0) {
            D_800DD9D0->f59 = 0;
        }
    }
    if ((D_800BCE60->input.fC & 1) && inputPhase == 2) {
        if (D_800DD9D0->f59 != 0) {
            D_800DD9D0->f59--;
        } else {
            D_800DD9D0->f59 = 2;
        }
        if (D_800DD9D0->f59 == 2 && thirdEnabled == 0) {
            D_800DD9D0->f59--;
        }
        if (D_800DD9D0->f59 == 1 && card0 != 5 && card1 != 5 && inputPhase == 2) {
            D_800DD9D0->f59 = 0;
        }
    }
    if (D_800DD9D0->f59 != previous) {
        func_8002DB4C(0x3D);
    }
    if (D_800DD9D0->f59 == 1 && card0 != 5 && card1 != 5 && func_800DA898(1) == 2) {
        D_800DD9D0->f59 = 0;
    }
    if (D_800DD9D0->f59 == 0) {
        func_800DA9A8(6, 0);
    } else {
        func_800DA9A8(6, 1);
    }
    if (card0 != 5 && card1 != 5) {
        func_800DA9A8(7, 2);
    } else if (D_800DD9D0->f59 == 1) {
        func_800DA9A8(7, 0);
    } else {
        func_800DA9A8(7, 1);
    }
    if (thirdEnabled == 0) {
        func_800DA9A8(8, 2);
    } else if (D_800DD9D0->f59 == 2) {
        func_800DA9A8(8, 0);
    } else {
        func_800DA9A8(8, 1);
    }
    func_800DA9A8(1, 1);
    D_800DD9D0->f48++;
    if (D_800BCE60->input.f4 & 0x10) {
        func_800DA9A8(5, 1);
    } else {
        func_800DA9A8(5, 0);
    }
    if (func_8002CB58(D_800DD9D0->f7C.f0) == 1 && D_800DD9D0->fC == 2 && func_8002C580(1) == 0) {
        func_8002C8D8(&D_800DD9D0->f7C, 1, 0);
    }
}

void func_800CE24C(void)
{
    char *a;
    char *b;

    a = *(char **)&D_800DD9D0;
    b = *(char * volatile *)&D_800BCE60;
    *(short *)(a + 0xE) = *(unsigned short *)(a + 0xE) + 1;
    *(int *)(a + 0xE0) = 0;
    func_800DA4F4(*(short *)(b + 0x38C));
}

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
        q->bestFrames[0][i] = 0x8CA0;
        q->bestFrames[1][i] = 0x8CA0;
        q->bestFrames[2][i] = 0x8CA0;
        q->bestFrames[3][i] = 0x8CA0;
        q->lastFrames[i] = 0x8CA0;
    }
    for (i = 0; i < 0x3C; i++) {
        q->bestRank[0][i] = 0;
        q->bestRank[1][i] = 0;
        q->bestRank[2][i] = 0;
        q->bestRank[3][i] = 0;
        q->lastRank[i] = 0;
    }
    /* This path clears only 60 of the 80 saved values. */
    for (i = 0; i < 0x3C; i++) {
        q->detailStatus[i] = 0;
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

void func_800CE518(void)
{
    Unk800DD9D0 *p = D_800DD9D0;

    p->f4E++;
    p->f10 = 0;
    p->f48 = 0;
    func_800DA77C(0xB);
    func_800DA77C(6);
    func_800DA828(0x85E);
    func_800DA838(0xF, 1, 0, 0x3C);
    func_800DA9A8(1, 0xF);
    func_800DA9A8(4, 0x16);
    func_800DBF6C(0x6F, 0x96, 1, 1);
    func_800DA49C(0xE);
}

/* Name entry: the cursor f5B runs over rows 0-13, 14-26, 27-38, 39-49 and the two keys 50, 51. */
void func_800CE5AC(void)
{
    char *name;
    s32 len;

    func_800DA9A8(2, D_800DD9D0->f5B);
    name = func_800D5970(0);
    len = strlen(name);
    if (D_800BCE60->input.f10 & 8) {
        if (D_800DD9D0->f5B < 14) {
            if (D_800DD9D0->f5B == 13) {
                D_800DD9D0->f5B = 0;
            } else {
                D_800DD9D0->f5B++;
            }
        } else if (D_800DD9D0->f5B < 27) {
            if (D_800DD9D0->f5B == 26) {
                D_800DD9D0->f5B = 14;
            } else {
                D_800DD9D0->f5B++;
            }
        } else if (D_800DD9D0->f5B < 39) {
            if (D_800DD9D0->f5B == 38) {
                D_800DD9D0->f5B = 26;
            } else {
                D_800DD9D0->f5B++;
            }
        } else if (D_800DD9D0->f5B < 50) {
            if (D_800DD9D0->f5B == 49) {
                D_800DD9D0->f5B = 39;
            } else {
                D_800DD9D0->f5B++;
            }
        } else if (D_800DD9D0->f5B < 52) {
            if (D_800DD9D0->f5B == 51) {
                D_800DD9D0->f5B = 50;
            } else {
                D_800DD9D0->f5B++;
            }
        }
        func_8002DB4C(0x3D);
    } else if (D_800BCE60->input.f10 & 4) {
        if (D_800DD9D0->f5B < 14) {
            if (D_800DD9D0->f5B == 0) {
                D_800DD9D0->f5B = 13;
            } else {
                D_800DD9D0->f5B--;
            }
        } else if (D_800DD9D0->f5B < 27) {
            if (D_800DD9D0->f5B == 14) {
                D_800DD9D0->f5B = 26;
            } else {
                D_800DD9D0->f5B--;
            }
        } else if (D_800DD9D0->f5B < 39) {
            if (D_800DD9D0->f5B == 27) {
                D_800DD9D0->f5B = 26;
            } else {
                D_800DD9D0->f5B--;
            }
        } else if (D_800DD9D0->f5B < 50) {
            if (D_800DD9D0->f5B == 39) {
                D_800DD9D0->f5B = 49;
            } else {
                D_800DD9D0->f5B--;
            }
        } else if (D_800DD9D0->f5B < 52) {
            if (D_800DD9D0->f5B == 50) {
                D_800DD9D0->f5B = 51;
            } else {
                D_800DD9D0->f5B--;
            }
        }
        func_8002DB4C(0x3D);
    } else if (D_800BCE60->input.f10 & 2) {
        if (D_800DD9D0->f5B < 14) {
            if (D_800DD9D0->f5B == 13) {
                D_800DD9D0->f5B += 13;
            } else {
                D_800DD9D0->f5B += 14;
            }
        } else if (D_800DD9D0->f5B < 27) {
            if (D_800DD9D0->f5B == 26) {
                D_800DD9D0->f5B += 23;
            } else {
                D_800DD9D0->f5B += 13;
            }
        } else if (D_800DD9D0->f5B < 39) {
            if (D_800DD9D0->f5B == 38) {
                D_800DD9D0->f5B += 11;
            } else {
                D_800DD9D0->f5B += 12;
            }
        } else if (D_800DD9D0->f5B < 48) {
            D_800DD9D0->f5B = 50;
        } else if (D_800DD9D0->f5B < 50) {
            D_800DD9D0->f5B = 51;
        } else if (D_800DD9D0->f5B < 51) {
            D_800DD9D0->f5B = 2;
        } else if (D_800DD9D0->f5B < 52) {
            D_800DD9D0->f5B = 9;
        }
        func_8002DB4C(0x3D);
    } else if (D_800BCE60->input.f10 & 1) {
        if (D_800DD9D0->f5B < 9) {
            D_800DD9D0->f5B = 50;
        } else if (D_800DD9D0->f5B < 14) {
            D_800DD9D0->f5B = 51;
        } else if (D_800DD9D0->f5B < 27) {
            D_800DD9D0->f5B -= 14;
        } else if (D_800DD9D0->f5B < 39) {
            D_800DD9D0->f5B -= 13;
        } else if (D_800DD9D0->f5B < 50) {
            D_800DD9D0->f5B -= 12;
        } else if (D_800DD9D0->f5B < 51) {
            D_800DD9D0->f5B = 41;
        } else if (D_800DD9D0->f5B < 52) {
            D_800DD9D0->f5B = 48;
        }
        func_8002DB4C(0x3D);
    } else if (D_800BCE60->input.fC & 0x40) {
        if (len > 0) {
            D_800DD9D0->f4C = 1;
            D_800DD9D0->f4E = 0;
            func_8002DB4C(0x59);
        } else {
            func_8002DB4C(0x30);
        }
    } else if (D_800BCE60->input.fC & 0x300) {
        D_800DD9D0->f5C ^= 1;
        func_8002DB4C(0x2F);
    } else if (D_800BCE60->input.fC & 0x10) {
        switch (D_800DD9D0->f5B) {
        case 13:
            if (len > 0) {
                len--;
                func_8002DB4C(0x2E);
            }
            name[len] = 0;
            break;
        case 26:
            if (len > 0) {
                D_800DD9D0->f4C = 1;
                D_800DD9D0->f4E = 0;
                func_8002DB4C(0x59);
            } else {
                func_8002DB4C(0x30);
            }
            break;
        case 49:
            D_800DD9D0->f5C ^= 1;
            func_8002DB4C(0x2F);
            break;
        case 51:
            D_800DD9D0->f5B = 0;
            D_800DD9D0->fC = 2;
            D_800DD9D0->fE = 0;
            D_800DD9D0->f10 = 0;
            func_800DA77C(7);
            func_800DA77C(9);
            func_800DA828(0xBE);
            func_8002DB4C(0x3B);
            func_80027538((s32)D_800DDA30);
            break;
        default:
            if (len < 8) {
                if (D_800DD9D0->pages[D_800DD9D0->f5C][D_800DD9D0->f5B].label[0] == ' ' && len == 0) {
                    func_8002DB4C(0x30);
                } else {
                    name[len++] = D_800DD9D0->pages[D_800DD9D0->f5C][D_800DD9D0->f5B].label[0];
                    name[len] = 0;
                    func_8002DB4C(0x2F);
                }
            }
            break;
        }
    } else if (D_800BCE60->input.fC & 0x20) {
        if (len > 0) {
            len--;
            func_8002DB4C(0x2E);
            name[len] = 0;
        } else if (D_800DD9D0->f5B != 51) {
            D_800DD9D0->f5B = 51;
            func_8002DB4C(0x3D);
        }
    }
    D_800DD9D0->f48++;
}

void func_800CEB20(void)
{
    unsigned short *p = (unsigned short *)D_800DD9D0;

    p[0x27] = p[0x27] + 1;
    func_800DA77C(0xC);
    func_800DA828(0x105E);
    func_800DA9A8(1, 0x10);
    func_800DA9A8(4, 0x16);
    func_800DBF6C(0x6F, 0x96, 1, 0);
    func_800DA49C(0xE);
}

void func_800CEB90(void)
{
    if (*(s32 *)((char *)D_800BCE60 + 0x128) & 0x10) {
        if (*(s32 *)((char *)D_800BCE60 + 0x12C) & 0x10) {
            char *s;
            D_800DD9D0->f4C = 2;
            D_800DD9D0->f4E = 0;
            s = func_800D5970(0);
            strcpy(D_800BCE60->playerName, s);
            func_800CE3F4();
            *(s32 *)((char *)D_800BCE60 + 0x964) &= ~1;
            func_8002DB4C(0x59);
        }
    }
    if (*(s32 *)((char *)D_800BCE60 + 0x128) & 0x20) {
        if (*(s32 *)((char *)D_800BCE60 + 0x12C) & 0x20) {
            D_800DD9D0->f4C = 0;
            D_800DD9D0->f4E = 0;
            func_8002DB4C(0x3B);
        }
    }
}

void func_800CEC70(void)
{
    Unk800DD9D0 *p;
    int h;

    p = D_800DD9D0;
    h = *(u16 *)((char *)p + 0x4E);
    p->f48 = 0;
    *(u16 *)((char *)p + 0x4E) = h + 1;
    func_800DA77C(10);
    func_800DA828(0x43E);
    func_800DA838(0xF, 1, 0, 0x3C);
    func_800DA9A8(1, 0xB);
    func_800DA9A8(4, 6);
    func_800DBF6C(0x40, 0x32, 1, 0);
    func_800DA49C(0x10);
}

void updateDifficultyMenu(void)
{
    int difficulty, direction, pressed, line, i;

    difficulty = D_800BCE60->difficulty;
    direction = D_800BCE60->input.f10;
    pressed = D_800BCE60->input.fC;
    if (difficulty < 0) {
        difficulty = 0;
    } else if (difficulty >= 3) {
        difficulty = 2;
    }
    func_800D7D08(4);
    func_800D7C60(0x80, 0x80, 0x80);
    func_800D7C88(2);
    func_800D7C40(0x6A, 0xA6);
    func_800D8AA0("easy");
    func_800D7C40(0x6A, 0xDA);
    func_800D8AA0("normal");
    func_800D7C40(0x6A, 0x10E);
    func_800D8AA0("hard");
    if (pressed & 0x20) {
        D_800DD9D0->f4C = 0;
        D_800DD9D0->f4E = 0;
        func_8002DB4C(0x3B);
    } else if (pressed & 0x10) {
        D_800DD9D0->f4C = 3;
        D_800DD9D0->f4E = 0;
        func_8002DB4C(0x59);
    } else if (direction & 3) {
        if (direction & 2) {
            difficulty = (difficulty + 1) % 3;
        }
        if (direction & 1) {
            difficulty = (difficulty + 2) % 3;
        }
        D_800BCE60->difficulty = difficulty;
        func_8002DB4C(0x3D);
    }
    i = 0;
    line = 6;
    do {
        if (i == difficulty)
            func_800DA9A8(line, 0);
        else
            func_800DA9A8(line, 1);
        line++;
        i++;
    } while (i < 3);
    D_800DD9D0->f48 = D_800DD9D0->f48 + 1;
}

void func_800CEECC(void)
{
    s16 v;

    v = D_800DD9D0->f4E;
    *(s32 *)((char *)D_800DD9D0 + 0x50) = 0;
    D_800DD9D0->f48 = 0;
    D_800DD9D0->f4E = v + 1;
    func_800DA77C(0xD);
    func_800DA828(0x2056);
    func_800DA9A8(1, 0x11);
    func_800DA9A8(4, 0x17);
    func_800DBF6C(0x40, 0x32, 1, 0);
    func_800DA49C(0x11);
}

void func_800CEF44(void)
{
    if ((*(s32 *)((char *)D_800BCE60 + 0x128) & 0x10) && (*(s32 *)((char *)D_800BCE60 + 0x12C) & 0x10))
    {
        *(s16 *)((char *)D_800DD9D0 + 0x4C) = 4;
        *(s16 *)((char *)D_800DD9D0 + 0x4E) = 0;
        func_8002DB4C(0x59);
    }
    else if ((*(s32 *)((char *)D_800BCE60 + 0x128) & 0x20) && (*(s32 *)((char *)D_800BCE60 + 0x12C) & 0x20))
    {
        *(s16 *)((char *)D_800DD9D0 + 0x4C) = 7;
        *(s16 *)((char *)D_800DD9D0 + 0x4E) = 0;
        func_8002DB4C(0x3B);
    }
    D_800DD9D0->f48++;
}

void func_800CF004(void)
{
    void *v = D_800DD9D0;

    *(unsigned short *)((char *)v + 0x4E) = *(unsigned short *)((char *)v + 0x4E) + 1;
    *(int *)((char *)v + 0x48) = 0;
    func_800DA77C(0xE);
    func_800DA828(0x4016);
    func_800DA9A8(1, 0x12);
    func_800DBF6C(0x40, 0x32, 1, 0);
    func_800DA49C(0x12);
}

extern void func_8002BD28(s32);
extern void func_8002BD5C(void);
extern s32 func_800DA340(void);
extern s32 soundOptionLine; /* the selected line of the sound options: 0 output mode, 1 and 2 the two volumes */

void func_800CF06C(void)
{
    MenuBox bar;
    s32 pad1[2]; /* FAKE(pad): frame size */
    MenuBox gauge;
    s32 pad2[2]; /* FAKE(pad): frame size */
    u_long *ot;
    s32 v;
    s32 keys;
    s32 level;

    ot = func_800DA6FC();
    level = func_800DA340();
    gauge.x = 0x44;
    gauge.y = 0xE0;
    level = level * 15 / 0x7FFF;
    gauge.w = level * 7;
    gauge.h = 12;
    gauge.r = 0xC8;
    gauge.g = 0xC8;
    gauge.b = 0xC8;
    D_800DD9D0->f8 = drawMenuBox(&gauge, D_800DD9D0->f8, func_800DA6FC());
    if (!(D_800BCE60->f39A & 1)) {
        if (soundOptionLine == 0) {
            func_800DA9A8(6, 0);
        } else {
            func_800DA9A8(6, 1);
        }
    } else {
        func_800DA9A8(6, 2);
    }
    if (D_800BCE60->f39A & 1) {
        if (soundOptionLine == 0) {
            func_800DA9A8(7, 0);
        } else {
            func_800DA9A8(7, 1);
        }
    } else {
        func_800DA9A8(7, 2);
    }
    if (D_800BCE60->f39A & 1) {
        func_8002BD28(1);
    } else {
        func_8002BD28(0);
    }
    func_8002BD5C();

    bar.x = D_800BCE60->f398 * 221 / 255 + 0x45;
    bar.y = 0xE5;
    bar.r = bar.g = bar.b = 0;
    bar.w = 4;
    bar.h = 0x40;
    D_800DD9D0->f8 = drawMenuBox(&bar, D_800DD9D0->f8, ot + 1);
    bar.x = 0x46;
    bar.y = 0xE5;
    if (soundOptionLine == 1) {
        bar.r = 0xC8;
        bar.g = 0xC8;
        bar.b = 0xC8;
    } else {
        bar.r = 8;
        bar.g = 0xC8;
        bar.b = 0xC0;
    }
    bar.w = D_800BCE60->f398 * 221 / 255;
    bar.h = 0x40;
    D_800DD9D0->f8 = drawMenuBox(&bar, D_800DD9D0->f8, ot + 1);

    bar.x = D_800BCE60->f399 * 221 / 255 + 0x45;
    bar.y = 0x133;
    bar.r = bar.g = bar.b = 0;
    bar.w = 4;
    bar.h = 0x40;
    D_800DD9D0->f8 = drawMenuBox(&bar, D_800DD9D0->f8, ot + 1);
    bar.x = 0x46;
    bar.y = 0x133;
    if (soundOptionLine == 2) {
        bar.r = 0xC8;
        bar.g = 0xC8;
        bar.b = 0xC8;
    } else {
        bar.r = 8;
        bar.g = 0xC8;
        bar.b = 0xC0;
    }
    bar.w = D_800BCE60->f399 * 221 / 255;
    bar.h = 0x40;
    D_800DD9D0->f8 = drawMenuBox(&bar, D_800DD9D0->f8, ot + 1);

    if (D_800BCE60->input.f10 & 2) {
        if (soundOptionLine < 2) {
            soundOptionLine++;
        } else {
            soundOptionLine = 0;
        }
        func_8002DB4C(0x3D);
    }
    if (D_800BCE60->input.f10 & 1) {
        if (soundOptionLine > 0) {
            soundOptionLine--;
        } else {
            soundOptionLine = 2;
        }
        func_8002DB4C(0x3D);
    }
    keys = D_800BCE60->input.f10;
    if (keys & 0xC) {
        switch (soundOptionLine) {
        case 0:
            if (keys & 8) {
                if (D_800BCE60->f39A & 1) {
                    D_800BCE60->f39A &= ~1;
                } else {
                    D_800BCE60->f39A |= 1;
                }
            }
            if (keys & 4) {
                if (D_800BCE60->f39A & 1) {
                    D_800BCE60->f39A &= ~1;
                } else {
                    D_800BCE60->f39A |= 1;
                }
            }
            func_8002DB4C(0x3D);
            break;
        case 1:
            v = D_800BCE60->f398;
            if (keys & 8) {
                v += 0x10;
            }
            if (keys & 4) {
                v -= 0x10;
            }
            if (v >= 0x100) {
                v = 0xFF;
            } else if (v < 0) {
                v = 0;
            }
            if (D_800BCE60->f398 != v) {
                func_8002DB4C(0x2E);
                D_800BCE60->f398 = v;
            }
            break;
        case 2:
            v = D_800BCE60->f399;
            if (keys & 8) {
                v += 0x10;
            }
            if (keys & 4) {
                v -= 0x10;
            }
            if (v >= 0x100) {
                v = 0xFF;
            } else if (v < 0) {
                v = 0;
            }
            if (D_800BCE60->f399 != v) {
                func_8002DB4C(0x2E);
                D_800BCE60->f399 = v;
            }
            break;
        }
    }
    if (D_800BCE60->input.fC & 0x10) {
        D_800DD9D0->f4C = 6;
        D_800DD9D0->f4E = 0;
        func_8002DB4C(0x59);
    } else if (D_800BCE60->input.fC & 0x20) {
        D_800DD9D0->f4C = 3;
        D_800DD9D0->f4E = 0;
        func_8002DB4C(0x3B);
    }
    func_800DA9A8(8, 0);
    func_800DA9A8(9, 0);
    func_800DA9A8(10, 0);
    func_800DA9A8(soundOptionLine + 8, 1);
    D_800DD9D0->f48++;
}

void func_800CF750(void)
{
    Unk800DD9D0 *v = D_800DD9D0;

    v->f4E = v->f4E + 1;
    func_800DA77C(0xF);
    func_800DA828(0x8010);
    func_800DA9A8(1, 0x14);
    func_800DBF6C(0x40, 0x32, 0, 0);
    func_800DA49C(0x13);
}

extern int func_800A8EF0(void);


/* Menu step: the pad moves the offset pair at 8 and 0xC of D_800BCE48
 * within limits, a button resets it, then confirm or cancel. */
void func_800CF7B4(void)
{
    s32 dy = 0;
    s32 dx;
    s32 x;
    s32 y;
    s32 pad;

    pad = D_800BCE60->input.f10;
    x = D_800BCE48->screenX;
    y = D_800BCE48->screenY;
    dx = dy;
    if (pad & 0xF) {
        if (pad & 8) {
            dx = x < 12;
        }
        if (pad & 4) {
            if (x >= -11) {
                dx = -1;
            }
        }
        if (pad & 2) {
            if (y < 8) {
                dy = 1;
            }
        }
        if (pad & 1) {
            if (y > 0) {
                dy = -1;
            }
        }
        if (dx != 0 || dy != 0) {
            func_8002DB4C(0x2E);
            D_800BCE48->screenX = x + dx;
            D_800BCE48->screenY = y + dy;
        }
    }
    if (dy == -1) {
        func_800DA9A8(6, 1);
    } else {
        func_800DA9A8(6, 0);
    }
    if (dx == 1) {
        func_800DA9A8(7, 1);
    } else {
        func_800DA9A8(7, 0);
    }
    if (dy == 1) {
        func_800DA9A8(8, 1);
    } else {
        func_800DA9A8(8, 0);
    }
    if (dx == -1) {
        func_800DA9A8(9, 1);
    } else {
        func_800DA9A8(9, 0);
    }
    if (D_800BCE60->input.f4 & 0x10) {
        if (*(s16 *)((char *)D_800BCE60 + 0x68) > 0x80) {
            D_800BCE48->screenX = -2;
            D_800BCE48->screenY = 0;
        }
    } else if (*(u16 *)((char *)D_800BCE60 + 0x60) & 0x1000) {
        D_800BCE48->screenX = -2;
        D_800BCE48->screenY = 0;
        func_8002DB4C(0x30);
    }
    if (func_800A8EF0() == 1) {
        D_800BCE48->f0 |= 2;
    }
    pad = D_800BCE60->input.fC;
    if (pad & 0x30) {
        D_800BCE48->f0 |= 2;
        if (pad & 0x10) {
            D_800DD9D0->f4C = 7;
            D_800DD9D0->f4E = 0;
            func_8002DB4C(0x59);
        } else if (pad & 0x20) {
            D_800DD9D0->f4C = 6;
            D_800DD9D0->f4E = 0;
            func_8002DB4C(0x3B);
        }
    }
}

void func_800CFA34(void)
{
    D_800DD9D0->f4E = D_800DD9D0->f4E + 1;
    func_800DA828(0x10016);
    func_800DA9A8(1, 0x13);
    func_800DBF6C(0x40, 0x32, 1, 0);
    func_800DA49C(0x14);
}

void func_800CFA94(void)
{
    int fl;

    fl = *(s32 *)((char *)D_800BCE60 + 0x12C);
    if (fl & 0x10) {
        Unk800DD9D0 *p = D_800DD9D0;
        char *a = (char *)D_800BCE48;
        p->f4C = 5;
        p->f4E = 0;
        *(u16 *)((char *)p + 0xDC) = *(u16 *)(a + 8);
        *(u16 *)((char *)p + 0xDE) = *(u16 *)(a + 0xC);
        func_8002DB4C(0x59);
    } else if (fl & 0x20) {
        Unk800DD9D0 *p = D_800DD9D0;
        p->f4C = 4;
        p->f4E = 0;
        func_8002DB4C(0x3B);
    }
    func_800DBB30();
}

void func_800CFB2C(void)
{
    UnkLocal *v1;

    v1 = (UnkLocal *)D_800DD9D0;
    v1->f4E = v1->f4E + 1;
    func_800DA77C(0x11);
    func_800DA828(0x20056);
    func_800DA838(2, 3, -1, -1);
    func_800DA9A8(2, 1);
    func_800DA9A8(1, 0x16);
    func_800DA9A8(4, 0x16);
    func_800DBF6C(0x40, 0x32, 1, 0);
    func_800DA49C(0x15);
    *(u8 *)((char *)D_800DD9D0 + 0xD1) = 1;
}

void func_800CFBD0(void)
{
    int v1;
    int v0;
    int a0;

    v1 = *(int *)((char *)D_800BCE60 + 0x12C);
    if (v1 & 0x10)
    {
        a0 = 0x59;
        v1 = (int)D_800DD9D0;
        v0 = 9;
    }
    else if (v1 & 0x20)
    {
        a0 = 0x3B;
        v1 = (int)D_800DD9D0;
        v0 = 8;
    }
    else
    {
        return;
    }
    *(short *)(v1 + 0x4C) = v0;
    *(short *)(v1 + 0x4E) = 0;
    func_8002DB4C(a0);
}

void func_800CFC38(void)
{
    func_800DA9A8(2, 2);
    func_800DA9A8(1, 0x17);
    D_800DD9D0->f4E = D_800DD9D0->f4E + 1;
    func_800DA49C(0x16);
    func_800DA9A8(4, 0x16);
}

void func_800CFC94(void) {
    s32 flags = *(s32 *)((char *)D_800BCE60 + 0x12C);

    if (flags & 0x10) {
        D_800DD9D0->f4C = 0x13;
        D_800DD9D0->f4E = 0;
        resetMenuRecords();
        *(s16 *)((char *)D_800BCE60 + 0x954) = 2;
        D_800BCE60->f95C.saveId = func_800D4140();
        func_800D4158();
        func_8002DB4C(0x59);
    } else if (flags & 0x20) {
        D_800DD9D0->f4C = 0;
        D_800DD9D0->f4E = 0;
        func_8002DB4C(0x3B);
    }
}

void func_800CFD28(void)
{
    D_800DD9D0->f4E++;
    func_800DA9A8(1, 0x1A);
}

void func_800CFD60(void)
{
    s32 a;
    s32 b;

    a = func_800D3D90(0);
    b = func_800D3D90(1);
    if (a != 0 && a != 6 && b != 0 && b != 6) {
        D_800DD9D0->f4C = 10;
        D_800DD9D0->f4E = 0;
        func_800DA9A8(4, 0x15);
    }
}

void func_800CFDCC(void)
{
    int a;
    int b;
    Unk800DD9D0 *p;
    unsigned short v;

    a = func_800D3D90(0);
    b = func_800D3D90(1);
    if ((a == 2 || a == 6) && (b == 2 || b == 6)) {
        func_800DA838(1, 3, -1, -1);
        func_800DA838(2, 1, 0, 0x14);
        p = D_800DD9D0;
        v = *(unsigned short *)((char *)p + 0x4E);
        *(unsigned short *)((char *)p + 0x4E) = v + 1;
        func_800DA9A8(1, 0x18);
        func_800DA49C(0x17);
        p = D_800DD9D0;
        *(unsigned char *)((char *)p + 0xD1) = 1;
        func_800DA828(0x20056);
    } else {
        p = D_800DD9D0;
        *(short *)((char *)p + 0x4C) = 0xB;
        *(short *)((char *)p + 0x4E) = 0;
    }
}

void func_800CFEA4(void)
{
    int r1;
    int r2;
    int t;

    r1 = func_800D3D90(0);
    r2 = func_800D3D90(1);

    if ((r1 != 2 && r1 != 6) || (r2 != 2 && r2 != 6)) {
        D_800DD9D0->f4C = 9;
        D_800DD9D0->f4E = 0;
    } else {
        t = *(int *)((char *)D_800BCE60 + 0x12C);
        if (t & 0x10) {
            D_800DD9D0->f4C = 0x13;
            D_800DD9D0->f4E = 0;
            resetMenuRecords();
            *(short *)((char *)D_800BCE60 + 0x954) = 2;
            D_800BCE60->f95C.saveId = func_800D4140();
            func_800D4158();
            func_8002DB4C(0x59);
        } else if (t & 0x20) {
            D_800DD9D0->f4C = 7;
            D_800DD9D0->f4E = 0;
            func_8002DB4C(0x3B);
        }
    }
}

void func_800CFF90(void)
{
    s32 a;
    s32 b;

    a = func_800D3D90(0);
    b = func_800D3D90(1);
    *(unsigned short *)&D_800DD9D0->f4E = *(unsigned short *)&D_800DD9D0->f4E + 1;
    func_800DA77C(0x12);
    func_800DA828(0x40036);
    func_800DA838(4, 1, 0, 0x3C);
    func_800DA9A8(1, 0x19);
    func_800DA9A8(4, 2);
    func_800DBF6C(0x40, 0x32, 1, 0);
    func_800DA49C(0x18);
    if (a != 5) {
        if (b == 5) {
            D_800DD9D0->f5A = 1;
        }
    }
    D_800DD9D0->fD1 = 0;
}

void func_800D0074(void)
{
    int old;
    s32 a, b;

    old = D_800DD9D0->f5A;
    if (*(s32 *)((char *)D_800BCE60 + 0x130) & 3) {
        D_800DD9D0->f5A = old ^ 1;
    }
    a = func_800D3D90(0);
    b = func_800D3D90(1);
    if ((a == 2 || a == 6) && (b == 2 || b == 6)) {
        D_800DD9D0->fD1 = 1;
        D_800DD9D0->f4C = 10;
        D_800DD9D0->f4E = 0;
        func_800DA77C(0x11);
        func_800DA828(0x20056);
        func_800DA838(2, 1, 0, 0x14);
        func_800DA838(1, 3, -1, -1);
        return;
    }
    if (a == 0 || a == 2 || a == 6) {
        D_800DD9D0->f5A = 1;
    }
    if (b == 0 || b == 2 || b == 6) {
        D_800DD9D0->f5A = 0;
    }
    if (D_800DD9D0->f5A != old) {
        func_8002DB4C(0x3D);
    }
    if (D_800DD9D0->f5A == 0) {
        func_800DA9A8(6, 0);
        func_800DA9A8(7, 1);
    }
    if (D_800DD9D0->f5A == 1) {
        func_800DA9A8(6, 1);
        func_800DA9A8(7, 0);
    }
    if (a == 0 || a == 2) {
        func_800DA9A8(6, 2);
    }
    if (b == 0 || b == 2) {
        func_800DA9A8(7, 2);
    }
    if (*(s32 *)((char *)D_800BCE60 + 0x12C) & 0x10) {
        D_800DD9D0->f4C = 12;
        D_800DD9D0->f4E = 0;
        func_8002DB4C(0x59);
        func_800DA49C(0x19);
    } else if (*(s32 *)((char *)D_800BCE60 + 0x12C) & 0x20) {
        D_800DD9D0->f4C = 7;
        D_800DD9D0->f4E = 0;
        func_8002DB4C(0x3B);
    }
}

void func_800D02DC(void)
{
    Unk800DD9D0 **pp = &D_800DD9D0;
    u16 t;

    func_800DA9A8(1, 0x1A);
    if (func_800D3D90(*(u8 *)((char *)*pp + 0x5A)) == 1)
    {
        t = *(u16 *)((char *)*pp + 0x4E);
        *(u16 *)((char *)*pp + 0x4E) = t + 1;
        func_800DA77C(0x11);
        func_800DA828(0x20056);
        func_800DA9A8(1, 0x1C);
        func_800DA9A8(4, 0x15);
        func_800DA49C(0x1A);
    }
    else
    {
        *(s16 *)((char *)*pp + 0x4C) = 13;
    }
}

void func_800D0384(void)
{
    int r;
    int flags;

    r = func_800D3D90(D_800DD9D0->f5A);
    if (r == 2 || r == 6) {
        D_800DD9D0->f4C = 9;
        D_800DD9D0->f4E = 0;
    } else {
        flags = *(int *)((char *)D_800BCE60 + 0x12C);
        if (flags & 0x10) {
            D_800DD9D0->f4C = 0x13;
            D_800DD9D0->f4E = 0;
            resetMenuRecords();
            *(short *)((char *)D_800BCE60 + 0x954) = 2;
            r = func_800D4140();
            D_800BCE60->f95C.saveId = r;
            func_800D4158();
            func_8002DB4C(0x59);
        } else if (flags & 0x20) {
            D_800DD9D0->f4C = 7;
            D_800DD9D0->f4E = 0;
            func_8002DB4C(0x3B);
        }
    }
}

void func_800D0460(void)
{
    if (func_800D3D90(*(u8 *)((char *)D_800DD9D0 + 0x5A)) == 3) {
        *(u16 *)((char *)D_800DD9D0 + 0x4E) = *(u16 *)((char *)D_800DD9D0 + 0x4E) + 1;
        func_800DA77C(0x13);
        func_800DA828(0x80056);
        func_800DA838(1, 3, -1, -1);
        func_800DA838(2, 3, -1, -1);
        func_800DA838(3, 3, -1, -1);
        func_800DA838(4, 1, 0, 0x14);
        func_800DA9A8(1, 0x1E);
        func_800DA9A8(4, 0x15);
        func_800DA49C(0x1B);
    } else {
        *(s16 *)((char *)D_800DD9D0 + 0x4C) = 0xE;
    }
}

void func_800D0548(void)
{
    int r;
    int w;

    r = func_800D3D90(((UnkLocalDD9D0 *)D_800DD9D0)->f5A);
    if (r == 2 || r == 6) {
        ((UnkLocalDD9D0 *)D_800DD9D0)->f4C = 9;
        ((UnkLocalDD9D0 *)D_800DD9D0)->f4E = 0;
    } else if (r != 0) {
        w = ((UnkLocalBCE60 *)D_800BCE60)->f12C;
        if (w & 0x40) {
            func_800DA9A8(1, 0x20);
            ((UnkLocalDD9D0 *)D_800DD9D0)->f4E = ((UnkLocalDD9D0 *)D_800DD9D0)->f4E + 1;
            func_8002DB4C(0x59);
            func_800DA49C(0x1C);
        } else if (w & 0x20) {
            ((UnkLocalDD9D0 *)D_800DD9D0)->f4C = 7;
            ((UnkLocalDD9D0 *)D_800DD9D0)->f4E = 0;
            func_8002DB4C(0x3B);
        }
    }
}

void func_800D061C(void)
{
    if (func_800D5E74(D_800DD9D0->f5A)) {
        D_800DD9D0->f4C = 14;
        D_800DD9D0->f4E = 3;
    }
}

void func_800D0668(void) {
    if (func_800D3D90(D_800DD9D0->f5A) == 4) {
        D_800DD9D0->f4E = D_800DD9D0->f4E + 1;
    } else {
        D_800DD9D0->f4C = 0xF;
        func_800DA9A8(1, 0x1A);
    }
}

void func_800D06D4(void)
{
    s32 r;
    char *p;
    u16 v;

    r = func_800D64C4(*(u8 *)((char *)D_800DD9D0 + 0x5A));
    if (r == -1) {
        return;
    }
    if (r < 2) {
        p = (char *)D_800DD9D0;
        v = *(u16 *)(p + 0x4E) + 1;
        *(u16 *)(p + 0x4E) = v;
        func_800DA9A8(1, 0x22);
        func_800DA49C(0x1E);
        func_800DA828(0x20016);
    } else {
        p = (char *)D_800DD9D0;
        *(u16 *)(p + 0x4E) = *(u16 *)(p + 0x4E) + 2;
    }
}

void func_800D076C(void) {
    int r;

    r = func_800D3D90(*(unsigned char *)((char *)D_800DD9D0 + 0x5A));
    if (r == 2 || r == 6) {
        *(s16 *)((char *)D_800DD9D0 + 0x4C) = 9;
        *(s16 *)((char *)D_800DD9D0 + 0x4E) = 0;
        return;
    }
    if (*(s32 *)((char *)D_800BCE60 + 0x12C) & 0x10) {
        *(s16 *)((char *)D_800DD9D0 + 0x4C) = 0x13;
        *(s16 *)((char *)D_800DD9D0 + 0x4E) = 0;
        resetMenuRecords();
        *(s16 *)((char *)D_800BCE60 + 0x954) = 2;
        D_800BCE60->f95C.saveId = func_800D4140();
        func_800D4158();
        func_8002DB4C(0x59);
    } else if (*(s32 *)((char *)D_800BCE60 + 0x12C) & 0x20) {
        *(s16 *)((char *)D_800DD9D0 + 0x4C) = 7;
        *(s16 *)((char *)D_800DD9D0 + 0x4E) = 0;
        func_8002DB4C(0x3B);
    }
}

void func_800D0848(void)
{
    s32 r;

    r = func_800D5EC4(D_800DD9D0->f5A);
    if (r == 1) {
        D_800DD9D0->f4E = D_800DD9D0->f4E + 1;
    } else if (r == -1) {
        D_800DD9D0->f4E = D_800DD9D0->f4E + 3;
        func_800DA9A8(1, 0x23);
        func_800DA49C(0x20);
        func_800DA828(0x20016);
    }
}

void func_800D08DC(void) {
    s32 r;

    r = func_800D6D78(D_800DD9D0->f5A, 1);
    if (r == -1) {
        D_800DD9D0->f4E += 2;
        func_800DA9A8(1, 0x23);
        func_800DA49C(0x20);
        func_800DA828(0x20016);
    }
    if (r == 1) {
        D_800DD9D0->f4E += 1;
    }
}

void func_800D0978(void)
{
    s32 ret;

    ret = func_800D6F04(D_800DD9D0->f5A, -1, 1);
    if (ret == -1) {
        D_800DD9D0->f4E = (u16)D_800DD9D0->f4E + 1;
        func_800DA9A8(1, 0x23);
        func_800DA49C(0x20);
        func_800DA828(0x20016);
    }
    if (ret == 1) {
        D_800DD9D0->f4C = 0x10;
        D_800DD9D0->f4E = 0;
    }
}

void func_800D0A10(void)
{
    int two;
    int r;

    two = 2;
    r = func_800D3D90(D_800DD9D0->f5A);
    if (r == two || r == 6) {
        D_800DD9D0->f4C = 9;
        D_800DD9D0->f4E = 0;
    } else {
        if (((UnkBCE60F *)D_800BCE60)->f12C & 0x10) {
            D_800DD9D0->f4C = 0x13;
            D_800DD9D0->f4E = 0;
            resetMenuRecords();
            ((UnkBCE60F *)D_800BCE60)->f954 = two;
            ((UnkBCE60F *)D_800BCE60)->f968 = func_800D4140();
            func_800D4158();
            func_8002DB4C(0x59);
        } else if (((UnkBCE60F *)D_800BCE60)->f12C & 0x20) {
            D_800DD9D0->f4C = 7;
            D_800DD9D0->f4E = 0;
            func_8002DB4C(0x3B);
        }
    }
}

void func_800D0AEC(void)
{
    D_800DD9D0->f4E++;
}

void func_800D0B0C(void)
{
    s32 r;

    r = func_800D6604(D_800DD9D0->f5A, 1);
    if (r == -1) {
        *(u16 *)&D_800DD9D0->f4E += 2;
        func_800DA9A8(1, 0x23);
        func_800DA828(0x20056);
        func_800DA49C(0x20);
        func_800DA9A8(4, 0x15);
    }
    if (r == 2) {
        *(u16 *)&D_800DD9D0->f4E += 2;
        func_800DA9A8(1, 0x25);
        func_800DA828(0x20056);
        func_800DA49C(0x20);
        func_800DA9A8(4, 0x15);
    }
    if (r == 1) {
        *(u16 *)&D_800DD9D0->f4E += 1;
    }
}

void func_800D0BFC(void)
{
    s32 r;

    r = func_800D6814(D_800DD9D0->f5A, 1);
    if (r == -1) {
        D_800DD9D0->f4E = D_800DD9D0->f4E + 1;
        func_800DA9A8(1, 0x23);
        func_800DA828(0x20056);
        func_800DA49C(0x20);
        func_800DA9A8(4, 0x15);
    }
    if (r == 2) {
        D_800DD9D0->f4E = D_800DD9D0->f4E + 1;
        func_800DA9A8(1, 0x25);
        func_800DA77C(6);
        func_800DA828(0x20056);
        func_800DA49C(0x20);
        func_800DA9A8(4, 0x15);
    }
    if (r == 1) {
        D_800DD9D0->f4C = 0x10;
        D_800DD9D0->f4E = 0;
    }
}

void func_800D0CEC(void) {
    int r;
    int flags;

    r = func_800D3D90(D_800DD9D0->f5A);
    if (r == 2 || r == 6) {
        D_800DD9D0->f4C = 9;
        D_800DD9D0->f4E = 0;
    } else {
        flags = *(int *)((char *)D_800BCE60 + 0x12C);
        if (flags & 0x10) {
            D_800DD9D0->f4C = 0x13;
            D_800DD9D0->f4E = 0;
            resetMenuRecords();
            *(s16 *)((char *)D_800BCE60 + 0x954) = 2;
            D_800BCE60->f95C.saveId = func_800D4140();
            func_800D4158();
            func_8002DB4C(0x59);
        } else if (flags & 0x20) {
            D_800DD9D0->f4C = 7;
            D_800DD9D0->f4E = 0;
            func_8002DB4C(0x3B);
        }
    }
}

void func_800D0DC8(void)
{
    (*D_800DD9D0).f48 = 0;
    (*(s16 *)((char *)D_800DD9D0 + 0x4E))++;
    func_800DA77C(0x14);
    func_800DA828(0x100056);
    func_800DA9A8(1, 0x24);
    func_800DA9A8(4, 0x16);
    func_800DC028(1);
    *(u8 *)((char *)D_800DD9D0 + 0xD2) = 0;
    func_800DBF6C(0x40, 0x32, 1, 0);
    func_800DA49C(0x1F);
}

extern s32 func_800D5A38(s32);

/* Menu step over three entries (f5D): move, then open the entry or go back. */
void func_800D0E54(void)
{
    s32 r;
    s32 pad;
    r = func_800D3D90(D_800DD9D0->f5A);
    if (r == 2 || r == 6) {
        D_800DD9D0->f4C = 9;
        D_800DD9D0->f4E = 0;
        func_800DC028(0);
        return;
    }
    if (D_800BCE60->input.f10 & 2) {
        if (D_800DD9D0->f5D < 2) {
            D_800DD9D0->f5D++;
        } else {
            D_800DD9D0->f5D = 0;
        }
        func_8002DB4C(0x3D);
    }
    if (D_800BCE60->input.f10 & 1) {
        if (D_800DD9D0->f5D == 0) {
            D_800DD9D0->f5D = 2;
        } else {
            D_800DD9D0->f5D--;
        }
        func_8002DB4C(0x3D);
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
    pad = D_800BCE60->input.fC;
    if (pad & 0x40) {
        if (func_800D5A38(D_800DD9D0->f5D)) {
            D_800DD9D0->f4C = 0x11;
        } else {
            D_800DD9D0->f4C = 0x12;
            D_800DD9D0->padD2[0] = 1;
        }
        D_800DD9D0->f4E = 0;
        func_8002DB4C(0x59);
    } else if (pad & 0x20) {
        D_800DD9D0->f4C = 0xB;
        D_800DD9D0->f4E = 0;
        func_800DC028(0);
        func_8002DB4C(0x3B);
    }
}

void func_800D1080(void) {
    D_800DD9D0->f4E = D_800DD9D0->f4E + 1;
    func_800DA77C(0x15);
    func_800DA828(0x200056);
    func_800DA9A8(1, 0x26);
    func_800DA9A8(4, 0x18);
    func_800DA838(D_800DD9D0->f5D + 6, 1, 0, 0xA);
    func_800DC028(2);
    func_800DA49C(0x21);
}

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
    if (D_800BCE60->input.fC & 0x40) {
        D_800DD9D0->f4C = 0x12;
        D_800DD9D0->f4E = 0;
        func_800DA838(D_800DD9D0->f5D + 6, 0, 0, 0);
        func_8002DB4C(0x59);
    } else if (D_800BCE60->input.fC & 0x20) {
        D_800DD9D0->f4C = 0x10;
        D_800DD9D0->f4E = 0;
        func_800DA838(D_800DD9D0->f5D + 6, 0, 0, 0);
        func_8002DB4C(0x3B);
    }
    D_800DD9D0->f48++;
}

void func_800D12A4(void)
{
    D_800DD9D0->f4E = D_800DD9D0->f4E + 1;
    func_800DA9A8(1, 0x27);
    func_800DA9A8(4, 0x18);
    D_800BCE60->f95C.saveId = func_800D4140();
    func_800D4158();
}

void func_800D1300(void)
{
    s32 r;
    char *p;

    r = func_800D6F04(*(u8 *)((char *)D_800DD9D0 + 0x5A),
                      *(u8 *)((char *)D_800DD9D0 + 0x5D), 1);
    if (r == -1) {
        p = (char *)D_800DD9D0;
        *(u16 *)(p + 0x4E) = *(u16 *)(p + 0x4E) + 2;
        func_800DA9A8(1, 0x28);
        func_800DA828(0x20016);
        func_800DA49C(0x23);
        func_800DC028(0);
    }
    if (r == 1) {
        func_800D4158();
        func_800D41C8();
        p = (char *)D_800DD9D0;
        *(u16 *)(p + 0x4E) = *(u16 *)(p + 0x4E) + 1;
    }
}

void updateCardWrite(void)
{
    int r;

    r = func_800D713C(D_800DD9D0->f5A, D_800DD9D0->f5D, 6, 1);
    if (r == -1) {
        D_800DD9D0->f4E = D_800DD9D0->f4E + 1;
        func_800DA9A8(1, 0x28);
        func_800DA828(0x20056);
        func_800DA49C(0x23);
        func_800DC028(0);
    }
    if (r == 1) {
        D_800DD9D0->f88 = 0x78;
        D_800DD9D0->f4E = D_800DD9D0->f4E + 2;
        resetMenuRecords();
        D_800BCE60->f954 = 2;
        D_800DD9D0->f10 = 0;
        func_800DA49C(0x24);
    }
}

void func_800D1488(void) {
    s32 x = 2;
    s32 r;
    s32 f;

    r = func_800D3D90(D_800DD9D0->f5A);
    if (r == x || r == 6) {
        D_800DD9D0->f4C = 9;
        D_800DD9D0->f4E = 0;
    } else {
        func_800DA9A8(1, 0x28);
        f = *(s32 *)((char *)D_800BCE60 + 0x12C);
        if (f & 0x10) {
            Unk800BCE60 *b;
            Unk800DD9D0 *d;
            D_800DD9D0->f4C = 0x13;
            D_800DD9D0->f4E = 0;
            resetMenuRecords();
            b = D_800BCE60;
            d = D_800DD9D0;
            b->f954 = x;
            d->f10 = 0;
        } else if (f & 0x20) {
            D_800DD9D0->f4C = 0xB;
            D_800DD9D0->f4E = 0;
        }
    }
}

void func_800D1554(void)
{
    Unk800DD9D0 *v;
    int t;

    func_800DA9A8(1, 0x2A);
    v = D_800DD9D0;
    t = v->f88;
    if (t < 0) {
        v->f4C = 0x13;
        v->f4E = 0;
    } else if ((*(s32 *)((char *)D_800BCE60 + 0x12C) & 0x30) != 0) {
        v->f4C = 0x13;
        v->f4E = 0;
    } else {
        v->f88 = t - 1;
    }
}

void func_800D15C4(void)
{
    int *p;
    int *q;
    unsigned short n;

    p = (int *)D_800DD9D0;
    n = *(unsigned short *)((char *)p + 0x4E);
    *(int *)((char *)p + 0xD4) = 0;
    *(unsigned short *)((char *)p + 0x4E) = n + 1;
    q = (int *)D_800BCE60;
    *(short *)((char *)q + 0x38C) = 1;
    func_800DBF6C(0x6F, 0x96, 0, 1);
}

void func_800D1618(void)
{
    int s;

    s = func_8002B504();
    if (s == 0) {
        func_800DA9A8(1, 0x49);
    }
    if (s == 3 || s == 1) {
        ((UnkLocal800DD9D0 *)D_800DD9D0)->fC = 6;
        ((UnkLocal800DD9D0 *)D_800DD9D0)->fE = 0;
    } else if (s == 4 || s == -1 || s == 2) {
        func_800DA9A8(1, ((UnkLocal800DD9D0 *)D_800DD9D0)->fD4 + 0x46);
        func_8002B428();
        ((UnkLocal800DD9D0 *)D_800DD9D0)->f4E = ((UnkLocal800DD9D0 *)D_800DD9D0)->f4E + 1;
        func_800DA49C(0x25);
    }
}

void func_800D16D4(void)
{
    func_800DA828(0x400036);
    func_800DA9A8(4, 4);
    func_800DC028(0);
    if (func_8002B528() == 3)
    {
        D_800DD9D0->f4E = D_800DD9D0->f4E + 1;
    }
}

void func_800D1738(void) {
    Unk800DD9D0 *p;
    u16 v;

    if (func_8002B528() == 1) {
        func_800DA9A8(1, 0x49);
        p = D_800DD9D0;
        v = p->f4E;
        p->f4E = v - 2;
        func_800DA49C(0x26);
        p = D_800DD9D0;
        p->fD4 = 0x1F;
    }
}

void func_800D1798(void)
{
    char *ports;

    (*D_800DD9D0).f48 = 0;
    D_800DD9D0->f10 = 0;
    (*D_800DD9D0).fE = 1;
    ports = func_80027410(4);
    D_800DDA30 = ports;
    D_800DDA30[0] = 0;
    D_800DDA30[1] = 0;
    (*D_800DD9D0).padD2[0] = 0;
    (*D_800DD9D0).f4C = 0;
    (*D_800DD9D0).f4E = 0;
    initializeCardIndex();
    initializeCardSlots();
    func_800D5548();
}

/* f4C selects a page and f4E selects one of its steps. */

Ovl1Handler menuIntroSteps[] = {func_800CD9A8, updateIntroMenu, func_800CE24C, func_800CE290};
s32 soundOptionLine = 0;
Ovl1Handler D_800DD4C4[] = {func_800CE518, func_800CE5AC};
Ovl1Handler D_800DD4CC[] = {func_800CEB20, func_800CEB90};
Ovl1Handler difficultySteps[] = {func_800CEC70, updateDifficultyMenu};
Ovl1Handler D_800DD4DC[] = {func_800CEECC, func_800CEF44};
Ovl1Handler D_800DD4E4[] = {func_800CF004, func_800CF06C};
Ovl1Handler D_800DD4EC[] = {func_800CF750, func_800CF7B4};
Ovl1Handler D_800DD4F4[] = {func_800CFA34, func_800CFA94};
Ovl1Handler D_800DD4FC[] = {func_800CFB2C, func_800CFBD0};
Ovl1Handler D_800DD504[] = {func_800CFC38, func_800CFC94};
Ovl1Handler D_800DD50C[] = {func_800CFD28, func_800CFD60};
Ovl1Handler D_800DD514[] = {func_800CFDCC, func_800CFEA4};
Ovl1Handler D_800DD51C[] = {func_800CFF90, func_800D0074};
Ovl1Handler D_800DD524[] = {func_800D02DC, func_800D0384};
Ovl1Handler D_800DD52C[] = {func_800D0460, func_800D0548, func_800D061C};
Ovl1Handler D_800DD538[] = {func_800D0668, func_800D06D4, func_800D076C, func_800D0848, func_800D08DC, func_800D0978, func_800D0A10};
Ovl1Handler D_800DD554[] = {func_800D0AEC, func_800D0B0C, func_800D0BFC, func_800D0CEC};
Ovl1Handler D_800DD564[] = {func_800D0DC8, func_800D0E54};
Ovl1Handler D_800DD56C[] = {func_800D1080, func_800D1108};
Ovl1Handler cardWriteSteps[] = {func_800D12A4, func_800D1300, updateCardWrite, func_800D1488, func_800D1554};
Ovl1Handler D_800DD588[] = {func_800D15C4, func_800D1618, func_800D16D4, func_800D1738};
Ovl1Handler *menuPages[20] = {
    D_800DD4C4, D_800DD4CC, difficultySteps, D_800DD4DC,
    D_800DD4E4, D_800DD4EC, D_800DD4F4, D_800DD4FC,
    D_800DD504, D_800DD50C, D_800DD514, D_800DD51C,
    D_800DD524, D_800DD52C, D_800DD538, D_800DD554,
    D_800DD564, D_800DD56C, cardWriteSteps, D_800DD588,
};
Ovl1Handler menuPageSteps[] = {func_800D1798, func_800D181C};
