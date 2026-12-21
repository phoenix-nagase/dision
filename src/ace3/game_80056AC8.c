#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libpress.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/stdio.h"

Unk800BCD8C *D_800BCD8C;
Unk800BD048 *D_800BD048;
Unk800BD044 *D_800BD044;
extern RECT D_800BCD98[];
Unk800BCE48 *D_800BCE48;
RECT D_800BD038;
extern s32 D_800BCE80;
s32 D_800BD040;
Unk800BCD94 *D_800BCD94;
s32 D_800BCD90;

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

void func_80056C9C(s32 result)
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
                printf("GMV : timeout VLC\n");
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
                printf("GMV : timeout VLC\n");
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
                printf("GMV : timeout DCT\n");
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
        readStreamSector();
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

/* The display state D_800BCE48 points to, with its two environments. */
typedef struct {
    s32 f0;
    char pad4[4];
    u16 f8;
    char padA[2];
    u16 fC;
    char padE[0xA];
    DISPENV disp;
    DRAWENV draw;
} Unk800BCE48_Env;

#define ENV ((Unk800BCE48_Env *)D_800BCE48)

/* The two frame-buffer corners at +0x24 of D_800BD044, as a pair of points. */
typedef struct { char pad0[0x24]; struct { s16 x, y; } f24[2]; } Unk800BD044_24;
#define POS ((Unk800BD044_24 *)D_800BD044)

/* Show the frame buffer just decoded and aim the drawing at the other one. */
#define MOVIE_FLIP() \
    n = func_80056B1C(); \
    ENV->f0 |= 0x30; \
    D_800BCD90 = n; \
    SetDefDispEnv(&ENV->disp, POS->f24[n].x, POS->f24[n].y, D_800BD044->f2C, D_800BD044->f2E); \
    ENV->disp.isinter = 0; \
    ENV->disp.isrgb24 = D_800BD044->f38; \
    ENV->disp.screen.x = ENV->f8; \
    ENV->disp.screen.y = ENV->fC; \
    n ^= 1; \
    if (D_800BD044->f38 != 0) { \
        SetDefDrawEnv(&ENV->draw, POS->f24[n].x, POS->f24[n].y, D_800BD044->f2C * 3 >> 1, D_800BD044->f2E); \
    } else { \
        SetDefDrawEnv(&ENV->draw, POS->f24[n].x, POS->f24[n].y, D_800BD044->f2C, D_800BD044->f2E); \
    } \
    ENV->draw.isbg = 1; \
    ENV->draw.r0 = 0; \
    ENV->draw.g0 = 0; \
    ENV->draw.b0 = 0

s32 func_80057720(void)
{
    s32 n;
    s32 k;

    switch (D_800BD044->f0) {
    case 0:
        func_80056CAC(D_800BD044->f34, D_800BD044->f38, (u8 *)func_80027478(0), 0x12300, 0x1B804,
                      D_800BD044->f38 != 0 ? 0x2100 : 0x1600,
                      D_800BD044->f24 + D_800BD044->f30, D_800BD044->f26 + D_800BD044->f32,
                      D_800BD044->f28 + D_800BD044->f30, D_800BD044->f2A + D_800BD044->f32);
        func_80056D7C();
        D_800BD044->f0 = 1;
        break;
    case 1:
        if (D_800BCE60->f4 != 0) {
            return 0;
        }
        if (func_80056DDC(1) != 0) {
            D_800BD044->f0 = 2;
            MOVIE_FLIP();
        } else {
            if (--D_800BD044->f40 <= 0) {
                printf("GMV : FirstSync timeout\n");
                D_800BD048->f4 = 1;
            }
            if (D_800BD048->f4 == 0) {
                return 0;
            }
            if (D_800BCD8C->f4 != 0) {
                func_8002CC44(0xFF, 0, 0);
            }
            func_80056E8C();
            D_800BD044->f0 = 3;
        }
        break;
    case 2:
        if (D_800BCE60->input.fC & 0x40) {
            D_800BD048->f4 = 1;
        }
        if (func_80056EB8(0) != 0) {
            func_80056E8C();
            k = func_80056B1C();
            D_800BD038.x = POS->f24[k].x;
            D_800BD038.y = POS->f24[k].y;
            D_800BD038.h = D_800BD044->f2E;
            D_800BCD90 = k;
            if (D_800BD044->f38 != 0) {
                s32 t = D_800BD044->f2C;

                t = t * 3 >> 1;
                D_800BD038.w = t;
            } else {
                D_800BD038.w = D_800BD044->f2C;
            }
            ClearImage(&D_800BD038, 1, 1, 1);
            if (D_800BCD8C->f4 != 0) {
                func_8002CC44(0xFF, 0, 0);
            }
            D_800BD044->f0 = 3;
        } else {
            MOVIE_FLIP();
        }
        break;
    case 3:
        D_800BD044->f0 = 4;
        break;
    case 4:
        return 1;
    }
    return 0;
}

#undef MOVIE_FLIP
#undef POS
#undef ENV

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

void func_80057CC4(s32 result)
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
        enqueueStreamRead(n, D_800BCD8C->f0, func_80057CC4);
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
        s = relocateOffsetList(p->f0);
        func_8002722C(relocateOffsetList(*s), **s);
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
