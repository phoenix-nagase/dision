#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

Unk800BD050 *D_800BD050;
Unk800BCDA0 *D_800BCDA0;
extern AxisFilter *D_800BD090;
/* The two display buffers allocated by func_80063AF0 each occupy 0x9D4 bytes. */
typedef struct {
    DR_TPAGE page;
    POLY_F4 quads[16];
    POLY_G3 triangles[4];
    POLY_FT4 textured[12];
    LINE_F2 lines[64];
    LINE_G2 gradients[8];
    LINE_G4 path[1];
    SPRT sprites[8];
    SPRT icon;
    POLY_FT3 arrows[4];
} AviPackets;

typedef struct {
    AviPackets *buffers[2];
    s32 quads, triangles, textured, lines, gradients, path, sprites, icon;
} AviDisplay;

AviDisplay *D_800BD074;
AviPackets *D_800BD078;
Unk800BD054 *D_800BD054;
extern u16 *D_800BD0C0;
extern s32 D_800BD0C4;
s32 D_800BD058;
Unk800BCEB4 *D_800BCEB4;
Unk800BD080 *D_800BD080;

Unk800BD044 *D_800BD044;
Unk800BCD8C *D_800BCD8C;
s32 func_80058134(void);

/* One frame: take this frame's packet buffer and two-entry ordering table.
 * When func_80057720 says so, close with func_80058134 and return the next
 * state; otherwise draw the table. */
int func_800581C4(void)
{
    int frame;

    frame = D_800BCE60->f4;
    D_800BD044->f20 = D_800BD044->fC[frame];
    D_800BD044->f1C = D_800BD044->f4[frame];
    ClearOTagR(D_800BD044->f20, 2);
    if (func_80057720()) {
        func_80058134();
        if (~D_800BCE60->f95C.f10 & 0x10) {
            switch (D_800BCE60->f3A8) {
            case 9:
            case 21:
            case 23:
            case 25:
            case 28:
                return 0x60000007;
            }
        }
        return D_800BCE60->f3A0 | 0x60000000;
    }
    if (D_800BCD8C->f4 != 0) {
        D_800BD044->f1C = func_8002D3F4(D_800BD044->f20, D_800BD044->f1C);
    }
    DrawOTag(&D_800BD044->f20[1]);
    return 0;
}

typedef struct {
    u8 samples[4][38];
} BorderShape;

const BorderShape D_80024420 = {{
    {
        16, 14, 12, 10, 8, 8, 9, 10, 10, 11, 12, 12, 13, 12, 11, 10, 10, 11, 12,
        13, 14, 15, 15, 16, 15, 14, 14, 13, 12, 11, 10, 9, 9, 8, 10, 12, 14, 16
    },
    {
        21, 19, 17, 15, 13, 13, 14, 15, 15, 14, 13, 13, 14, 15, 16, 16, 17, 18, 19,
        19, 18, 17, 17, 16, 16, 15, 14, 13, 12, 13, 14, 14, 13, 13, 15, 17, 19, 21
    },
    {
        12, 11, 10, 10, 9, 8, 7, 7, 8, 9, 10, 10, 11, 12, 13, 14, 15, 15, 14,
        13, 12, 12, 13, 14, 15, 16, 16, 17, 18, 19, 20, 20, 19, 18, 17, 16, 16, 16
    },
    {
        21, 22, 22, 21, 20, 19, 19, 18, 18, 17, 16, 16, 15, 15, 16, 17, 18, 19, 20,
        21, 20, 19, 18, 18, 17, 18, 18, 19, 19, 18, 17, 16, 15, 14, 14, 15, 16, 17
    },
}};

Unk800BCE48 *D_800BCE48;
int func_8005860C(int, int, int, int, int, int, int, int, int, int, int, int);
void func_80058800(void);
int func_80058864(void);
int func_80058888(void);
int func_8005889C(int);
int func_8005911C(int);

s32 func_800582F8(void)
{
    RECT r;
    RECT r2;
    int v;
    Unk800BCE48 *p;
    unsigned t;
    switch (D_800BD050->f0) {
    case 0:
        v = func_80027478(0);
        func_8005860C(D_800BD050->f50, D_800BD050->f54, v, 0x47C0,
                      D_800BD050->f3C[0], D_800BD050->f3C[1], D_800BD050->f3C[2], D_800BD050->f3C[3],
                      D_800BD050->f3C[4], D_800BD050->f3C[5], D_800BD050->f3C[6], D_800BD050->f3C[7]);
        func_80058800();
        D_800BD050->f0 = 1;
        break;
    case 1:
        if (D_800BCE60->f4 == 0) {
            D_800BCE60->f4 = 0;
            if (func_8005889C(1)) {
                D_800BD050->f0 = 2;
            } else {
                D_800BD050->f60--;
                if (D_800BD050->f60 <= 0)
                    D_800BD054->fA0 = 1;
                if (D_800BD054->fA0) {
                    if (D_800BCDA0->f4)
                        func_8002CC44(0xFF, 0, 0);
                    D_800BD050->f0 = 3;
                }
            }
        }
        D_800BD054->f4++;
        break;
    case 2:
        if (D_800BCE60->input.fC & 0x40)
            D_800BD054->fA0 = 1;
        if (func_8005911C(0)) {
            D_800BD050->f0 = 3;
            D_800BD054->f4 = 0;
        }
        break;
    case 3:
        func_80058864();
        func_80058888();
        r.x = 0; r.y = 0; r.w = 0x140; r.h = 0x1E0;
        ClearImage(&r, 0, 0, 0);
        if (D_800BCE60->f4 == 0) {
            D_800BD050->f0 = 4;
        }
        return 0;
    case 4:
        r2.x = 0; r2.y = 0; r2.w = 0x140; r2.h = 0x1E0;
        ClearImage(&r2, 0, 0, 0);
        D_800BD050->f0 = 5;
        break;
    case 5:
        D_800BD050->f0 = 6;
        break;
    case 6:
        t = D_800BCE60->f0;
        p = D_800BCE48;
        D_800BCE60->f0 = t & 0xEFFFFFFF;
        p->f4 = 0;
        p->f14 = 2;
        p->f0 |= 5;
        D_800BD050->f0 = 7;
        break;
    case 7:
        D_800BD050->f0 = 8;
        break;
    case 8:
        D_800BD050->f0 = 9;
        break;
    case 9:
        return 1;
    }
    return 0;
}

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

extern RECT D_800C7800[];
extern u_long *D_800C78A0[];

s32 func_80058938(Unk800BD054 *p)
{
    u_int *data;
    Unk8002B9EC *h;
    u8 type, state, frame, index, last;
    s32 i, j, slot;
    s32 baseX, baseY, color, word;
    s16 *palette;

    if (func_8002B9EC(&data, &h))
        return 0;
    if (!h->f6)
        p->fA0 = 1;
    type = h->fC & 15;
    state = h->fC >> 4;
    frame = h->fD;
    index = h->fF;
    last = h->f13 & 15;
    if (index < 2) {
        palette = (s16 *)data;
        palette += 10;
        for (color = 0; color < 256; color++, palette++) {
            if (*palette)
                *palette |= 0x8000;
        }
    } else {
        for (word = 0x23D; word < 0x465; word++)
            data[word] = data[word + 1];
    }
    if (index == last + 15) {
        p->f9E = !p->f9E;
        if (frame == 1)
            p->f9E = 0;
        for (i = 0; i < 5; i++) {
            p->f12[p->f9E][i].f0 = 0;
            p->f12[p->f9E][i].f2 = -1;
            p->f12[p->f9E][i].f4 = -1;
            for (j = 0; j < 4; j++)
                p->f12[p->f9E][i].f6[j] = 0;
        }
    }
    /* The final four image blocks each supply two tile flags. */
    switch (index) {
    case 17:
        p->fA2[p->f9E][0] = h->f13 >> 4;
        break;
    case 16:
        p->fA2[p->f9E][1] = h->f13 >> 4;
        break;
    case 15:
        p->fA2[p->f9E][2] = h->f13 >> 4;
        break;
    case 14:
        p->fA2[p->f9E][3] = h->f13 >> 4;
        break;
    case 13:
        p->fA2[p->f9E][4] = h->f13 >> 4;
        break;
    case 12:
        p->fA2[p->f9E][5] = h->f13 >> 4;
        break;
    case 11:
        p->fA2[p->f9E][6] = h->f13 >> 4;
        break;
    case 10:
        p->fA2[p->f9E][7] = h->f13 >> 4;
        break;
    case 9:
        p->fA2[p->f9E][8] = h->f13 >> 4;
        break;
    case 8:
        p->fA2[p->f9E][9] = h->f13 >> 4;
        break;
    case 7:
        p->fA2[p->f9E][10] = h->f13 >> 4;
        break;
    case 6:
        p->fA2[p->f9E][11] = h->f13 >> 4;
        break;
    case 5:
        p->fA2[p->f9E][12] = h->f13 >> 4;
        p->fA2[p->f9E][16] = h->f13 >> 4;
        break;
    case 4:
        p->fA2[p->f9E][13] = h->f13 >> 4;
        p->fA2[p->f9E][17] = h->f13 >> 4;
        break;
    case 3:
        p->fA2[p->f9E][14] = h->f13 >> 4;
        p->fA2[p->f9E][18] = h->f13 >> 4;
        break;
    case 2:
        p->fA2[p->f9E][15] = h->f13 >> 4;
        p->fA2[p->f9E][19] = h->f13 >> 4;
        break;
    }
    if ((h->f10 & 15) == 1) {
        slot = h->f10 >> 4;
        p->f12[p->f9E][slot].f0 = h->f11 & 15;
        p->f12[p->f9E][slot].f2 = h->f14;
        p->f12[p->f9E][slot].f4 = h->f16;
        for (i = 0; i < 4; i++)
            p->f12[p->f9E][slot].f6[i] = h->f18[i];
    }
    if (!type) {
        if (index >= 2) {
            if (!p->f9E) {
                baseX = 0x300;
                baseY = 0;
            } else {
                baseX = 0x380;
                baseY = 0;
            }
            D_800C7800[index].x = baseX - (((index - 2) % 4) - 3) * 32;
            D_800C7800[index].y = baseY - ((index - 2) / 4 - 3) * 70;
            D_800C7800[index].w = 32;
            D_800C7800[index].h = 70;
        } else {
            D_800C7800[index].x = 0x300;
            D_800C7800[index].w = 256;
            D_800C7800[index].h = 1;
            if (!p->f9E) {
                if (index != 0) {
                    if (index == 1)
                        D_800C7800[1].y = 0x118;
                } else {
                    D_800C7800[0].y = 0x119;
                }
            } else {
                if (index != 0) {
                    if (index == 1)
                        D_800C7800[1].y = 0x11A;
                } else {
                    D_800C7800[0].y = 0x11B;
                }
            }
        }
        D_800C78A0[index] = (u_long *)(data + 5);
        LoadImage(&D_800C7800[index], (u_long *)(data + 5));
    }
    if (state == 1) {
        if (frame != 1)
            p->f0 = 1;
        else
            p->f0 = 2;
    }
    func_8002BBE0(h);
    return 1;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005911C);

u32 *func_80059488(Unk800BD054 *ctx, u32 *p, u32 *ot);
u32 *func_800598BC(Unk800BD054 *ctx, u32 *p, u32 *ot);
u32 *func_80059BD8(Unk800BD054 *ctx, u32 *p, u32 *ot);
u32 *func_80059E1C(Unk800BD054 *ctx, u32 *p, u32 *ot);
u32 *func_8005A034(Unk800BD054 *ctx, u32 *p, u32 *ot);
u32 *func_8005A2C4(u32 *prim, u32 *ot);

/* One pass of the f12 entry in use: when the time (f4) reaches the end of
 * the entry go to the next, when it reaches an entry's f2 take that entry's
 * kind; then draw by kind (fA), counting passes in fC, and the border. */
void func_800592E0(Unk800BD054 *ctx, u32 *p, u32 *ot)
{
    u32 *r;

    if (ctx->f4 == ctx->f12[ctx->f9F][ctx->f10].f4 + ctx->f12[ctx->f9F][ctx->f10].f6[3]) {
        ctx->fA = 0;
        ctx->fC = 0;
        ctx->f10++;
    }
    if (ctx->f4 == ctx->f12[ctx->f9F][ctx->f10].f2) {
        ctx->fA = ctx->f12[ctx->f9F][ctx->f10].f0;
        ctx->fC = 0;
    }
    switch (ctx->fA) {
    case 0:
        p = func_80059488(ctx, p, ot);
        break;
    case 1:
        r = func_80059488(ctx, p, ot);
        p = func_800598BC(ctx, r, ot);
        ctx->fC++;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        r = func_80059488(ctx, p, ot);
        p = func_80059BD8(ctx, r, ot);
        ctx->fC++;
        break;
    case 6:
        p = func_80059E1C(ctx, p, ot);
        ctx->fC++;
        break;
    case 7:
        p = func_8005A034(ctx, p, ot);
        ctx->fC++;
        break;
    case 8:
    case 9:
        p = func_80059488(ctx, p, ot);
        ctx->fC++;
        break;
    }
    func_8005A2C4(p, ot);
}

u32 *func_80059488(Unk800BD054 *ctx, u32 *p, u32 *ot)
{
    s32 page, clut;
    s16 shade, time, duration;
    s32 frames;
    s16 width;
    s32 i, height, u, v;
    s32 left, top;
    s32 x, y;
    u32 rgb;

    page = clut = 0;
    shade = 128;
    left = 32;
    top = 100;
    if (ctx->fA == 1) {
        frames = ctx->f12[D_800BD054->f9F][D_800BD054->f10].f4
               - ctx->f12[D_800BD054->f9F][D_800BD054->f10].f2 - 1;
        shade = -(ctx->fC << 7) / frames + 128;
        if (shade > 128)
            shade = 128;
        if (shade < 0)
            shade = 0;
    }
    if (ctx->fA == 8) {
        duration = ctx->f12[ctx->f9F][ctx->f10].f6[0];
        /* Pulse amplitude. The tile loop reuses v for the texture coordinate. */
        v = (u16)ctx->f12[ctx->f9F][ctx->f10].f6[1];
        if (!duration) {
            duration = 16;
            v = 8;
        }
        time = 0;
        if (ctx->fC < duration * 2)
            time = ctx->fC;
        shade = time * time * -(s16)v / (duration * duration)
              + time * ((s16)v + (s16)v) / duration + 128;
        if (shade > 255)
            shade = 255;
        if (shade < 0)
            shade = 0;
    }
    rgb = (shade << 16) | (shade << 8) | shade;

    /* The last tile row starts on the next texture page. */
    for (i = 0; i < 20; i++) {
        width = 64;
        switch (i / 4) {
        case 3: height = 46; break;
        case 4: height = 24; break;
        default: height = 70; break;
        }
        switch (ctx->f9F) {
        case 0:
            page = i < 16 ? 0x8C : 0x9C;
            clut = !ctx->fA2[0][i] ? 0x4630 : 0x4670;
            break;
        case 1:
            page = i < 16 ? 0x8E : 0x9E;
            clut = !ctx->fA2[ctx->f9F][i] ? 0x46B0 : 0x46F0;
            break;
        }
        x = left | ((i % 4) * width);
        u = (i % 4) * width;
        switch (i / 4) {
        case 3:
            y = top + 210;
            v = 210;
            break;
        case 4:
            y = top | 256;
            v = 0;
            break;
        default:
            y = top + height * (i / 4);
            v = height * (i / 4);
            break;
        }
        p[1] = page;
        p[3] = (y << 16) | (s16)x;
        p[4] = (clut << 16) | ((v & 255) << 8) | (u & 255);
        p[5] = (height << 16) | width;
        p[2] = rgb;
        ((u8 *)p)[11] = 0x64;
        ((u8 *)p)[7] = 0xE1;
        ((u8 *)p)[6] = 0;
        p[0] = ot[3] | 0x05000000;
        ot[3] = ((u32)p << 8) >> 8;
        p += 6;
    }
    return p;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800598BC);

/* Kinds 2 to 5: a shaded rectangle over the picture, fading in (2, 4) or
 * out (3, 5) over the entry's span, then the blend mode for what follows. */
u32 *func_80059BD8(Unk800BD054 *ctx, u32 *p, u32 *ot)
{
    s16 slope, base;
    s16 start, end;
    s16 shade, level;
    s32 span;
    s32 mode, kind;

    base = slope = 0;
    start = ctx->f12[ctx->f9F][ctx->f10].f2 + ctx->f12[ctx->f9F][ctx->f10].f6[0];
    if (ctx->f12[ctx->f9F][ctx->f10].f6[1] != 0)
        end = ctx->f12[ctx->f9F][ctx->f10].f6[1];
    else
        end = ctx->f12[ctx->f9F][ctx->f10].f4;
    span = end - start;
    switch (ctx->fA) {
    case 2:
    case 4:
        slope = 255;
        base = 0;
        break;
    case 3:
    case 5:
        slope = -255;
        base = 255;
        break;
    }
    if (ctx->f4 >= start)
        shade = base + ctx->fC * slope / span;
    else
        shade = base;
    level = 255;
    if (shade < 256) {
        level = shade;
        if (shade < 0)
            level = 0;
    }
    level &= 255;
    p[1] = (level << 16) | (level << 8) | level | 0x62000000;
    p[2] = 0x640020;
    p[3] = 0x1180100;
    p[0] = ot[1] | 0x03000000;
    ot[1] = ((u32)p << 8) >> 8;
    mode = 0;
    kind = ctx->fA;
    p += 4;
    if (kind >= 2) {
        if (kind < 4)
            mode = 0x20;
        else if (kind < 6)
            mode = 0x40;
    }
    ((u8 *)p)[3] = 1;
    p[1] = mode | 0xE1000200;
    p[0] = (p[0] & 0xFF000000) | (ot[1] & 0xFFFFFF);
    ot[1] = (ot[1] & 0xFF000000) | ((u32)p & 0xFFFFFF);
    return p + 2;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80059E1C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005A034);

extern u8 profileJitter[4][38];
extern s32 profileChoices[4];

#define LINK_BORDER() { \
    p[0] = *ot | 0x08000000; \
    *ot = ((u32)p << 8) >> 8; \
    p += 9; \
}

#define BORDER_VERTICAL(op) { \
    p[2] = (start << 16) | edge; \
    p[6] = (end << 16) | edge; \
    p[1] = 0x3AFFFFFF; \
    p[3] = 0x030303; \
    p[5] = 0xFFFFFF; \
    p[4] = (start << 16) | (edge op dx); \
    p[8] = (end << 16) | (edge op nextWidth); \
    p[7] = 0x030303; \
    LINK_BORDER(); \
}

#define BORDER_CORNER(op) { \
    p[1] = 0x3AFFFFFF; \
    p[3] = 0x3A030303; \
    p[5] = 0x3AFFFFFF; \
    p[7] = 0x3A030303; \
    p[2] = (start << 16) | edge; \
    p[4] = (start << 16) | (edge op dx); \
    p[6] = (end << 16) | edge; \
    p[8] = (end << 16) | (edge op nextWidth); \
    LINK_BORDER(); \
}

#define BORDER_HORIZONTAL(op) { \
    p[2] = (edge << 16) | start; \
    p[6] = (edge << 16) | end; \
    p[1] = 0x3AFFFFFF; \
    p[3] = 0x030303; \
    p[5] = 0xFFFFFF; \
    p[4] = ((edge op dy) << 16) | start; \
    p[8] = ((edge op nextWidth) << 16) | end; \
    p[7] = 0x030303; \
    LINK_BORDER(); \
}

u32 *func_8005A2C4(u32 *prim, u32 *ot) {
    BorderShape shape;
    u8 widths[4][38];
    u32 *p;
    s32 side, i;
    s16 phase;
    u16 midpoint;
    s16 edge;
    s32 count;
    s16 framesPerPhase, phases;
    s32 range;
    s32 period, amplitude;
    s32 jitter;
    s16 dy;
    s16 start, end, dx, nextWidth;

    shape = D_80024420;
    p = prim;
    period = 10;
    amplitude = 8;

    /* The profile draw is repeated for every sample. Only the last draw
     * survives, but the intermediate draws advance the random sequence. */
    if ((s32)D_800BCE60->f24 % (period * amplitude) == period * amplitude - 1) {
        range = amplitude;
        for (side = 0; side < 4; side++) {
            for (i = 0; i < 38; i++) {
                profileJitter[side][i] = range * rand() / 32767;
                profileChoices[side] = rand() * 4 / 32767;
            }
        }
    }

    /* The original selects row 4 past the table when rand() == 32767.
     * In jpn1 that aliases widths[0], still unwritten on the first side. */
    framesPerPhase = amplitude;
    phases = period;
    phase = (s32)D_800BCE60->f24 % (phases * framesPerPhase) / framesPerPhase;
    midpoint = (u16)phases >> 1;
    for (side = 0; side < 4; side++) {
        for (i = 0; i < 38; i++) {
            if (phase % phases < midpoint) {
                jitter = profileJitter[side][i];
                widths[side][i] = phase * (shape.samples[profileChoices[side]][i] + jitter) / midpoint + 16;
            } else {
                jitter = profileJitter[side][i];
                widths[side][i] = shape.samples[profileChoices[side]][i] + jitter + 16
                    - (phase - midpoint) * (shape.samples[profileChoices[side]][i] + jitter) / midpoint;
            }
        }
    }

    /* Left and right edges have two extra runs for the rounded corners. */
    for (side = 0; side < 4; side++) {
        switch (side) {
        case 0:
            count = 36;
            dy = 8;
            edge = 32;
            for (i = 0; i < count; i++) {
                start = 100 + i * dy;
                end = start + dy;
                dx = widths[side][i];
                nextWidth = widths[side][i + 1];
                BORDER_VERTICAL(+);
            }
            dy = 4;
            edge = 32;
            for (i = 0; i < 8; ) {
                start = 100 + dy * i;
                end = 100 + dy * (i + 1);
                dx = i * i / 2 - 8 * i + 32;
                i++;
                nextWidth = i * i / 2 - 8 * i + 32;
                BORDER_CORNER(+);
            }
            dy = 4;
            edge = 32;
            for (i = 0; i < 8; ) {
                start = 348 + dy * i;
                end = 348 + dy * (i + 1);
                dx = i * i / 2;
                i++;
                nextWidth = i * i / 2;
                BORDER_CORNER(+);
            }
            break;
        case 1:
            count = 36;
            dy = 8;
            edge = 288;
            for (i = 0; i < count; i++) {
                start = 100 + i * dy;
                end = start + dy;
                dx = widths[side][i];
                nextWidth = widths[side][i + 1];
                BORDER_VERTICAL(-);
            }
            dy = 4;
            edge = 288;
            for (i = 0; i < 8; ) {
                start = 100 + dy * i;
                end = 100 + dy * (i + 1);
                dx = i * i / 2 - 8 * i + 32;
                i++;
                nextWidth = i * i / 2 - 8 * i + 32;
                BORDER_CORNER(-);
            }
            dy = 4;
            edge = 288;
            for (i = 0; i < 8; ) {
                start = 348 + dy * i;
                end = 348 + dy * (i + 1);
                dx = i * i / 2;
                i++;
                nextWidth = i * i / 2;
                BORDER_CORNER(-);
            }
            break;
        case 2:
            count = 33;
            dx = 8;
            edge = 100;
            for (i = 0; i < count; i++) {
                start = 32 + i * dx;
                end = start + dx;
                dy = widths[side][i];
                nextWidth = widths[side][i + 1];
                BORDER_HORIZONTAL(+);
            }
            break;
        case 3:
            count = 33;
            dx = 8;
            edge = 380;
            for (i = 0; i < count; i++) {
                start = 32 + i * dx;
                end = start + dx;
                dy = widths[side][i];
                nextWidth = widths[side][i + 1];
                BORDER_HORIZONTAL(-);
            }
            break;
        }
    }
    setlen(p, 1);
    p[1] = 0xE1000240;
    addPrim(ot, p);
    return p + 2;
}
#undef BORDER_VERTICAL
#undef BORDER_CORNER
#undef BORDER_HORIZONTAL
#undef LINK_BORDER

/* Unk800BD050 with the word at 0x4C as the two halfwords this function sets. */
typedef struct {
    char pad0[0x4C];
    s16 f4C;
    s16 f4E;
} Unk800BD050_Size;
#define BD050_SIZE ((Unk800BD050_Size *)D_800BD050)
extern Unk800BCD94 *D_800BCD94;
/* One RECT. Declared without a size: retail reaches it with a split lui, which
 * the compiler emits only for an object it does not take for small data. */
extern RECT D_800BCDAC[];

/* Set up the screen: flags, the context D_800BD050 with its two packet
 * buffers, two saved screen areas, then clear the frame buffers and start
 * the stream. */
void func_8005AE8C(void)
{
    RECT rect;
    RECT screen;

    D_800BCE60->f0 |= 0x10000000;
    D_800BCE48->f14 = 0;
    func_80027538(D_800BCE54->f2B8);
    D_800BCE48->f4 = 1;
    D_800BCE48->f10 = 0;
    D_800BCE48->f11 = 0;
    D_800BCE48->f12 = 0;
    D_800BCE48->f0 |= 9;
    D_800BD050 = func_80027410(100);
    D_800BD050->f4[0] = func_80027410(0x2000);
    D_800BD050->f4[1] = func_80027410(0x2000);
    BD050_SIZE->f4E = 0x1E0;
    D_800BD050->f0 = 0;
    BD050_SIZE->f4C = 0x140;
    D_800BD050->f60 = 0x78;
    D_800BD050->f50 = D_800BCD94[D_800BCE60->f3A8].f0;
    D_800BD050->f54 = 0;
    rect = D_800BCDAC[0];
    D_800BD050->f58 = (s32)func_80027410(0x2800);
    StoreImage(&rect, (u_long *)D_800BD050->f58);
    rect.x = 0x300;
    rect.y = 0;
    rect.w = 0x100;
    rect.h = 0x11C;
    D_800BD050->f5C = (s32)func_80027410(0x23800);
    StoreImage(&rect, (u_long *)D_800BD050->f5C);
    screen.x = 0;
    screen.y = 0;
    screen.w = 0x140;
    screen.h = 0x1F0;
    ClearImage(&screen, 0, 0, 0);
    DrawSync(0);
    if (D_800BCE60->f39C & D_800BCE60->f3A7) {
        D_800BCDA0->f4 = D_800BCD94[D_800BCE60->f3A8].f2 == 1;
    } else {
        D_800BCDA0->f4 = 0;
    }
    if (D_800BCDA0->f4 != 0) {
        func_8002CC44(10, 0, 0);
    }
    if (D_800BCE60->f3AC != 0 && (D_800BCE60->f3A8 == 0xC || D_800BCE60->f3A8 == 0x1B)) {
        D_800BCE48->f14 = 2;
        D_800BCE48->f4 = 0;
        D_800BCE48->f0 |= 5;
        func_80032F18(0x80000, D_800BCE54->f8);
    } else {
        func_80032F18(0x40000, D_800BCE54->f8);
    }
}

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

extern Unk800B3B94 D_800B3B94[];
extern Unk80071770 savedPose;
u8 D_800BD05C;
void func_800428EC(void);
void func_800849EC(void);
void func_80073928(s32);
void func_8007961C(s32);
void func_800762B0(void);
void func_80072780(Unk80071770 *);
void func_8004DC38(void);
s32 func_8004E80C(void);
void func_8003A07C(void);

void func_8005B654(void)
{
    Unk80071770 pose;
    s32 mission = D_800BCE60->f38C;
    s32 variant = D_800BCE54->f8;
    s32 flags = 0;
    s32 special = 0;
    Unk800B3B94 *entry;
    s32 radius;
    s16 angle;
    s32 x, z;
    s32 offset;

    D_800BCEB4->f28 = D_800BCEB4->f25;
    if (mission == 4 && variant == 0) {
        flags = 0x207;
        D_800BCEA8 = 0;
    } else if (mission == 4 && variant == 1) {
        flags = 0x100;
        D_800BCEA8 = 1;
    } else if (mission == 4 && variant == 2) {
        flags = 0x8000;
        D_800BCEA8 = 2;
    } else if (mission == 7 && variant == 0) {
        flags = 0x2001;
        special = 1;
        D_800BCEA8 = 3;
    } else if (mission == 7 && variant == 1) {
        flags = 0x8000;
        D_800BCEA8 = 4;
    } else if (mission == 7 && variant == 2) {
        flags = 0x101;
        D_800BCEA8 = 5;
    } else if (mission == 9 && variant == 0) {
        flags = 0x400;
        D_800BCEA8 = 6;
    } else if (mission == 9 && variant == 1) {
        flags = 0x401;
        D_800BCEA8 = 7;
    } else if (mission == 14) {
        flags = 0x101;
        D_800BCEA8 = 8;
    } else if (mission == 24) {
        flags = 0x402;
        D_800BCEA8 = 9;
    } else if (mission == 25) {
        flags = 0x102;
        D_800BCEA8 = 10;
    } else if (mission == 29 && variant == 0) {
        flags = 0x208;
        D_800BCEA8 = 11;
    } else if (mission == 29 && variant == 1) {
        flags = 0x803;
        D_800BCEA8 = 12;
    } else if (mission == 29 && variant == 2) {
        flags = 0x8000;
        D_800BCEA8 = 13;
    } else if (mission == 31) {
        flags = 0x4009;
        special = 1;
        D_800BCEA8 = 14;
    } else if (mission == 33) {
        flags = 0x104;
        D_800BCEA8 = 15;
    } else if (mission == 34) {
        flags = 0x2003;
        special = 1;
        D_800BCEA8 = 16;
    } else if (mission == 41 && variant == 0) {
        flags = 0x2006;
        special = 1;
        D_800BCEA8 = 17;
    } else if (mission == 41 && variant == 1) {
        flags = 0x105;
        D_800BCEA8 = 18;
    } else if (mission == 42) {
        flags = 0x1000;
        D_800BCEA8 = 19;
    } else if (mission == 44 && variant == 0) {
        flags = 0x803;
        D_800BCEA8 = 20;
    } else if (mission == 44 && variant == 1) {
        flags = 0x20B;
        D_800BCEA8 = 21;
    } else if (mission == 44 && variant == 2) {
        flags = 0x8000;
        D_800BCEA8 = 22;
    } else if (mission == 50) {
        flags = 0x2003;
        special = 1;
        D_800BCEA8 = 23;
    }
    D_800BD058 = flags;
    func_800428EC();
    if (flags & 0x6000) {
        D_800BCEB4->f1C = 0xFF;
        D_800BCEB4->f14 = 0;
    } else if (flags & 0x8000) {
        D_800BCEB4->f1C = 0;
    } else {
        D_800BCEB4->f1C = 1;
        D_800BCEB4->f14 = 5400;
    }
    func_800849EC();
    func_8004CE9C();
    if (~flags & 0x8000)
        func_80073928(flags);
    func_8007961C(flags);
    if (special) {
        func_80076DBC();
    } else if (flags & 0x8000) {
        func_800762D0();
        D_800BCEB4->f8 = 0;
    } else if (flags & 0x1000) {
        func_800762B0();
    } else {
        func_800762D0();
    }
    D_800BCE60->f0 |= 0x10000000;
    func_80030464();
    func_8002CC44(0, 0, 0);
    if (flags & 0x300) {
        entry = &D_800B3B94[flags & 0xFF];
        pose.f0.vx = entry->f0.vx;
        pose.f0.vy = entry->f0.vy - 0x1000000;
        pose.f0.vz = entry->f0.vz;
        pose.f10.vx = 0;
        pose.f10.vy = entry->f10.vy;
        pose.f10.vz = 0;
        radius = 0x6000;
        if (D_800BCE60->f38C == 33)
            radius = 0x9000;
        if (D_800BCE60->f394 == 0) {
            angle = entry->f10.vy + 0x2000;
        } else if (D_800BCE60->f394 == 1) {
            angle = (rand() & 0x3FF) + 0x1E00;
            angle = entry->f10.vy + angle;
        } else if (D_800BCE60->f394 >= 2) {
            offset = (rand() & 0xFFF) + 0x1800;
            angle = entry->f10.vy + offset;
            pose.f10.vy = angle - 0x2000;
        }
        x = radius * angleSinTable[angle & 0x3FFF];
        z = radius * angleSinTable[(angle & 0x3FFF) + 0x1000];
        pose.f0.vx += x >> 2;
        pose.f0.vz += z >> 2;
    } else if (flags & 0xC00) {
        pose.f0.vx = 0;
        pose.f0.vy = -0x2710000;
        pose.f0.vz = 0;
        pose.f10.vx = 0;
        pose.f10.vy = 0;
        pose.f10.vz = 0;
    } else if (flags & 0x1000) {
        pose.f0.vx = 0;
        pose.f0.vy = -0x2710000;
        pose.f0.vz = 0;
        pose.f10.vx = 0;
        pose.f10.vy = 0;
        pose.f10.vz = 0;
    } else {
        if (!D_800BD05C) {
            pose.f0 = D_800BCE5C[0]->f8;
            pose.f0.vy = -0x2710000;
            pose.f10.vx = 0;
            pose.f10.vy = D_800BCE5C[0]->f18.vy;
            pose.f10.vz = 0;
            savedPose = pose;
        } else {
            pose = savedPose;
        }
        D_800BD05C++;
    }
    if (!(flags & 0x6000))
        func_80072780(&pose);
    func_8004DC38();
    func_8004E80C();
    func_8003A07C();
}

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
            selectDisplayMessage(id);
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

s32 func_8002DF40(u32, s32, s32);
s32 func_800304EC(void);
s32 func_8004E060(void);
void func_80079924(void);

void func_8005BE0C(void)
{
    s32 id = 0xFF;
    s32 state = func_8006CB30();
    s32 end;
    s32 trigger;
    s32 flags;

    if (D_800BCE54->f8 & 2) {
        if (state & 0x7000) {
            func_80056518();
            D_800BCEB4->f25 = D_800BCEB4->f28;
            D_800BCE54->f8 = D_800BCEB4->f28;
            func_80032F18(0x2000, 1);
            D_800BCE60->f0 |= 0x10000000;
            return;
        }
        flags = D_800BD058;
        if (flags & 0x300) {
            id = 0xC;
            trigger = end = 270;
            if (D_800BCE54->fC == 0) {
                func_8002DF40(0, 0, 150);
                func_8002DF40(1, 30, 150);
                func_8002DF40(2, 20, 150);
            }
        } else if (flags & 0x400) {
            id = 0x14;
            trigger = end = 360;
        } else if (flags & 0x800) {
            id = 0x2B;
            trigger = end = 360;
        } else if (flags & 0x6000) {
            id = 0x31;
            end = 120;
            trigger = -1;
        } else if (flags & 0x1000) {
            id = 0x2F;
            trigger = end = 180;
        } else if (flags & 0x8000) {
            trigger = end = 90;
            state = 0x200;
        }
        if (D_800BCE54->fC == trigger) {
            D_800BCEB4->f31 = 2;
            D_800BCEB4->f30 = 1;
            D_800BCEB4->f32 = 30;
            D_800BCEB4->f1A = 0;
        }
        if ((state & 0x200) && D_800BCE54->fC > end && !func_8005650C() && !D_800BCEB4->f30) {
            func_8004E060();
            if (!D_800BCEB4->f29)
                func_800304EC();
            else
                func_8003048C();
            func_80037E50();
        }
    } else if (D_800BCE54->f8 & 0x20) {
        if (state & 0x7000) {
            func_80056518();
            D_800BCEB4->f25 = D_800BCEB4->f28;
            D_800BCE54->f8 = D_800BCEB4->f28;
            func_80032F18(0x2000, 1);
            D_800BCE60->f0 |= 0x10000000;
        }
        if (D_800BCE54->fC == 120) {
            D_800BCEB4->f31 = 2;
            D_800BCEB4->f30 = 1;
            D_800BCEB4->f32 = 30;
            D_800BCEB4->f1A = 0;
        }
        if (D_800BCE54->fC >= 120 && !func_8005650C() && !D_800BCEB4->f30) {
            func_8004E060();
            if (!D_800BCEB4->f29)
                func_800304EC();
            else
                func_8003048C();
            func_80037E50();
        }
    } else if (D_800BCE54->f8) {
        flags = D_800BD058;
        if (flags & 0x300)
            id = 0x29;
        else if (flags & 0x400)
            id = 0x2A;
        else if (flags & 0x800)
            id = 0x2C;
        else if (flags & 0x1000)
            id = 0x30;
        if (!D_800BCE54->fC)
            func_80056518();
        if (D_800BCE54->fC >= 120) {
            func_8004E060();
            func_8003048C();
            func_80056518();
            D_800BCEB4->f25 = D_800BCEB4->f28;
            func_80032F18(0x1000, D_800BCEB4->f28);
            func_80079924();
        }
    } else if (D_800BCE54->fC >= 150 && !func_8005650C()) {
        func_8004E060();
        if (!D_800BCEB4->f29)
            func_800304EC();
        else
            func_8003048C();
        func_80037E50();
    }
    if (!D_800BCE54->fC && id != 0xFF)
        selectDisplayMessage(id);
}

void func_80073A30(void);

void func_8005C270(void)
{
    Unk800B1FC4 *entry = &D_800B1FC4[D_800BCEA8];
    s32 state;
    u8 mode;

    if (D_800BCE54->f4 == 0x400) {
        func_8005BC64();
        return;
    }
    if (D_800BCE54->f4 == 0x2000) {
        func_8005BE0C();
        return;
    }
    if (D_800BCE54->f4 == 0x1000)
        return;
    state = func_8006CB30();
    mode = entry->f0;
    if (mode != 7 && (~state & 0x200)) {
        if (mode == 2 || mode == 3 ||
            ((mode == 0 || mode == 1 || mode == 5 || mode == 6 || mode == 4) &&
             D_800BCE54->fC < 300)) {
            if (~state & 0x40) {
                if (D_800BCE60->input.fC & 0x40) {
                    func_80073A30();
                    func_8004291C(9);
                    func_8002937C();
                    D_800BCEB4->f14 = 0;
                    D_800BCEB4->f1C = 0xFF;
                }
                if (D_800BCE54->fC & 0x10) {
                    D_800BCE54->f14 = func_8003563C(D_800BCE54->f10, D_800BCE54->f14,
                                                    0x50, 0xD0, 0x8300, "PRESS START BUTTON");
                    D_800BCE54->f14 = func_8003563C(D_800BCE54->f10, D_800BCE54->f14,
                                                    0x60, 0xD8, 0x8300, "FOR AUTO PILOT");
                }
            }
        }
    }
    if (D_800BCE54->fC == 3600)
        selectDisplayMessage(10);
    if (state & 0x7000)
        func_80032F18(0x2000, 1);
    else if (D_800BCE54->fC >= 5400)
        func_80032F18(0x2000, 4);
    else if (state & 0x80)
        func_80032F18(0x2000, 2);
    else if (state & 0x100)
        func_80032F18(0x2000, 0x10);
    else if (state & 0x200)
        func_80032F18(0x2000, 0);
    else if (entry->f0 == 7) {
        if (D_800BCEB4->f8 >= 390) {
            func_80032F18(0x2000, 2);
            D_800BCEB4->f2F = 1;
        }
        if (D_800BCEB4->f8 < 0) {
            func_80032F18(0x2000, 0x20);
            D_800BCEB4->f2F = 0;
        }
        if (D_800BCE54->fC == 900) {
            if (D_800BCEB4->fA == 1) {
                func_80032F18(0x2000, 2);
                D_800BCEB4->f2F = 1;
            } else {
                func_80032F18(0x2000, 0x20);
                D_800BCEB4->f2F = 0;
            }
        }
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005C5B0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005C680);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005C990);

void func_8005CB48(HudState *h, u_long *ot, AltitudePackets *p)
{
    SPRT *sprite;
    DR_AREA *clip, *restore;
    s32 value;
    s32 scroll;
    s32 x;
    s32 i;
    s32 y;
    RECT rect;

    value = (-(h->altitude >> 12) * 2) / 3;
    scroll = (value / 10) % 10;
    if (value > 99999)
        value = 99999;
    else if (value < -9999)
        value = -9999;
    if (value < 0) {
        sprite = p->sprites + 12;
        func_8003B7B0(11, 243, 103, 0, sprite, h->color);
        value = -value;
        addPrim(ot, p->sprites + 12);
    }
    sprite = p->sprites + 7;
    x = 283;
    for (i = 0; i < 5; i++) {
        func_8003B7B0(value % 10, x, 102, 1, sprite, h->color);
        value /= 10;
        addPrim(ot, sprite);
        if (!value)
            break;
        x -= 10;
        sprite++;
    }
    sprite = p->sprites;
    sprite->r0 = h->r;
    sprite->g0 = h->g;
    sprite->b0 = h->b;
    sprite++;
    sprite->r0 = h->r;
    sprite->g0 = h->g;
    sprite->b0 = h->b;
    sprite++;
    if (scroll < 0)
        scroll += 10;
    i = 2;
    y = scroll + 96;
    for (; i < 7; i++) {
        sprite->r0 = h->r;
        sprite->g0 = h->g;
        sprite->b0 = h->b;
        sprite->y0 = (i - 3) * 10 + y;
        sprite++;
    }
    rect.x = 302;
    rect.y = 96;
    rect.w = 6;
    rect.h = 40;
    if (D_800BCE60->f4 == 1)
        rect.y += 256;
    clip = &p->area[0];
    SetDrawArea(clip, &rect);
    rect.x = 0;
    rect.y = 0;
    rect.w = 320;
    rect.h = 240;
    if (D_800BCE60->f4 == 1)
        rect.y += 256;
    restore = &p->area[1];
    SetDrawArea(restore, &rect);
    CatPrim(p->sprites + 1, clip);
    CatPrim(clip, p->sprites + 2);
    CatPrim(p->sprites + 6, restore);
    addPrims(ot, p->sprites, restore);
}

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

void func_8005D000(HudState *h, u_long *ot, SPRT *p)
{
    s32 left, right;
    s32 color;
    SPRT *marker;

    if (h->mode == 1 && h->frames < 1800) {
        left = h->frames / 30;
        right = (h->frames % 30) * 100 / 30;
    } else {
        left = h->frames / 1800;
        right = (h->frames / 30) % 60;
    }
    if (h->mode == 1 || h->r)
        color = 1;
    else
        color = 0;
    marker = p + 2;
    func_8003B7B0(left / 10, 24, 211, 1, marker, color);
    marker = p + 3;
    func_8003B7B0(left % 10, 34, 211, 1, marker, color);
    marker = p + 4;
    func_8003B7B0(10, 44, 211, 1, marker, color);
    marker = p + 5;
    func_8003B7B0(right / 10, 49, 211, 1, marker, color);
    marker = p + 6;
    func_8003B7B0(right % 10, 59, 211, 1, marker, color);
    if (h->mode == 1) {
        p->r0 = 0x83;
        p->g0 = 0;
        p->b0 = 0;
    } else {
        p->r0 = h->r;
        p->g0 = h->g;
        p->b0 = h->b;
    }
    marker = p + 1;
    if (h->mode == 1) {
        if (h->frames & 4)
            marker->r0 = 0;
        else
            marker->r0 = 0x83;
        marker->g0 = 0;
        marker->b0 = 0;
    } else if ((h->frames * 2 / 15) & 1) {
        marker->r0 = 0;
        marker->g0 = 0;
        marker->b0 = 0;
    } else {
        marker->r0 = h->r;
        marker->g0 = h->g;
        marker->b0 = h->b;
    }
    addPrims(ot, p, &p[6]);
}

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

void func_8005D468(HudState *h, u_long *ot, SPRT *p)
{
    SPRT *sprite;
    s32 level;
    s32 percent;
    s32 row;
    u8 red, green;

    if (h->gauge > 4096)
        level = 4096;
    else if (h->gauge < 0)
        level = 0;
    else
        level = h->gauge;
    percent = (level * 100) >> 12;
    sprite = p;
    sprite->r0 = h->r;
    sprite->g0 = h->g;
    sprite->b0 = h->b;
    sprite++;
    if (D_800C6D60.fF && (h->flags & 0x20)) {
        sprite->r0 = h->r;
        sprite->g0 = h->g;
        sprite->b0 = h->b;
    } else {
        green = (percent * 0x83) / 100;
        red = 0x83 - green;
        if (percent < 20 && (h->frames & 1))
            red >>= 2;
        sprite->r0 = red;
        sprite->g0 = green;
        sprite->b0 = 0;
    }
    row = 15 - (level >> 8);
    if (row < 0)
        row = 0;
    row = (row & 3) + (row & 12) * 16;
    sprite->clut = row + 0x7E18;
    addPrims(ot, p, p + 1);
    if (h->flags & 0x20) {
        sprite = p + 2;
        if (D_800C6D60.fF) {
            sprite->r0 = h->r;
            sprite->g0 = h->g;
            sprite->b0 = h->b;
        } else {
            sprite->r0 = red;
            sprite->g0 = green;
            sprite->b0 = 0;
        }
        addPrim(ot, p + 2);
    }
    percent = 100 - percent;
    sprite = p + 3;
    if (percent >= 100) {
        func_8003B7B0(1, 238, 219, 1, sprite, h->color);
        addPrim(ot, sprite);
        sprite++;
    }
    if (percent >= 10) {
        func_8003B7B0((percent / 10) % 10, 244, 219, 1, sprite, h->color);
        addPrim(ot, sprite);
        sprite++;
    }
    func_8003B7B0(percent % 10, 252, 219, 1, sprite, h->color);
    addPrim(ot, sprite);
}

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

/* The three words HudState has as padding at 0x10: a count shown as a
 * number, the number of marks, and how many of them are dimmed. */
typedef struct {
    char pad0[0x10];
    s32 count;
    s32 marks;
    s32 dim;
} HudCounts;
#define COUNTS(h) ((HudCounts *)(h))

/* The marks row and the count under it: the base sprite, one sprite per
 * mark (dimmed below dim or below marks - count), then up to three digits. */
void func_8005D998(HudState *h, u_long *ot, void *arg2)
{
    SPRT *base = arg2;
    SPRT *sprite = arg2;
    s32 i;
    s32 used;

    sprite->r0 = h->r;
    sprite->g0 = h->g;
    sprite->b0 = h->b;
    addPrim(ot, sprite);
    sprite++;
    used = COUNTS(h)->marks - COUNTS(h)->count;
    for (i = 0; i < COUNTS(h)->marks; i++) {
        if (i < COUNTS(h)->dim || i < used) {
            sprite->r0 = h->r >> 2;
            sprite->g0 = h->g >> 2;
            sprite->b0 = h->b >> 2;
        } else {
            sprite->r0 = h->r;
            sprite->g0 = h->g;
            sprite->b0 = h->b;
        }
        addPrim(ot, sprite);
        sprite++;
    }
    if (COUNTS(h)->count >= 100) {
        sprite = base + 7;
        func_8003B7B0(1, 237, 200, 1, sprite, h->color);
        addPrim(ot, sprite);
    }
    sprite = base + 8;
    if (COUNTS(h)->count >= 10) {
        func_8003B7B0(COUNTS(h)->count / 10 % 10, 243, 200, 1, sprite, h->color);
        addPrim(ot, sprite);
    }
    sprite = base + 9;
    func_8003B7B0(COUNTS(h)->count % 10, 251, 200, 1, sprite, h->color);
    addPrim(ot, sprite);
}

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

void func_8005DE40(HudState *arg0, u_long *arg1, void *arg2)
{
    u_long *ot;
    char *d;
    int i;

    ot = arg1;
    i = 0;
    d = (char *)arg2 + 6;
loop1:
    d[-2] = arg0->r;
    d[-1] = arg0->g;
    d[0] = arg0->b;
    i = i + 1;
    d += 0x14;
    if (i < 2) goto loop1; /* FAKE(goto): closes the first copy loop; a do-while here does not match */

    i = 0;
    d = (char *)arg2 + 0x2E;
loop2:
    d[-2] = arg0->lineR >> 1;
    d[-1] = arg0->lineG >> 1;
    d[0] = arg0->lineB >> 1;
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

void func_8005E018(HudState *arg0, u_long *arg1, void *arg2)
{
    u8 *d = (u8 *)arg2;
    u8 *p;

    p = d + 0x28;
    p[4] = arg0->lineR >> 1;
    p[5] = arg0->lineG >> 1;
    p[6] = arg0->lineB >> 1;

    p = d + 0x38;
    p[4] = arg0->lineR >> 1;
    p[5] = arg0->lineG >> 1;
    p[6] = arg0->lineB >> 1;

    d[4] = arg0->r >> 1;
    d[5] = arg0->g >> 1;
    d[6] = arg0->b >> 1;

    p = d + 0x14;
    p[4] = arg0->r >> 1;
    p[5] = arg0->g >> 1;
    p[6] = arg0->b >> 1;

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

void func_8005E178(HudState *arg0, u_long *arg1, Unk8005E178 *arg2)
{
    if (arg0->flags & 1) {
        func_8005C680(arg0, arg1, arg2->f8);
    }
    if (arg0->flags & 2) {
        func_8005CB48(arg0, arg1, &arg2->altitude);
    }
    if (arg0->flags & 4) {
        func_8005D000(arg0, arg1, arg2->f1B8);
    }
    if (arg0->flags & 0x10) {
        func_8005D468(arg0, arg1, arg2->f30C);
    }
    if (arg0->flags & 8) {
        func_8005D998(arg0, arg1, arg2->f244);
    }
    if (arg0->flags & 0x40) {
        func_8005DE40(arg0, arg1, arg2->f384);
    }
    if (arg0->flags & 0x80) {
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

int func_8005E460(int a0, int a1, int a2)
{
    Unk800BCE54 *g;
    unsigned short *p;
    unsigned s0;

    g = D_800BCE54;
    p = (u16 *)((a1 << 9) + ((a0 << 1) + (s32)g->f244.f4));
    s0 = *p;
    if (a2) {
        *p = a2 | (s0 & 0xFE00);
        if (g->f0 & 2) {
            func_8007EB30(a0, a1, a2, s0 & 0x1FF);
        }
    }
    return s0 & 0x1FF;
}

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

/* Fades `count` 15-bit colours from src into dst towards the far colour (the
   three bytes at arg3, scaled by 16) by the factor val, keeping bit 15. A
   zero colour stays zero. */
void func_8005EB20(unsigned short *dst, unsigned short *src, int count, int arg3, int val)
{
    int i;
    unsigned int v;
    unsigned int r;
    unsigned char *p = (unsigned char *)arg3;
    unsigned int a, b, c;

    a = p[0] << 4;
    b = p[1] << 4;
    c = p[2] << 4;
    gte_ctc2(a, 21);
    gte_ctc2(b, 22);
    gte_ctc2(c, 23);
    gte_mtc2(val, 8);

    for (i = 0; i < count; i++)
    {
        v = *src++;
        if (v != 0)
        {
            gte_mtc2(v, 28);
            gte_nop();
            gte_intpl();
            gte_mfc2(r, 29);
            if (v & 0x8000)
            {
                r |= 0x8000;
            }
        }
        else
        {
            r = 0;
        }
        *dst++ = r;
    }
}

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_800581C4", D_8002456C);

extern char D_8002456C[];
extern char D_800BCDCC[];
extern int printf(const char *fmt, ...);

void func_8005EBB8(int arg0, short *p, int n)
{
    unsigned short a[0x400];
    unsigned short b[0x400];
    RECT st;
    RECT rect;
    int s1, s2, s6, s7, i, k;

    st = *(RECT *)D_800BCDCC;
    DrawSync(0);
    if (StoreImage(&st, (u_long *)a) == -1)
        printf(D_8002456C);
    DrawSync(0);
    s2 = 0x140;
    s6 = 0x180;
    s1 = 0;
    s7 = 0xF0;
    i = 0;
    do {
        func_8005EB20(b, a, 0x400, arg0, rsin(i << 6));
        if (i & 1) {
            rect.x = s1;
            s1 += 0x40;
            rect.y = s7;
            rect.w = 0x10;
            rect.h = 0x10;
            if (s1 >= 0x100) {
                s1 = 0;
                s7 = 0x1F0;
            }
            LoadImage(&rect, (u_long *)b);
            rect.x += 0x10;
            LoadImage(&rect, (u_long *)(b + 0x100));
            rect.x += 0x10;
            LoadImage(&rect, (u_long *)(b + 0x200));
            rect.x += 0x10;
            LoadImage(&rect, (u_long *)(b + 0x300));
        } else {
            rect.x = s2;
            s2 += 0x10;
            rect.h = 0x40;
            rect.y = s6;
            rect.w = 0x10;
            if (s2 >= 0x180) {
                s2 = 0x140;
                s6 += 0x40;
            }
            LoadImage(&rect, (u_long *)b);
        }
        i++;
        DrawSync(0);
    } while (i < 0x10);
    for (k = 0; k < n; k++) {
        p[3] = a[p[0]];
        p += 6;
    }
}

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

int func_8005F124(VECTOR *points, int count)
{
    int right = 0;
    int i;

    for (i = 1; i < count; i++) {
        if (points[right].vx < points[i].vx)
            right = i;
    }
    return right;
}

int func_8005F174(VECTOR *points, int count)
{
    int left = 0;
    int i;

    for (i = 1; i < count; i++) {
        if (points[left].vx > points[i].vx)
            left = i;
    }
    return left;
}

s32 func_8005F1C4(VECTOR *v, s32 count)
{
    DVECTOR buf[3];
    DVECTOR *xy = buf;
    s32 i, positive;

    positive = 0;
    xy[0].vx = 0;
    xy[0].vy = 0;
    xy[2].vx = v[count - 1].vx >> 1;
    xy[2].vy = v[count - 1].vz >> 1;
    for (i = 0; i < count; i++) {
        xy[1] = xy[2];
        xy[2].vx = v->vx >> 1;
        xy[2].vy = v->vz >> 1;
        if (NormalClip(*(int *)&xy[0], *(int *)&xy[1], *(int *)&xy[2]) > 0)
            positive++;
        v++;
    }
    if (positive == 0 || positive == count)
        i = 1;
    else
        i = 0;
    return i;
}

#define GRID_OUTCODE(p, code, left, top, right, bottom)\
    {                                                 \
        if ((p)->vx < left) (code) |= 1;              \
        else if ((p)->vx > right) (code) |= 2;        \
        if ((p)->vy < top) (code) |= 4;               \
        else if ((p)->vy > bottom) (code) |= 8;       \
    }

s32 func_8005F2B4(s32 *first, s32 *second, int width, int height)
{
    DVECTOR *a = (DVECTOR *)first;
    DVECTOR *b = (DVECTOR *)second;
    DVECTOR *tmp;
    s32 codeA, codeB, edge, i;
    s32 left = -width, top = -height;

    codeA = codeB = 0;
    GRID_OUTCODE(a, codeA, left, top, width, height);
    GRID_OUTCODE(b, codeB, left, top, width, height);
    for (i = 0; i < 8; i++) {
        if (codeA & codeB)
            return 0;
        if (!(codeA | codeB))
            return 1;
        if (!codeA) {
            tmp = a;
            a = b;
            b = tmp;
            codeB = 0;
        } else if (codeA & 3) {
            edge = codeA & 1 ? left : width;
            a->vy += (b->vy - a->vy) * (edge - a->vx) / (b->vx - a->vx);
            a->vx = edge;
        } else if (codeA & 12) {
            edge = codeA & 4 ? top : height;
            a->vx += (b->vx - a->vx) * (edge - a->vy) / (b->vy - a->vy);
            a->vy = edge;
        }
        codeA = 0;
        GRID_OUTCODE(a, codeA, left, top, width, height);
    }
    return 1;
}

#undef GRID_OUTCODE

s32 func_8005F510(VECTOR *origin, VECTOR *ray, s32 planeY, VECTOR *out)
{
    s32 clamp, extent;
    s32 dy = planeY - origin->vy;

    if (ray->vy > 0) {
        if (planeY < origin->vy)
            return 0;
        out->vx = ray->vx * dy / ray->vy;
        out->vz = ray->vz * dy / ray->vy;
        out->vy = dy;
    } else if (ray->vy < 0) {
        if (planeY > origin->vy)
            return 0;
        out->vx = ray->vx * dy / ray->vy;
        out->vz = ray->vz * dy / ray->vy;
        out->vy = dy;
    } else {
        if (planeY != origin->vy)
            return 0;
        out->vx = ray->vx;
        out->vz = ray->vz;
        out->vy = dy;
    }
    extent = ray->vx;
    clamp = extent >= 0 ? out->vx > extent : out->vx < extent;
    if (clamp) {
        out->vx = extent;
        out->vy = ray->vy;
    }
    extent = ray->vz;
    clamp = extent >= 0 ? out->vz > extent : out->vz < extent;
    if (clamp) {
        out->vz = extent;
        out->vy = ray->vy;
    }
    return out->vy != ray->vy;
}

VECTOR *func_8005F734(SVECTOR *v, VECTOR *out, VECTOR *unused, int d) {
    VECTOR t;
    t.vx = v->vx * v->vz / d;
    t.vy = v->vy * v->vz / d;
    t.vz = v->vz;
    return ApplyRotMatrixLV(&t, out);
}

void func_8005F7FC(VECTOR *arg0, DVECTOR *out)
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
    out->vx = ofx + v.vx * h / v.vz;
    out->vy = ofy + v.vy * h / v.vz;
}

extern s32 D_800BD068, D_800BD06C;
extern MATRIX D_800B2BF8;

#define COPY_TERRAIN_XYZ(dst, src) { \
    (dst)->vx = (src).vx; \
    (dst)->vy = (src).vy; \
    (dst)->vz = (src).vz; \
}

#define CLAMP_TERRAIN_AXIS(point, axis) \
    ((point)->axis = (point)->axis < -32768 ? -32768 : (point)->axis > 32767 ? 32767 : (point)->axis)

/* Project the view onto the two horizontal planes and order the footprint
 * vertices. The caller uses the minima to place the grid in world space. */
void func_8005F90C(RECT *view, VECTOR *position, SVECTOR *rotation, TerrainGrid *grid)
{
    struct {
        VECTOR v[24], candidates[4];
        s32 indices[8];
        SVECTOR corners[4], clip[4];
        MATRIX rot, inv, projection;
    } work, *p = &work;
    VECTOR pos;
    DVECTOR screen[8];
    union {
        s32 ids[4];
        VECTOR tmp;
    } scratch;
    s32 order[4], rest[2];
    VECTOR active[3];
    VECTOR points[7];
    VECTOR *origin = &pos;
    long flag, depth;
    s32 distance, x, z, below, mask, selected, i, n, leftIndex;
    s32 left, right, leftCorner, rightCorner, remaining, planes, opposite;
    s32 minX, minZ, diff, available, bit;

    grid->count = 0;
    distance = func_800A70E8();
    x = (view->w >> 1) * 32767 / distance;
    z = (view->h >> 1) * 32767 / distance;
    origin->vx = position->vx >> 12;
    origin->vy = position->vy >> 12;
    origin->vz = position->vz >> 12;
    grid->position.vx = origin->vx;
    grid->position.vy = origin->vy;
    grid->position.vz = origin->vz;
    grid->rotation.vx = rotation->vx;
    grid->rotation.vy = rotation->vy;
    grid->rotation.vz = rotation->vz;

    below = origin->vy < -3000;
    p->corners[0].vx = rotation->vx;
    p->corners[0].vy = 0;
    p->corners[0].vz = rotation->vz;
    RotMatrixYXZ(p->corners, &p->rot);
    TransposeMatrix(&p->rot, &p->inv);
    p->rot.t[0] = p->rot.t[1] = p->rot.t[2] = 0;
    p->inv.t[0] = p->inv.t[1] = p->inv.t[2] = 0;
    p->corners[0].vz = 32767;
    p->corners[0].vx = -x;
    p->corners[0].vy = -z;
    p->corners[1].vz = 32767;
    p->corners[1].vx = x;
    p->corners[1].vy = -z;
    p->corners[2].vz = 32767;
    p->corners[2].vx = x;
    p->corners[2].vy = z;
    p->corners[3].vz = 32767;
    p->corners[3].vx = -x;
    p->corners[3].vy = z;

    /* Bits in mask correspond to v[] indices. The first four are corner
     * rays, 4..7 are clipped endpoints, 8..11 intersect Y=0 and 12..15
     * intersect Y=-3000. The selected mask indexes output slots. */
    mask = 15;
    selected = 0x25;
    SetRotMatrix(&p->rot);
    i = 0;
    SetTransMatrix(&p->rot);
    RotTrans(&p->corners[0], &p->v[0], &flag);
    RotTrans(&p->corners[1], &p->v[1], &flag);
    RotTrans(&p->corners[2], &p->v[2], &flag);
    RotTrans(&p->corners[3], &p->v[3], &flag);
    p->projection = D_800B2BF8;
    p->indices[0] = -1;
    p->indices[2] = func_8005F174(p->v, 4);
    p->indices[5] = func_8005F124(p->v, 4);
    for (; i < 4; i++) {
        if (func_8005F510(origin, &p->v[i], 0, &p->v[i + 8]))
            mask |= 0x100 << i;
        if (func_8005F510(origin, &p->v[i], -3000, &p->v[i + 12]))
            mask |= 0x1000 << i;
    }

    if (mask & 0xF00) {
        SetRotMatrix(&p->projection);
        SetTransMatrix(&p->projection);
        func_8005F7FC(&p->v[8], &screen[0]);
        func_8005F7FC(&p->v[9], &screen[1]);
        func_8005F7FC(&p->v[10], &screen[2]);
        func_8005F7FC(&p->v[11], &screen[3]);
        p->v[16].vx = screen[0].vx;
        p->v[16].vy = 0;
        p->v[16].vz = screen[0].vy;
        p->v[17].vx = screen[1].vx;
        p->v[17].vy = 0;
        p->v[17].vz = screen[1].vy;
        p->v[18].vx = screen[2].vx;
        p->v[18].vy = 0;
        p->v[18].vz = screen[2].vy;
        p->v[19].vx = screen[3].vx;
        p->v[19].vy = 0;
        p->v[19].vz = screen[3].vy;
    }
    if (mask & 0xF000) {
        SetRotMatrix(&p->projection);
        SetTransMatrix(&p->projection);
        func_8005F7FC(&p->v[12], &screen[4]);
        func_8005F7FC(&p->v[13], &screen[5]);
        func_8005F7FC(&p->v[14], &screen[6]);
        func_8005F7FC(&p->v[15], &screen[7]);
        p->v[20].vx = screen[4].vx;
        p->v[20].vy = 0;
        p->v[20].vz = screen[4].vy;
        p->v[21].vx = screen[5].vx;
        p->v[21].vy = 0;
        p->v[21].vz = screen[5].vy;
        p->v[22].vx = screen[6].vx;
        p->v[22].vy = 0;
        p->v[22].vz = screen[6].vy;
        p->v[23].vx = screen[7].vx;
        p->v[23].vy = 0;
        p->v[23].vz = screen[7].vy;
    }
    if (below && !(mask & 0xFF00))
        return;

    p->corners[0].vx = -32768;
    p->corners[0].vy = -pos.vy;
    p->corners[0].vz = 32767;
    p->corners[1].vx = 32767;
    p->corners[1].vy = -pos.vy;
    p->corners[1].vz = 32767;
    p->corners[2].vx = -32768;
    p->corners[2].vy = -pos.vy - 3000;
    p->corners[2].vz = 32767;
    p->corners[3].vx = 32767;
    p->corners[3].vy = -pos.vy - 3000;
    p->corners[3].vz = 32767;
    SetRotMatrix(&p->inv);
    RotTransPers(&p->corners[0], (int *)&p->clip[0], &depth, &flag);
    RotTransPers(&p->corners[1], (int *)&p->clip[1], &depth, &flag);
    RotTransPers(&p->corners[2], (int *)&p->clip[2], &depth, &flag);
    RotTransPers(&p->corners[3], (int *)&p->clip[3], &depth, &flag);
    SetRotMatrix(&p->rot);
    if (func_8005F2B4((s32 *)&p->clip[0], (s32 *)&p->clip[1], view->w >> 1, view->h >> 1)) {
        p->clip[1].vz = p->clip[0].vz = 32767;
        func_8005F734(&p->clip[0], &p->v[4], origin, distance);
        func_8005F734(&p->clip[1], &p->v[5], origin, distance);
        mask |= 0x30;
        selected |= 0x18;
        p->indices[3] = 4;
        p->indices[4] = 5;
    }
    if (func_8005F2B4((s32 *)&p->clip[2], (s32 *)&p->clip[3], view->w >> 1, view->h >> 1)) {
        p->clip[3].vz = p->clip[2].vz = 32767;
        func_8005F734(&p->clip[2], &p->v[6], origin, distance);
        func_8005F734(&p->clip[3], &p->v[7], origin, distance);
        mask |= 0xC0;
        if ((~selected & 8) || ((selected & 8) && p->v[6].vx < p->v[4].vx)) {
            p->indices[3] = 6;
            selected |= 8;
        }
        if ((~selected & 16) || ((selected & 16) && p->v[7].vx > p->v[5].vx)) {
            p->indices[4] = 7;
            selected |= 16;
        }
    }

    i = 0;
    if (below) {
        if ((mask & 0xF00) == 0xF00 || ((mask & 0xF000) == 0xF000 && origin->vy != 0))
            i = 1;
    } else if ((mask & 0xF00) == 0xF00 || ((mask & 0xF000) == 0xF000 && origin->vy != -3000)) {
        i = 1;
    }

    /* An incomplete plane needs the clipped endpoints as well. */
    if (!i) {
        s32 right, left;
        remaining = 0;
        if (below) {
            s32 leftCorner, rightCorner;
            s32 nearIndex;
            s32 n;
            selected &= ~1;
            n = 0;
            for (; i < 4; i++) {
                if (mask & (0x1000 << i)) {
                    remaining = i + 12;
                    scratch.ids[n] = remaining;
                    COPY_TERRAIN_XYZ(&p->candidates[n], p->v[i + 12]);
                    n++;
                }
            }
            switch (n) {
            case 1:
                if (selected & 8) selected &= ~4;
                if (selected & 16) selected &= ~32;
                selected |= 1;
                p->indices[0] = scratch.ids[0];
                break;
            case 2:
                right = func_8005F124(&p->candidates[0], 2);
                left = func_8005F174(&p->candidates[0], 2);
                p->indices[1] = scratch.ids[left];
                p->indices[6] = scratch.ids[right];
                selected |= 0x42;
                break;
            case 3: {
                right = func_8005F124(&p->candidates[0], 3);
                left = func_8005F174(&p->candidates[0], 3);
                p->indices[1] = scratch.ids[left];
                p->indices[6] = scratch.ids[right];
                selected |= 0x42;
                available = 7 & ~(1 << right);
                available &= ~(1 << left);
                for (i = 0; i < 3; i++) {
                    bit = 1 << i;
                    if (available & bit) {
                        remaining = i;
                        break;
                    }
                }
                p->indices[0] = scratch.ids[remaining];
                selected |= 1;
                if (mask & (0x100 << (scratch.ids[left] - 12))) {
                    p->indices[2] = scratch.ids[left] - 4;
                    selected |= 4;
                }
                if (mask & (0x100 << (scratch.ids[right] - 12))) {
                    p->indices[5] = scratch.ids[right] - 4;
                    selected |= 32;
                }
                break;
            }
            /* Retained from the original switch. When Y < -3000, a full
             * set of four hits takes the complete-plane path above. */
            case 4: {
                s32 diff;
                right = func_8005F124(&p->candidates[0], 4);
                left = func_8005F174(&p->candidates[0], 4);
                n = 0;
                available = 15 & ~(1 << right);
                available &= ~(1 << left);
                for (i = 0; i < 4; i++) {
                    bit = 1 << i;
                    if (available & bit)
                        rest[n++] = i;
                }
                diff = left - right;

                if ((diff < 0 ? -diff : diff) == 2) {
                    nearIndex = p->candidates[rest[0]].vz > p->candidates[rest[1]].vz;
                    available = nearIndex ^ 1;
                    order[0] = scratch.ids[rest[nearIndex]];
                    order[1] = scratch.ids[left];
                    order[2] = scratch.ids[rest[available]];
                    order[3] = scratch.ids[right];
                } else {
                    leftIndex = p->candidates[rest[0]].vx > p->candidates[rest[1]].vx;
                    available = leftIndex ^ 1;
                    rightCorner = rest[available];
                    leftCorner = rest[leftIndex];
                    if (p->v[right].vz > p->v[rightCorner].vz) {
                        order[0] = leftCorner;
                        order[1] = left;
                        order[2] = right;
                        order[3] = rightCorner;
                    } else {
                        order[0] = left;
                        order[1] = leftCorner;
                        order[2] = rightCorner;
                        order[3] = right;
                    }
                }
                p->indices[1] = scratch.ids[order[0]];
                if (mask & (0x100 << order[0])) p->indices[1] -= 4;
                p->indices[2] = scratch.ids[order[1]];
                if (mask & (0x100 << order[1])) p->indices[2] -= 4;
                p->indices[5] = scratch.ids[order[2]];
                if (mask & (0x100 << order[2])) p->indices[5] -= 4;
                p->indices[6] = scratch.ids[order[3]];
                if (mask & (0x100 << order[3])) p->indices[6] -= 4;
                selected |= 0x66;
                selected &= ~0x18;
                if (mask & (0x100 << p->indices[2])) p->indices[2] += 8;
                if (mask & (0x100 << p->indices[5])) p->indices[5] += 8;
                break;
            }
            }
        } else {
            n = 0;
            for (; i < 4; i++) {
                if (mask & (0x100 << i)) {
                    active[n] = p->v[i + 8];
                    scratch.ids[n++] = i + 8;
                }
            }
            if (n >= 3) {
                s32 left;
                left = func_8005F174(active, n);
                right = func_8005F124(active, n);
                p->indices[2] = scratch.ids[left];
                p->indices[5] = scratch.ids[right];
            }
        }
    } else {
        s32 leftIndex, nearIndex, available;

        planes = left = right = 0;
        if ((mask & 0xF000) == 0xF000) {
            left = func_8005F174(&p->v[12], 4);
            right = func_8005F124(&p->v[12], 4);
            planes = 2;
        }
        if ((mask & 0xF00) == 0xF00) {
            left = func_8005F174(&p->v[8], 4);
            right = func_8005F124(&p->v[8], 4);
            planes |= 1;
        }
        n = 0;
        available = 15 & ~(1 << right);
        available &= ~(1 << left);
        for (i = 0; i < 4; i++) {
            bit = 1 << i;
            if (available & bit)
                order[n++] = i;
        }
        diff = left - right;

        if ((diff < 0 ? -diff : diff) == 2) {
            nearIndex = p->v[order[0]].vz > p->v[order[1]].vz;
            available = nearIndex ^ 1;
            scratch.ids[0] = order[nearIndex];
            scratch.ids[1] = left;
            scratch.ids[2] = order[available];
            scratch.ids[3] = right;
            opposite = 1;
        } else {
            leftIndex = p->v[order[0]].vx > p->v[order[1]].vx;
            available = leftIndex ^ 1;
            rightCorner = order[available];
            leftCorner = order[leftIndex];
            opposite = 0;
            if (p->v[right].vz > p->v[rightCorner].vz) {
                scratch.ids[0] = leftCorner;
                scratch.ids[1] = left;
                scratch.ids[2] = right;
                scratch.ids[3] = rightCorner;
            } else {
                scratch.ids[0] = left;
                scratch.ids[1] = leftCorner;
                scratch.ids[2] = rightCorner;
                scratch.ids[3] = right;
            }
        }
        if (func_8005F1C4(p->v, 4)) {
            if (below) {
                for (i = 0; i < 4; i++) {
                    if (mask & (0x100 << scratch.ids[i]))
                        p->indices[i] = scratch.ids[i] + 8;
                    else
                        p->indices[i] = scratch.ids[i];
                }
            } else if (grid->rotation.vx > 0) {
                for (i = 0; i < 4; i++)
                    p->indices[i] = scratch.ids[i] + 12;
            } else {
                for (i = 0; i < 4; i++)
                    p->indices[i] = scratch.ids[i] + 8;
            }
            selected = 15;
        } else if (below || origin->vy == -3000) {
            selected = 15;
            if (opposite) {
                p->indices[0] = scratch.ids[0] + 12;
                p->indices[1] = scratch.ids[1] + 8;
                p->indices[2] = scratch.ids[2] + 8;
                p->indices[3] = scratch.ids[3] + 8;
            } else {
                p->indices[0] = scratch.ids[0] + 12;
                p->indices[1] = scratch.ids[0] + 8;
                p->indices[2] = scratch.ids[1] + 8;
                p->indices[3] = scratch.ids[2] + 8;
                p->indices[4] = scratch.ids[3] + 8;
                p->indices[5] = scratch.ids[3] + 12;
                selected = 63;
            }
        } else if (planes & 2) {
            p->indices[0] = -1;
            p->indices[1] = scratch.ids[0] + 12;
            p->indices[2] = scratch.ids[1] + 12;
            p->indices[3] = scratch.ids[2] + 12;
            p->indices[4] = scratch.ids[3] + 12;
            selected = 31;
        } else {
            p->indices[0] = -1;
            p->indices[1] = scratch.ids[0] + 8;
            p->indices[2] = scratch.ids[1] + 8;
            p->indices[3] = scratch.ids[2] + 8;
            p->indices[4] = scratch.ids[3] + 8;
            selected = 31;
        }
    }

    /* Restore yaw and find the lower bounds of the selected vertices. */
    p->corners[0].vx = 0;
    p->corners[0].vy = rotation->vy;
    p->corners[0].vz = 0;
    RotMatrixYXZ(p->corners, &p->rot);
    SetRotMatrix(&p->rot);
    minZ = minX = 0x7FFFFFFF;
    for (i = 0; i < 7; i++) {
        s32 n, id;
        bit = 1 << i;
        if (selected & bit) {
            n = grid->count;
            id = p->indices[i];
            if (id >= 0) {
                COPY_TERRAIN_XYZ(&scratch.tmp, p->v[id]);
                ApplyRotMatrixLV(&scratch.tmp, &p->candidates[0]);
                points[n].vx = p->candidates[0].vx;
                points[n].vz = p->candidates[0].vz;
            } else {
                points[n].vx = points[n].vz = 0;
            }
            if (points[n].vx < minX) minX = points[n].vx;
            if (points[n].vz < minZ) minZ = points[n].vz;
            grid->count = n + 1;
        }
    }

    /* The original clamps the entire vector, including an unwritten Y.
     * Only X and Z are copied to the grid. */
    for (i = 0; i < grid->count; i++) {
        points[i].vx -= 0x8000;
        points[i].vx -= minX;
        points[i].vz -= 0x8000;
        points[i].vz -= minZ;
        CLAMP_TERRAIN_AXIS(&points[i], vx);
        CLAMP_TERRAIN_AXIS(&points[i], vy);
        CLAMP_TERRAIN_AXIS(&points[i], vz);
        grid->points[i].vx = points[i].vx;
        grid->points[i].vy = points[i].vz;
    }
    D_800BD068 = minX;
    D_800BD06C = minZ;
}

#undef CLAMP_TERRAIN_AXIS
#undef COPY_TERRAIN_XYZ

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80060CB8);

/* Minimum X and Z of the projected points, set by func_8005F90C. */
s32 D_800BD068;
s32 D_800BD06C;

void func_80061534(TerrainGrid *grid)
{
    s32 i;
    s32 x, z, px, pz;

    x = grid->position.vx + (D_800BD068 + 0x8000);
    z = grid->position.vz + (D_800BD06C + 0x8000);
    grid->tileX = (x >> 11) + 128;
    grid->tileZ = (z >> 11) + 128;
    x &= 0x7FF;
    z &= 0x7FF;
    grid->offsetX = x - 1024;
    grid->offsetZ = z - 1024;
    for (i = 0; i < grid->count; i++) {
        px = grid->points[i].vx + x;
        pz = grid->points[i].vy + z;
        px = px < -32768 ? -32768 : px > 30719 ? 30719 : px;
        pz = pz < -32768 ? -32768 : pz > 30719 ? 30719 : pz;
        grid->points[i].vx = px;
        grid->points[i].vy = pz;
    }
}

void func_80061614(VECTOR *position, SVECTOR *rotation, RECT *view, TerrainGrid *grid)
{
    int i;

    func_8005F90C(view, position, rotation, grid);
    for (i = 0; i < grid->count; i++) {
        grid->vertices[i].vx = grid->points[i].vx;
        grid->vertices[i].vy = -grid->position.vy;
        grid->vertices[i].vz = grid->points[i].vy;
    }
    func_80061534(grid);
    func_80060CB8(grid);
}

/* A terrain vertex as the triangle writers take it: the model position, the
   texture coordinate and the colour word. */
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 uv;
    s32 rgb;
} TerrainVertex;

/* A vertex as func_800626E0 projects it: screen position, depth and depth cue. */
typedef struct {
    s32 sxy;
    s32 sz;
    s32 dp;
    s32 pad;
} TerrainPoint;

/* The draw state of the terrain writers (the scratchpad block): the ordering
   table, the packet cursor, the face list, the projected points, the quad
   handed to the subdivider and the current depth slot and texture. */
typedef struct {
    u_long *ot;
    POLY_GT3 *prim;
    s32 *list;
    s32 *rowA;
    s32 *rowB;
    s32 trans[3];
    TerrainPoint points[33];
    s32 *verts;
    s32 quad[12];
    s32 otz;
    s16 tpage;
    s16 clut;
} TerrainDraw;

u_long *func_8006258C(s32 *quad, TerrainDraw *draw);

/* Sets the translation to the rotated origin and, unless that is beyond the
   far limit, projects the vertex list three at a time into 16-byte points.
   Returns the last triple written, or 0. The second parameter's register
   then holds the vertex count. */
TerrainPoint *func_800616B0(s32 *list, SVECTOR *origin, TerrainPoint *out)
{
    int x;
    int y;
    int z;

    gte_ldv0(origin);
    gte_rtv0tr();
    origin = (SVECTOR *)list[0];
    out -= 3;
    list++;
    gte_mfc2(x, 25);
    gte_mfc2(y, 26);
    gte_ctc2(x, 5);
    gte_mfc2(z, 27);
    gte_ctc2(y, 6);
    gte_ctc2(z, 7);
    if (z > 0x7000) {
        return 0;
    }
    do {
        int v;
        int u;

        gte_lwc2o(list, 0, 0);
        gte_lwc2o(list, 2, 4);
        gte_lwc2o(list, 4, 8);
        v = list[3];
        u = v;
        gte_lwc2o(list, 5, 16);
        gte_mtc2(u, 1);
        u = v >> 16;
        gte_mtc2(u, 3);
        gte_rtpt();
        list += 5;
        origin = (SVECTOR *)((int)origin - 3);
        out += 3;
        gte_swc2o(out, 12, 0);
        gte_swc2o(out, 17, 4);
        gte_swc2o(out, 8, 8);
        gte_swc2o(out, 13, 0x10);
        gte_swc2o(out, 18, 0x14);
        gte_swc2o(out, 8, 0x18);
        gte_swc2o(out, 14, 0x20);
        gte_swc2o(out, 19, 0x24);
        gte_swc2o(out, 8, 0x28);
    } while ((int)origin > 0);
    return out;
}

typedef struct {
    SVECTOR pos;
    u32 flags;
} TerrainEntry;

typedef struct {
    s32 f0;
    s32 *verts;
    s32 f8;
    s32 *ft4;
    s32 *gt4;
} TerrainModel;

void func_80061C3C(TerrainDraw *s);
void func_800619E0(TerrainDraw *s);

void func_80061768(TerrainEntry *cell, TerrainModel **models, TerrainDraw *s)
{
    u32 flags;
    u32 f;
    TerrainModel *m;
    TerrainPoint *out;
    TerrainPoint *pts;
    int row;
    s32 *list;
    s32 *p;
    int n;
    s32 corner;
    int tx;
    int ty;
    int tz;
    int x;
    int y;
    int z;
    u32 w;
    int c;
    u32 h;

    gte_ldfc123(0x830);
    for (; flags = cell->flags, f = flags, ~flags & 0x200000; cell++) {
        m = models[flags & 0x1FF];
        gte_SetTransVector(s->trans);
        gte_ldv0(cell);
        if (flags & 0x400000) {
            s32 *t = s->rowA;
            s32 *u = s->rowB;
            s->rowB = t;
            s->rowA = u;
        }
        gte_rtv0tr_b();
        out = &s->points[-3];
        pts = s->points;
        row = (flags >> 16) & 0x1F;
        list = m->verts;
        corner = pts[3].sxy;
        p = list + 1;
        n = list[0];
        gte_mfc2(tx, 25);
        gte_mfc2(ty, 26);
        gte_ctc2(tx, 5);
        gte_mfc2(tz, 27);
        gte_ctc2(ty, 6);
        gte_ctc2(tz, 7);
        if (tz > 0x7000) {
            gte_lwc2o(p, 0, 0x14);
            gte_lwc2o(p, 1, 0x20);
            gte_rtps();
            gte_swc2o(pts, 14, 0x30);
            s->rowB[row] = pts[3].sxy;
            continue;
        }
        x = p[0];
        y = p[1];
        z = p[2];
        w = p[3];
        c = p[4];
        h = w >> 16;
        do {
            gte_mtc2(x, 0);
            gte_mtc2(y, 2);
            gte_mtc2(z, 4);
            gte_mtc2(w, 1);
            gte_mtc2(h, 3);
            gte_mtc2(c, 5);
            p += 5;
            gte_rtpt_b();
            n -= 3;
            out += 3;
            x = p[0];
            y = p[1];
            z = p[2];
            w = p[3];
            c = p[4];
            h = w >> 16;
            gte_stsxyzp3(out);
        } while (n > 0);
        f ^= f & (f << 16);
        if (f & 0x08000000) {
            pts[2].sxy = corner;
        }
        if (f & 0x02000000) {
            corner = s->rowA[row - 1];
            pts[0].sxy = corner;
        }
        if (f & 0x04000000) {
            corner = s->rowA[row];
            pts[1].sxy = corner;
        }
        s->rowB[row] = pts[3].sxy;
        s->verts = m->verts + 1;
        s->list = m->gt4;
        func_80061C3C(s);
        s->list = m->ft4;
        func_800619E0(s);
    }
}

/* Textured quads (POLY_FT4) of one terrain block, from nine-word records. A
   far quad is drawn as it is, depth-cued by its first corner; a near one goes
   to the subdivider. */
void func_800619E0(TerrainDraw *s)
{
    int i;
    TerrainPoint *points;
    u_long *out;
    u_long *ot;
    int n;
    s32 *rec;
    s32 *quad;
    u_int w;
    TerrainPoint *p0;
    TerrainPoint *p1;
    TerrainPoint *p2;
    TerrainPoint *p3;
    int idx;
    int c;
    int z;
    int z2;
    int op;
    u_long *link;

    i = 0;
    points = s->points;
    rec = s->list + 1;
    out = (u_long *)s->prim;
    ot = s->ot;
    n = s->list[0];
    for (; i < n; i++, rec += 9) {
        w = rec[4];
        idx = w & 0xFF;
        w >>= 8;
        p0 = &points[idx];
        idx = w & 0xFF;
        w >>= 8;
        p1 = &points[idx];
        idx = w & 0xFF;
        w >>= 8;
        p2 = &points[idx];
        p3 = &points[w];
        w = p0->sxy;
        gte_lwc2o(p1, 13, 0);
        gte_lwc2o(p2, 14, 0);
        gte_mtc2(w, 12);
        idx = p3->sxy;
        gte_nop();
        gte_nclip_b();
        z2 = p1->sz;
        if (z2 < p0->sz) {
            z2 = p0->sz;
        }
        z = p3->sz;
        if (z < p2->sz) {
            z = p2->sz;
        }
        if (z < z2) {
            z = z2;
        }
        gte_mfc2(op, 24);
        gte_mtc2(idx, 12);
        if (op <= 0) {
            gte_nclip_b();
            gte_mfc2_n(op, 24);
            if (op >= 0) {
                continue;
            }
        }
        if ((u_int)(z - 0x79) >= 0x777F) {
            continue;
        }
        z >>= 3;
        if (z >= 0x38F) {
            gte_lwc2o(p0, 8, 8);
            gte_lwc2o(rec, 6, 0x20);
            link = (u_long *)((int)ot + z * 4);
            out[2] = w;
            out[0] = *link | 0x09000000;
            *link = (u_long)out << 8 >> 8;
            gte_nop();
            gte_dpcs_b();
            w = rec[7];
            idx = rec[5];
            z = rec[6];
            out[7] = w;
            w >>= 16;
            out[3] = idx;
            out[5] = z;
            out[9] = w;
            gte_swc2o(out, 22, 4);
            gte_swc2o(out, 13, 0x10);
            gte_swc2o(out, 14, 0x18);
            gte_swc2o(out, 12, 0x20);
            out += 10;
        } else {
            quad = s->quad;
            s->otz = z;
            s->quad[0] = rec[0];
            w = rec[2];
            idx = rec[3];
            quad[2] = w;
            quad[3] = idx;
            w = rec[5];
            idx = rec[6];
            z = rec[7];
            quad[7] = z;
            quad[5] = w;
            quad[6] = idx;
            c = (rec[8] & 0xFFFFFF) | 0x3C000000;
            quad[8] = c;
            quad[9] = c;
            quad[10] = c;
            quad[11] = c;
            s->prim = (POLY_GT3 *)out;
            out = func_8006258C(quad, s);
        }
    }
    s->prim = (POLY_GT3 *)out;
}

void func_80061C3C(TerrainDraw *s)
{
    int i;
    TerrainPoint *verts;
    u_long *out;
    u_long *ot;
    int n;
    s32 *rec;
    u_int w;
    TerrainPoint *p0;
    TerrainPoint *p1;
    TerrainPoint *p2;
    TerrainPoint *p3;
    int idx;
    int z;
    int z2;
    int op;
    u_long *link;

    i = 0;
    verts = s->points;
    rec = s->list + 1;
    out = (u_long *)s->prim;
    ot = s->ot;
    n = s->list[0];
    for (; i < n; i++, rec += 12) {
        w = rec[4];
        idx = w & 0xFF;
        w >>= 8;
        p0 = &verts[idx];
        idx = w & 0xFF;
        w >>= 8;
        p1 = &verts[idx];
        idx = w & 0xFF;
        w >>= 8;
        p2 = &verts[idx];
        p3 = &verts[w];
        w = p0->sxy;
        gte_lwc2o(p1, 13, 0);
        gte_lwc2o(p2, 14, 0);
        gte_mtc2(w, 12);
        idx = p3->sxy;
        gte_nop();
        gte_nclip_b();
        z2 = p1->sz;
        if (z2 < p0->sz) {
            z2 = p0->sz;
        }
        z = p3->sz;
        if (z < p2->sz) {
            z = p2->sz;
        }
        if (z < z2) {
            z = z2;
        }
        gte_mfc2(op, 24);
        gte_mtc2(idx, 12);
        idx = op; /* FAKE(var): routing the clip result through idx keeps the point indices in the retail registers */
        if (idx <= 0) {
            gte_nclip_b();
            gte_mfc2_n(op, 24);
            if (op >= 0) {
                continue;
            }
        }
        if ((u_int)(z - 0x79) >= 0x777F) {
            continue;
        }
        z >>= 3;
        if (z >= 0x38F) {
            gte_lwc2o(p0, 8, 8);
            gte_ldrgb4_rec(rec);
            out[2] = w;
            gte_nop();
            gte_dpct_b();
            link = (u_long *)((int)ot + z * 4);
            out[0] = *link | 0x0C000000;
            *link = (u_long)out << 8 >> 8;
            w = rec[7];
            idx = rec[5];
            z = rec[6];
            gte_swc2o(out, 20, 0x10);
            gte_swc2o(out, 21, 0x1C);
            gte_swc2o(out, 22, 0x28);
            out[3] = idx;
            out[6] = z;
            gte_dpcs_b();
            out[9] = w;
            w >>= 16;
            out[12] = w;
            gte_swc2o(out, 22, 4);
            gte_swc2o(out, 13, 0x14);
            gte_swc2o(out, 14, 0x20);
            gte_swc2o(out, 12, 0x2C);
            out += 13;
        } else {
            s->otz = z;
            s->prim = (POLY_GT3 *)out;
            out = func_8006258C(rec, s);
        }
    }
    s->prim = (POLY_GT3 *)out;
}

void func_80061E50(AvgS *dst, AvgS *a, AvgS *b)
{
    dst->f0 = (a->f0 + b->f0) >> 1;
    dst->f2 = (a->f2 + b->f2) >> 1;
    dst->f4 = (a->f4 + b->f4) >> 1;
    dst->f8 = ((a->f8 & (int)0xFEFEFEFF) + (b->f8 & (int)0xFEFEFEFF)) >> 1;
    dst->f6 = ((a->f6 & (int)0xFEFEFEFF) + (b->f6 & (int)0xFEFEFEFF)) >> 1;
}

/* Projects one textured, shaded triangle and links it unless the GTE flags
   an error. */
void func_80061ED4(TerrainVertex *a, TerrainVertex *b, TerrainVertex *c, TerrainDraw *draw)
{
    int t;
    int u;
    POLY_GT3 *p;
    int flag;

    gte_ldv3(a, b, c);
    t = a->rgb;
    p = draw->prim;
    gte_rtpt_b();
    u = b->rgb;
    *(s32 *)&p->r0 = t;
    *(s32 *)&p->r1 = u;
    t = c->uv;
    u = c->rgb;
    *(u16 *)&p->u2 = t;
    *(s32 *)&p->r2 = u;
    t = a->uv;
    u = b->uv;
    *(u16 *)&p->u0 = t;
    *(u16 *)&p->u1 = u;
    t = draw->clut;
    u = draw->tpage;
    p->code = 0x34;
    p->clut = t;
    p->tpage = u;
    t = draw->otz;
    gte_cfc2_n(flag, 31);
    if (flag >= 0) {
        draw->prim++;
        p->tag = draw->ot[t] | 0x09000000;
        draw->ot[t] = (u_long)p << 8 >> 8;
        gte_swc2o(p, 12, 8);
        gte_swc2o(p, 13, 0x14);
        gte_swc2o(p, 14, 0x20);
    }
}

#define COPY(n) \
    child->c[3].w[0] = q->c[n].w[0]; \
    child->c[3].w[1] = q->c[n].w[1]; \
    child->c[3].w[2] = q->c[n].w[2]; \
    *(s32 *)&child->sxy[3] = *(s32 *)&q->sxy[n]; \
    child->sz[3] = q->sz[n]
#define SHIFT() \
    w0 = child->c[2].w[0]; \
    w1 = child->c[2].w[1]; \
    w2 = child->c[2].w[2]; \
    child->c[1].w[0] = w0; \
    child->c[1].w[1] = w1; \
    child->c[1].w[2] = w2

typedef union {
    TerrainVertex v;
    AvgS a;
    s32 w[3];
} QuadCorner;

typedef struct {
    QuadCorner c[4];
    DVECTOR sxy[4];
    s16 sz[4];
} TerrainQuad;

int func_80061FA8(s32 *quad, TerrainDraw *draw, int level, int flags)
{
    TerrainQuad *q = (TerrainQuad *)quad;
    int clip;
    TerrainQuad *child;
    POLY_GT4 *p;
    int otz;
    int i;
    int in;
    int x;
    int y;
    s16 *sz;
    int t;
    s16 z0;
    s16 z1;
    s32 c0, c1, c2, c3;
    u16 t0, t1, t2, t3;
    s32 s0, s1, s2, s3;
    s32 w0, w1, w2;

    gte_lwc2o(q, 0, 0);
    gte_lwc2o(q, 1, 4);
    gte_lwc2o(q, 2, 12);
    gte_lwc2o(q, 3, 16);
    gte_lwc2o(q, 4, 24);
    gte_lwc2o(q, 5, 28);
    clip = 0;
    child = q + 1;
    gte_rtpt_b();
    p = (POLY_GT4 *)draw->prim;
    otz = draw->otz;
    p->tpage = draw->tpage;
    p->clut = draw->clut;
    gte_stsxy3c(q->sxy);
    for (i = 0; i < 4; i++) {
        in = 0;
        x = q->sxy[i].vx;
        if (x < -0xA0) {
            clip |= 1 << i;
        } else if (x > 0xA0) {
            clip |= 0x10 << i;
        } else {
            in = 1;
        }
        y = q->sxy[i].vy;
        if (y < -0x78) {
            clip |= 0x100 << i;
        } else if (y > 0x78) {
            clip |= 0x1000 << i;
        } else {
            in++;
        }
        if (in >= 2) {
            goto visible; /* FAKE(goto): a corner on screen bypasses the four trivial rejection tests */
        }
    }
    if ((clip & 0xF) == 0xF) {
        return 0;
    }
    if (((clip >> 4) & 0xF) == 0xF) {
        return 0;
    }
    if (((clip >> 8) & 0xF) == 0xF) {
        return 0;
    }
    if (((clip >> 12) & 0xF) == 0xF) {
        return 0;
    }
visible:
    gte_mfc2(t, 17);
    gte_sho(t, q->sz, 0);
    gte_mfc2_n(t, 18);
    gte_sho(t, q->sz, 2);
    gte_mfc2_n(t, 19);
    gte_sho(t, q->sz, 4);
    gte_nclip_b();
    z0 = q->sz[1];
    if (q->sz[1] < q->sz[0]) {
        z0 = q->sz[0];
    }
    z1 = q->sz[3];
    if (q->sz[3] < q->sz[2]) {
        z1 = q->sz[2];
    }
    if (z1 < z0) {
        z1 = z0;
    }
    i = z1;
    if (i < 0x1F) {
        return 0;
    }
    gte_mfc2(in, 24);
    gte_lwc2o(&q->sxy[3], 15, 0);
    if (in < 0) {
        in = -in;
    }
    gte_nclip_b();
    gte_mfc2_n(i, 24);
    if (i < 0) {
        i = -i;
    }
    in += i;
    if (in <= 0x13FFE && level >= 4) {
        level = 3;
    }
    if (in < 0x703F && level >= 3) {
        level = 2;
    }
    if (in < 0x307F && level >= 2) {
        level = 1;
    }
    if (in < 0x14FF && level > 0) {
        level = 0;
    }
    level--;
    if (level < 0) {
        if (flags & 1) {
            c0 = q->c[1].v.rgb;
            c1 = q->c[3].v.rgb;
            c2 = q->c[0].v.rgb;
            c3 = q->c[2].v.rgb;
            t0 = q->c[1].v.uv;
            t1 = q->c[3].v.uv;
            t2 = q->c[0].v.uv;
            t3 = q->c[2].v.uv;
            s0 = *(s32 *)&q->sxy[1];
            s1 = *(s32 *)&q->sxy[3];
            s2 = *(s32 *)&q->sxy[0];
            s3 = *(s32 *)&q->sxy[2];
        } else {
            c0 = q->c[0].v.rgb;
            c1 = q->c[1].v.rgb;
            c2 = q->c[2].v.rgb;
            c3 = q->c[3].v.rgb;
            t0 = q->c[0].v.uv;
            t1 = q->c[1].v.uv;
            t2 = q->c[2].v.uv;
            t3 = q->c[3].v.uv;
            s0 = *(s32 *)&q->sxy[0];
            s1 = *(s32 *)&q->sxy[1];
            s2 = *(s32 *)&q->sxy[2];
            s3 = *(s32 *)&q->sxy[3];
        }
        *(s32 *)&p->r0 = c0;
        *(s32 *)&p->r1 = c1;
        *(s32 *)&p->r2 = c2;
        *(s32 *)&p->r3 = c3;
        *(u16 *)&p->u0 = t0;
        *(u16 *)&p->u1 = t1;
        *(u16 *)&p->u2 = t2;
        *(u16 *)&p->u3 = t3;
        *(s32 *)&p->x0 = s0;
        *(s32 *)&p->x1 = s1;
        *(s32 *)&p->x2 = s2;
        *(s32 *)&p->x3 = s3;
        p->tag = draw->ot[otz] | 0x0C000000;
        draw->ot[otz] = (u_long)p << 8 >> 8;
        draw->prim = (POLY_GT3 *)((POLY_GT4 *)draw->prim + 1);
        return 1;
    }
    if (flags & 1) {
        func_80061E50(&child->c[0].a, &q->c[0].a, &q->c[3].a);
    } else {
        func_80061E50(&child->c[0].a, &q->c[1].a, &q->c[2].a);
    }
    func_80061E50(&child->c[1].a, &q->c[0].a, &q->c[2].a);
    func_80061E50(&child->c[2].a, &q->c[0].a, &q->c[1].a);
    COPY(0);
    if (func_80061FA8((s32 *)child, draw, level, flags + 2)) {
        func_80061ED4(&q->c[0].v, &q->c[1].v, &child->c[2].v, draw);
    }
    SHIFT();
    func_80061E50(&child->c[2].a, &q->c[1].a, &q->c[3].a);
    COPY(1);
    if (func_80061FA8((s32 *)child, draw, level, flags + 3)) {
        func_80061ED4(&q->c[1].v, &q->c[3].v, &child->c[2].v, draw);
    }
    SHIFT();
    func_80061E50(&child->c[2].a, &q->c[2].a, &q->c[3].a);
    COPY(3);
    if (func_80061FA8((s32 *)child, draw, level, flags)) {
        func_80061ED4(&q->c[3].v, &q->c[2].v, &child->c[2].v, draw);
    }
    SHIFT();
    func_80061E50(&child->c[2].a, &q->c[0].a, &q->c[2].a);
    COPY(2);
    if (func_80061FA8((s32 *)child, draw, level, flags + 1)) {
        func_80061ED4(&q->c[2].v, &q->c[0].v, &child->c[2].v, draw);
    }
    return 1;
}

#undef COPY
#undef SHIFT

u_long *func_8006258C(s32 *face, TerrainDraw *draw)
{
    char *rec = (char *)face;
    char *s = (char *)draw;
    char *d;
    u_int w;
    char *tbl;
    int a;
    int t;
    int h;

    *(u16 *)(s + 0x268) = *(u16 *)(rec + 0x1A);
    d = s + 0x270;
    *(u16 *)(s + 0x26A) = *(u16 *)(rec + 0x16);
    gte_lwc2o(rec, 6, 0x20);
    gte_lwc2o(rec, 20, 0x24);
    gte_lwc2o(rec, 21, 0x28);
    gte_lwc2o(rec, 22, 0x2C);
    w = *(u_int *)(rec + 0xC);
    tbl = *(char **)(s + 0x230);
    t = w & 0xFF;
    w >>= 8;
    a = *(s32 *)(tbl + t);
    t = w & 0xFF;
    w >>= 8;
    *(u16 *)(d + 0x1C) = *(u16 *)(tbl + t);
    t = w & 0xFF;
    w >>= 8;
    *(s32 *)(d + 0x18) = a;
    a = *(s32 *)(tbl + t);
    t = *(u16 *)(tbl + w);
    w = *(u_int *)(rec + 8);
    gte_mtc2(a, 0);
    gte_mtc2(t, 1);
    *(s32 *)(d + 0x24) = a;
    *(u16 *)(d + 0x28) = t;
    gte_rtps_b();
    t = w & 0xFF;
    w >>= 8;
    a = *(s32 *)(tbl + t);
    t = w & 0xFF;
    h = *(u16 *)(tbl + t);
    w >>= 8;
    *(s32 *)(s + 0x270) = a;
    *(u16 *)(d + 4) = h;
    gte_dpct_b();
    t = w & 0xFF;
    w >>= 8;
    a = *(s32 *)(tbl + t);
    h = *(u16 *)(tbl + w);
    gte_swc2o(d, 20, 0x14);
    gte_swc2o(d, 21, 0x20);
    gte_swc2o(d, 22, 0x2C);
    *(s32 *)(d + 0xC) = a;
    *(u16 *)(d + 0x10) = h;
    gte_dpcs_b();
    a = *(s32 *)(rec + 0x1C);
    w = *(u16 *)(rec + 0x14);
    t = *(u16 *)(rec + 0x18);
    *(u16 *)(d + 0x1E) = a;
    a = (u_int)a >> 16;
    *(u16 *)(d + 6) = w;
    *(u16 *)(d + 0x12) = t;
    *(u16 *)(d + 0x2A) = a;
    gte_swc2o(d, 22, 8);
    gte_stsxy(s + 0x2AC);
    gte_stszh(s + 0x2B6);
    func_80061FA8((s32 *)d, draw, 4, 0);
    return *(u_long **)(s + 4);
}

typedef struct {
    char pad0[8];
    s16 x, y, z;
    s16 padE;
    TerrainModel *node;
} TerrainRecord;



void func_800626E0(void *arg, Unk1F800000 *arg1)
{
#define arg0 ((TerrainRecord *)arg)
    TerrainModel *node;
    int *v;
    int *q;
    int *out;
    int n;
    int far;
    int w0, w1, w2, w3, w4;
    unsigned int hi;
    int x, y, z;

    far = 0x830;
    gte_ctc2(0x830, 21);
    gte_ctc2(0x830, 22);
    gte_ctc2(0x830, 23);
    for (; (node = arg0->node) != 0; arg = arg0 + 1) {
        x = arg0->x;
        y = arg0->y;
        z = arg0->z;
        gte_ldtr(x, y, z);
        v = node->verts;
        out = (int *)arg1 - 4;
        q = v + 1;
        n = v[0];
        w0 = v[1];
        w1 = q[1];
        w2 = q[2];
        w3 = q[3];
        w4 = q[4];
        hi = (unsigned int)w3 >> 16;
        do {
            gte_mtc2(w0, 0);
            gte_mtc2(w1, 2);
            gte_mtc2(w2, 4);
            gte_mtc2(w3, 1);
            gte_mtc2(hi, 3);
            gte_mtc2(w4, 5);
            q += 5;
            gte_rtpt_b();
            n -= 3;
            out += 12;
            w0 = q[0];
            w1 = q[1];
            w2 = q[2];
            w3 = q[3];
            w4 = q[4];
            hi = (unsigned int)w3 >> 16;
            gte_stsxyzp3(out);
        } while (n > 0);
        ((TerrainDraw *)arg1)->verts = node->verts + 1;
        ((TerrainDraw *)arg1)->list = node->gt4;
        func_80061C3C((TerrainDraw *)arg1);
        ((TerrainDraw *)arg1)->list = node->ft4;
        func_800619E0((TerrainDraw *)arg1);
    }
}
#undef arg0

void func_80062828(int *a0, short *a1)
{
    int n;
    short *a3;
    int w;
    int t;

    a3 = a1 - 6;
    a1 += 0x147;
    n = *a0;
    a0 += 1;
    do {
        gte_lwc2o(a0, 0, 0);
        gte_lwc2o(a0, 2, 4);
        gte_lwc2o(a0, 4, 8);
        w = a0[3];
        t = w;
        gte_lwc2o(a0, 5, 16);
        gte_mtc2(t, 1);
        t = w >> 16;
        gte_mtc2(t, 3);
        gte_rtpt();
        a0 += 5;
        n -= 3;
        a3 += 6;
        a1 += 3;
        gte_stsxy3c(a3);
        gte_mfc2_n(w, 17);
        gte_sho(w, a1, 0);
        gte_mfc2_n(w, 18);
        gte_sho(w, a1, 2);
        gte_mfc2_n(w, 19);
        gte_sho(w, a1, 4);
    } while (n > 0);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800628BC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80062A38);

/* The projected vertices of one model part and the packet state, as the
   quad and triangle writers below take them: the scratchpad block again
   (Unk1F800000), with the vertex list, the depth shift and the two tables
   func_80062BD4 fills, and the depth bias and second ordering table of the
   depth-cued writers. */
typedef struct {
    u_long *ot;
    u_long *prim;
    s32 *list;
    s32 shift;
    s32 sxy[165];
    s16 sz[166];
    s32 f3F0;
    s16 f3F4;
    s16 bias;
    u_long *nearOt;
} PartDraw;


typedef struct {
    int pad0[5];
    int f14;
    int f18;
} PartNode;

typedef struct {
    int f0;
    int f4;
    int f8;
    int *fC;
    PartNode *f10;
    MATRIX f14;
    void (*f34)(Unk1F800000 *);
} PartRecord;

void func_80062D68(Unk1F800000 *);
void func_80062EC8(PartDraw *);

void func_80062BD4(void *arg0, Unk1F800000 *arg1)
{
#define rec ((PartRecord *)arg0)
    int *v;
    int *q;
    int *out;
    short *h;
    int n;
    int w0, w1, w2, w3, w4;
    unsigned int hi;
    int t;

    for (; rec->f8 >= 0; arg0 = rec + 1) {
        arg1->fC = (void *)rec->f8;
        gte_SetRotMatrix(&rec->f14);
        gte_SetTransMatrix(&rec->f14);
        if (rec->f34 != 0) {
            rec->f34(arg1);
        }
        out = (int *)&arg1->f4;
        v = rec->fC;
        h = (short *)((char *)arg1 + 0x29E);
        q = v + 1;
        n = v[0];
        w0 = v[1];
        w1 = q[1];
        w2 = q[2];
        w3 = q[3];
        w4 = q[4];
        hi = (unsigned int)w3 >> 16;
        do {
            gte_mtc2(w0, 0);
            gte_mtc2(w1, 2);
            gte_mtc2(w2, 4);
            gte_mtc2(w3, 1);
            gte_mtc2(hi, 3);
            gte_mtc2(w4, 5);
            q += 5;
            gte_rtpt_b();
            n -= 3;
            out += 3;
            h += 3;
            w0 = q[0];
            w1 = q[1];
            w2 = q[2];
            w3 = q[3];
            w4 = q[4];
            hi = (unsigned int)w3 >> 16;
            gte_stsxy3c(out);
            gte_mfc2_n(t, 17);
            gte_sho(t, h, 0);
            gte_mfc2_n(t, 18);
            gte_sho(t, h, 2);
            gte_mfc2_n(t, 19);
            gte_sho(t, h, 4);
        } while (n > 0);
        arg1->f8 = rec->f10->f14;
        func_80062D68(arg1);
        arg1->f8 = rec->f10->f18;
        func_80062EC8((PartDraw *)arg1);
    }
}
#undef rec

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80062D68);

/* Textured, shaded quads (POLY_GT4) from nine-word records: four vertex
   indices in one word, then the colour and texture words of the packet. A
   quad is kept when either of its two triangles faces the screen. */
void func_80062EC8(PartDraw *s)
{
    u_long *out;
    s32 *words;
    int i;
    s32 *xy;
    s32 *rec;
    int n;
    u_long *ot;
    s16 *z;
    u_int w;
    int i0;
    int i1;
    int i2;
    int a;
    int b;
    int c;
    int op;
    u_long *link;

    i = 0;
    xy = s->sxy;
    rec = s->list + 1;
    out = s->prim;
    n = s->list[0];
    ot = s->ot;
    z = s->sz;
    words = (s32 *)out;
    for (; i < n; i++, rec += 9) {
        w = rec[1];
        i0 = w & 0xFF;
        w >>= 8;
        i1 = w & 0xFF;
        a = xy[i0];
        gte_lwc2o(&xy[i1], 13, 0);
        w >>= 8;
        i2 = w & 0xFF;
        gte_lwc2o(&xy[i2], 14, 0);
        w >>= 8;
        gte_mtc2(a, 12);
        c = xy[w];
        gte_nclip_b();
        gte_mfc2(op, 24);
        gte_mtc2(c, 12);
        if (op <= 0) {
            gte_nclip_b();
            gte_mfc2_n(op, 24);
            if (op >= 0) {
                continue;
            }
        }
        c = (z[i0] + z[i1] + z[i2] + z[w]) >> 2;
        c >>= s->shift;
        if ((u_int)(c - 0x1F) >= 0x77D9) {
            continue;
        }
        link = (u_long *)((int)ot + (c >> 3) * 4);
        out[0] = *link | 0x0C000000;
        *link = (u_long)out << 8 >> 8;
        b = rec[2];
        c = rec[6];
        words[2] = a;
        words[1] = b;
        words[3] = c;
        a = rec[3];
        b = rec[7];
        c = rec[4];
        words[4] = a;
        gte_swc2o(out, 13, 0x14);
        words[6] = b;
        words[7] = c;
        gte_swc2o(out, 14, 0x20);
        a = rec[8];
        b = rec[5];
        words[9] = a;
        a = (u_int)a >> 16;
        words[10] = b;
        gte_swc2o(out, 12, 0x2C);
        words[12] = a;
        words += 13;
        out += 13;
    }
    s->prim = out;
}

void func_8006305C(PartDraw *s)
{
    u_long *out;
    s32 *words;
    int i;
    s32 *xy;
    s16 *z;
    s32 *rec;
    int n;
    u_long *ot;
    u_int w;
    int i0;
    int i1;
    int a;
    int op;
    u_long *link;

    i = 0;
    xy = s->sxy;
    z = s->sz;
    rec = s->list + 1;
    out = s->prim;
    ot = s->nearOt;
    n = s->list[0];
    words = (s32 *)out;
    for (; i < n; i++, rec += 8) {
        w = rec[1];
        i0 = w & 0xFF;
        w >>= 8;
        i1 = w & 0xFF;
        w >>= 8;
        gte_lwc2o(&xy[i0], 12, 0);
        gte_lwc2o(&xy[i1], 13, 0);
        gte_lwc2o(&xy[w], 14, 0);
        gte_nclip();
        gte_mfc2(op, 24);
        gte_nop();
        if (op <= 0) {
            continue;
        }
        a = z[i0];
        i0 = z[w];
        op = z[i1];
        gte_mtc2(a, 17);
        gte_mtc2(op, 18);
        gte_mtc2(i0, 19);
        gte_avsz3();
        gte_mfc2(w, 24);
        i0 = (int)w >> (s->shift + 10);
        w = *(s16 *)((char *)s + 0x3F6);
        op = i0 + 4;
        i0 = op - w;
        if ((u_int)(i0 + 0x4B) >= 0x98) {
            continue;
        }
        link = (u_long *)((int)ot + (i0 >> 2) * 4);
        out[0] = *link | 0x09000000;
        *link = (u_long)out << 8 >> 8;
        gte_swc2o(out, 12, 8);
        gte_swc2o(out, 13, 0x14);
        gte_swc2o(out, 14, 0x20);
        a = rec[2];
        gte_mtc2(a, 6);
        gte_mtc2(a, 20);
        gte_lwc2o(rec, 21, 0xC);
        gte_lwc2o(rec, 22, 0x10);
        gte_nop();
        gte_nop();
        gte_dpct_b();
        words[3] = rec[5];
        words[6] = rec[6];
        words[9] = rec[7];
        gte_swc2o(out, 20, 4);
        gte_swc2o(out, 21, 0x10);
        gte_swc2o(out, 22, 0x1C);
        words += 10;
        out += 10;
    }
    s->prim = out;
}

/* Textured quads (POLY_GT4) with depth-cued colours: the first colour through
   DPCS, the other three through DPCT. Linked into the near table by the
   biased average depth. */
void func_800631F8(PartDraw *s)
{
    u_long *out;
    s32 *words;
    int i;
    s32 *xy;
    s16 *z;
    s32 *rec;
    int n;
    u_long *ot;
    u_int w;
    int i0;
    int i1;
    int i2;
    int a;
    int d;
    int op;
    u_long *link;
    int bias;
    int sum;

    i = 0;
    xy = s->sxy;
    z = s->sz;
    rec = s->list + 1;
    out = s->prim;
    ot = s->nearOt;
    n = s->list[0];
    words = (s32 *)out;
    for (; i < n; i++, rec += 9) {
        w = rec[1];
        i0 = w & 0xFF;
        w >>= 8;
        i1 = w & 0xFF;
        a = xy[i0];
        gte_lwc2o(&xy[i1], 13, 0);
        w >>= 8;
        i2 = w & 0xFF;
        gte_lwc2o(&xy[i2], 14, 0);
        w >>= 8;
        gte_mtc2(a, 12);
        d = xy[w];
        gte_nclip_b();
        gte_mfc2(op, 24);
        gte_mtc2(d, 12);
        if (op <= 0) {
            gte_nclip_b();
            gte_mfc2_n(op, 24);
            if (op >= 0) {
                continue;
            }
        }
        d = z[i0] + z[i1] + z[i2] + z[w];
        d >>= 2;
        d >>= s->shift;
        bias = s->bias;
        sum = d + 4;
        d = sum - bias;
        if ((u_int)(d + 0x4B) >= 0x98) {
            continue;
        }
        link = (u_long *)((int)ot + (d >> 2) * 4);
        out[0] = *link | 0x0C000000;
        *link = (u_long)out << 8 >> 8;
        words[2] = a;
        gte_swc2o(out, 13, 0x14);
        gte_swc2o(out, 14, 0x20);
        gte_swc2o(out, 12, 0x2C);
        gte_lwc2o(rec, 6, 8);
        gte_dpcs();
        words[3] = rec[6];
        words[6] = rec[7];
        gte_swc2o(out, 22, 4);
        gte_lwc2o(rec, 20, 0xC);
        gte_lwc2o(rec, 21, 0x10);
        gte_lwc2o(rec, 22, 0x14);
        gte_nop();
        gte_nop();
        gte_dpct_b();
        a = rec[8];
        words[9] = a;
        words[12] = (u_int)a >> 16;
        gte_swc2o(out, 20, 0x10);
        gte_swc2o(out, 21, 0x1C);
        gte_swc2o(out, 22, 0x28);
        words += 13;
        out += 13;
    }
    s->prim = out;
}

void func_800633D8(PartDraw *s)
{
    u_long *out;
    s32 *words;
    int i;
    s32 *xy;
    s16 *z;
    s32 *rec;
    int n;
    u_long *ot;
    int normals;
    u_int w;
    int i0;
    int i1;
    int d;
    int op;
    u_long *link;
    int bias;

    xy = s->sxy;
    z = s->sz;
    out = s->prim;
    rec = s->list + 1;
    ot = s->nearOt;
    normals = s->f3F0;
    n = s->list[0];
    gte_mtc2(0x34808080, 6);
    words = (s32 *)out;
    for (i = 0; i < n; i++, rec += 6) {
        w = rec[1];
        i0 = w & 0xFF;
        w >>= 8;
        i1 = w & 0xFF;
        w >>= 8;
        gte_lwc2o(&xy[i0], 12, 0);
        gte_lwc2o(&xy[i1], 13, 0);
        gte_lwc2o(&xy[w], 14, 0);
        gte_nclip();
        gte_mfc2_n(op, 24);
        if (op <= 0) {
            continue;
        }
        i0 = z[i0];
        i1 = z[i1];
        d = z[w];
        gte_mtc2(i0, 17);
        gte_mtc2(i1, 18);
        gte_mtc2(d, 19);
        gte_avsz3();
        gte_mfc2(d, 24);
        bias = s->bias;
        d >>= s->shift + 10;
        d -= bias;
        if ((u_int)(d + 0x4B) >= 0x98) {
            continue;
        }
        i0 = normals + ((u8 *)rec)[8] * 8;
        i1 = normals + ((u8 *)rec)[9] * 8;
        w = normals + ((u8 *)rec)[10] * 8;
        gte_ldv3(i0, i1, w);
        gte_nct();
        link = (u_long *)((int)ot + (d >> 2) * 4);
        out[0] = *link | 0x09000000;
        *link = (u_long)out << 8 >> 8;
        i1 = rec[3];
        i0 = rec[4];
        d = rec[5];
        words[3] = i1;
        words[6] = i0;
        words[9] = d;
        gte_stsxy3_gt3(out);
        gte_strgb3_gt3(out);
        words += 10;
        out += 10;
    }
    s->prim = out;
}

void func_8006358C(PartDraw *s)
{
    u_long *out;
    s32 *words;
    int i;
    s32 *xy;
    s16 *z;
    s32 *rec;
    int n;
    u_long *ot;
    int normals;
    u_int w;
    int i0;
    int i1;
    int i2;
    int a;
    int d;
    int op;
    u_long *link;
    int bias;
    int t;

    xy = s->sxy;
    z = s->sz;
    out = s->prim;
    rec = s->list + 1;
    ot = s->nearOt;
    normals = s->f3F0;
    n = s->list[0];
    gte_mtc2(0x3C808080, 6);
    words = (s32 *)out;
    for (i = 0; i < n; i++, rec += 6) {
        w = rec[1];
        i0 = w & 0xFF;
        w >>= 8;
        i1 = w & 0xFF;
        a = xy[i0];
        gte_lwc2o(&xy[i1], 13, 0);
        w >>= 8;
        i2 = w & 0xFF;
        gte_lwc2o(&xy[i2], 14, 0);
        w >>= 8;
        gte_mtc2(a, 12);
        d = xy[w];
        gte_nclip_b();
        gte_mfc2(op, 24);
        gte_mtc2(d, 12);
        if (op <= 0) {
            gte_nclip_b();
            gte_mfc2_n(op, 24);
            if (op >= 0) {
                continue;
            }
        }
        d = (z[i0] + z[i1] + z[i2] + z[w]) >> 2;
        d >>= s->shift;
        bias = s->bias;
        d -= bias;
        if ((u_int)(d + 0x4B) >= 0x98) {
            continue;
        }
        i0 = normals + ((u8 *)rec)[8] * 8;
        gte_ldv0(i0);
        gte_ncs();
        i1 = normals + ((u8 *)rec)[9] * 8;
        i2 = normals + ((u8 *)rec)[10] * 8;
        w = normals + ((u8 *)rec)[11] * 8;
        gte_ldv2(w);
        gte_ldv1(i2);
        gte_swc2o(out, 22, 4);
        gte_ldv0(i1);
        gte_nct();
        link = (u_long *)((int)ot + (d >> 2) * 4);
        out[0] = *link | 0x0C000000;
        *link = (u_long)out << 8 >> 8;
        d = rec[3];
        words[2] = a;
        words[3] = d;
        t = rec[4];
        a = rec[5];
        words[9] = a;
        a = (u_int)a >> 16;
        words[6] = t;
        words[12] = a;
        gte_stsxy3_gt4q(out);
        gte_swc2o(out, 20, 0x10);
        gte_swc2o(out, 21, 0x1C);
        gte_swc2o(out, 22, 0x28);
        words += 13;
        out += 13;
    }
    s->prim = out;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800637B0);

void func_80063AF0(void)
{
    s32 buffer, i;
    POLY_F4 *quads;
    POLY_G3 *triangles;
    POLY_FT4 *textured;
    SPRT *sprites;
    POLY_FT3 *arrow;

    D_800BD074 = func_80027410(sizeof(AviDisplay));
    for (buffer = 0; buffer < 2; buffer++) {
        D_800BD078 = func_80027410(sizeof(AviPackets));
        D_800BD074->buffers[buffer] = D_800BD078;
        quads = D_800BD078->quads;
        for (i = 0; i < 16; i++) {
            setPolyF4(quads);
            setSemiTrans(quads, 1);
            quads++;
        }
        triangles = D_800BD078->triangles;
        for (i = 0; i < 4; i++) {
            setPolyG3(triangles);
            setSemiTrans(triangles, 1);
            triangles++;
        }
        textured = D_800BD078->textured;
        for (i = 0; i < 12; i++) {
            setPolyFT4(textured);
            setSemiTrans(textured, 1);
            textured++;
        }
        for (i = 0; i < 64; i++) {
            setLineF2(&D_800BD078->lines[i]);
            setSemiTrans(&D_800BD078->lines[i], 1);
        }
        for (i = 0; i < 8; i++) {
            setLineG2(&D_800BD078->gradients[i]);
            setSemiTrans(&D_800BD078->gradients[i], 1);
        }
        for (i = 0; i < 1; i++) {
            setLineG4(&D_800BD078->path[i]);
            setSemiTrans(&D_800BD078->path[i], 1);
        }
        for (i = 0; i < 4; i++) {
            arrow = &D_800BD078->arrows[i];
            setPolyFT3(arrow);
            arrow->r0 = 0x43;
            arrow->g0 = 0x13;
            arrow->b0 = 0;
            arrow->tpage = 0x36;
            arrow->clut = 0x7F98;
            arrow->u0 = 0x8A;
            arrow->v0 = 0x21;
            arrow->u1 = 0x9D;
            arrow->v1 = 0x21;
            arrow->u2 = 0x9D;
            arrow->v2 = 0x35;
            setSemiTrans(arrow, 1);
            if (i != 3)
                CatPrim(arrow, arrow + 1);
        }
        sprites = D_800BD078->sprites;
        for (i = 0; i < 8; i++) {
            setSprt(sprites);
            setSemiTrans(sprites, 1);
            sprites->clut = 0x7F98;
            sprites++;
        }
        setSprt(&D_800BD078->icon);
        D_800BD078->icon.u0 = 0xEC;
        D_800BD078->icon.v0 = 0x8C;
        D_800BD078->icon.w = D_800BD078->icon.h = 20;
        setSemiTrans(&D_800BD078->icon, 1);
        SetDrawTPage(&D_800BD078->page, 0, 1, 0x36);
    }
}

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
    AviDisplay *p = D_800BD074;

    p->icon = 0;
    p->sprites = 0;
    p->path = 0;
    p->gradients = 0;
    p->lines = 0;
    p->textured = 0;
    p->triangles = 0;
    p->quads = 0;
    D_800BD078 = p->buffers[D_800BCE60->f4];
}

int printf(const char *fmt, ...);

void func_80063FCC(void)
{
    u_long *ot = D_800BCE54->f10;
    s32 i;

    if ((u32)D_800BD074->quads >= 16) {
        printf("AVIPKT %d\n", D_800BD074->quads);
    } else {
        for (i = 0; i < D_800BD074->quads; i++) {
            addPrim(ot, &D_800BD078->quads[i]);
        }
    }
    for (i = 0; i < D_800BD074->triangles; i++) {
        addPrim(ot, &D_800BD078->triangles[i]);
    }
    for (i = 0; i < D_800BD074->textured; i++) {
        addPrim(ot, &D_800BD078->textured[i]);
    }
    for (i = 0; i < D_800BD074->lines; i++) {
        addPrim(ot, &D_800BD078->lines[i]);
    }
    for (i = 0; i < D_800BD074->gradients; i++) {
        addPrim(ot, &D_800BD078->gradients[i]);
    }
    for (i = 0; i < D_800BD074->path; i++) {
        addPrim(ot, &D_800BD078->path[i]);
    }
    for (i = 0; i < D_800BD074->sprites; i++) {
        addPrim(ot, &D_800BD078->sprites[i]);
    }
    if (D_800BD074->icon == 1) {
        addPrim(ot, &D_800BD078->icon);
    }
    addPrim(ot, &D_800BD078->page);
}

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

SVECTOR D_800B2C18[4] = {
    {0, -20, 0, 0}, {0, 20, 180, 0}, {-90, 20, -30, 0}, {90, 20, -30, 0},
};

/* Compass labels in eighth-turn order. Single letters have no second glyph. */
u8 D_800B2C38[8][2] = {
    {0, 0xFF}, {0, 1}, {1, 0xFF}, {2, 1},
    {2, 0xFF}, {2, 3}, {3, 0xFF}, {0, 3},
};

/* Texture U and width for each compass glyph. */
u8 D_800BCDD4[4][2] = {
    {70, 15}, {86, 15}, {120, 16}, {104, 15},
};

void func_8006477C(s32 x, s32 y)
{
    s32 xy[4];
    s32 pad[2]; /* FAKE(pad): eight unused bytes between the projected vertices and face tests */
    s32 face[4];
    long depth, flag;
    s32 i;
    s32 dim, bright;
    POLY_G3 *tri;
    LINE_G2 *edge;

    SetGeomOffset(x, y);
    for (i = 0; i < 4; i++)
        RotTransPers(&D_800B2C18[i], &xy[i], &depth, &flag);
    SetGeomOffset(160, 120);
    face[0] = NormalClip(xy[0], xy[2], xy[1]);
    face[1] = NormalClip(xy[0], xy[1], xy[3]);
    face[2] = NormalClip(xy[0], xy[3], xy[2]);
    face[3] = NormalClip(xy[1], xy[2], xy[3]);
    dim = 0x10;
    bright = 0x40;
    tri = &D_800BD078->triangles[D_800BD074->triangles];
    if (face[0] > 0) {
        tri->r0 = 0;
        tri->g0 = dim;
        tri->b0 = 0;
        tri->r1 = 0;
        tri->g1 = dim;
        tri->b1 = 0;
        tri->r2 = 0;
        tri->g2 = bright;
        tri->b2 = 0;
        *(s32 *)&tri->x0 = xy[0];
        *(s32 *)&tri->x1 = xy[2];
        *(s32 *)&tri->x2 = xy[1];
        tri++;
        D_800BD074->triangles++;
    }
    if (face[1] > 0) {
        tri->r0 = 0;
        tri->g0 = dim;
        tri->b0 = 0;
        tri->r1 = 0;
        tri->g1 = bright;
        tri->b1 = 0;
        tri->r2 = 0;
        tri->g2 = dim;
        tri->b2 = 0;
        *(s32 *)&tri->x0 = xy[0];
        *(s32 *)&tri->x1 = xy[1];
        *(s32 *)&tri->x2 = xy[3];
        tri++;
        D_800BD074->triangles++;
    }
    if (face[2] > 0) {
        tri->r0 = 0;
        tri->g0 = dim;
        tri->b0 = 0;
        tri->r1 = 0;
        tri->g1 = dim;
        tri->b1 = 0;
        tri->r2 = 0;
        tri->g2 = dim;
        tri->b2 = 0;
        *(s32 *)&tri->x0 = xy[0];
        *(s32 *)&tri->x1 = xy[3];
        *(s32 *)&tri->x2 = xy[2];
        tri++;
        D_800BD074->triangles++;
    }
    if (face[3] > 0) {
        tri->r0 = 0;
        tri->g0 = bright;
        tri->b0 = 0;
        tri->r1 = 0;
        tri->g1 = dim;
        tri->b1 = 0;
        tri->r2 = 0;
        tri->g2 = dim;
        tri->b2 = 0;
        *(s32 *)&tri->x0 = xy[1];
        *(s32 *)&tri->x1 = xy[2];
        *(s32 *)&tri->x2 = xy[3];
        D_800BD074->triangles++;
    }
    dim = 0x18;
    edge = &D_800BD078->gradients[D_800BD074->gradients];
    if ((face[0] >= 0) || (face[1] >= 0)) {
        edge->r0 = 0;
        edge->g0 = dim;
        edge->b0 = 0;
        edge->r1 = 0;
        edge->g1 = bright;
        edge->b1 = 0;
        *(s32 *)&edge->x0 = xy[0];
        *(s32 *)&edge->x1 = xy[1];
        edge++;
        D_800BD074->gradients++;
    }
    if ((face[0] >= 0) || (face[2] >= 0)) {
        edge->r0 = 0;
        edge->g0 = dim;
        edge->b0 = 0;
        edge->r1 = 0;
        edge->g1 = dim;
        edge->b1 = 0;
        *(s32 *)&edge->x0 = xy[0];
        *(s32 *)&edge->x1 = xy[2];
        edge++;
        D_800BD074->gradients++;
    }
    if ((face[1] >= 0) || (face[2] >= 0)) {
        edge->r0 = 0;
        edge->g0 = dim;
        edge->b0 = 0;
        edge->r1 = 0;
        edge->g1 = dim;
        edge->b1 = 0;
        *(s32 *)&edge->x0 = xy[0];
        *(s32 *)&edge->x1 = xy[3];
        edge++;
        D_800BD074->gradients++;
    }
    if ((face[0] >= 0) || (face[3] >= 0)) {
        edge->r0 = 0;
        edge->g0 = bright;
        edge->b0 = 0;
        edge->r1 = 0;
        edge->g1 = dim;
        edge->b1 = 0;
        *(s32 *)&edge->x0 = xy[1];
        *(s32 *)&edge->x1 = xy[2];
        edge++;
        D_800BD074->gradients++;
    }
    if ((face[1] >= 0) || (face[3] >= 0)) {
        edge->r0 = 0;
        edge->g0 = bright;
        edge->b0 = 0;
        edge->r1 = 0;
        edge->g1 = dim;
        edge->b1 = 0;
        *(s32 *)&edge->x0 = xy[1];
        *(s32 *)&edge->x1 = xy[3];
        edge++;
        D_800BD074->gradients++;
    }
    if ((face[2] >= 0) || (face[3] >= 0)) {
        edge->r0 = 0;
        edge->g0 = dim;
        edge->b0 = 0;
        edge->r1 = 0;
        edge->g1 = dim;
        edge->b1 = 0;
        *(s32 *)&edge->x0 = xy[2];
        *(s32 *)&edge->x1 = xy[3];
        D_800BD074->gradients++;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80064CB4);

s32 func_80064D98(Unk80063E4C *ctx, s32 arg1)
{
    MATRIX rotation;
    DVECTOR left, right;
    MATRIX view;
    long depth, flag, first;
    s32 pitch;
    SVECTOR *v = (SVECTOR *)0x1F800000;
    SVECTOR *angles = v + 3;
    DVECTOR *label = (DVECTOR *)(v + 4);
    LINE_F2 *line;
    SPRT *digit;
    s32 i, fade, delta, degrees, value, y, z;
    u8 r, g, b;

    pitch = ctx->angles->vx;
    angles->vx = pitch;
    angles->vy = 0;
    angles->vz = ctx->angles->vz;
    func_800308F0(angles, &rotation);
    func_800308F0(ctx->f10, &view);
    MulMatrix2(&view, &rotation);
    SetRotMatrix(&rotation);
    rotation.t[0] = rotation.t[1] = rotation.t[2] = 0;
    SetTransMatrix(&rotation);
    line = &D_800BD078->lines[D_800BD074->lines];
    i = -4;
    angles->vx = (pitch / 227 + i) * 227;
    for (; i < 5; i++) {
        fade = (i < 0 ? 5 + i : 5 - i) * 2;
        fade = fade * fade * 4;
        if (fade > 255)
            fade = 255;
        r = D_800C6D60.f8 * fade >> 8;
        g = D_800C6D60.f9 * fade >> 8;
        b = D_800C6D60.fA * fade >> 8;
        y = -angleSinTable[angles->vx & 0x3FFF] >> 4;
        v[0].vy = v[1].vy = v[2].vy = y;
        z = angleSinTable[(angles->vx & 0x3FFF) + 0x1000] >> 4;
        v[0].vz = v[1].vz = v[2].vz = z;
        if (!angles->vx) {
            delta = angles->vx - pitch;
            if (delta < 0)
                delta = -delta;
            if (delta < 445)
                delta = 445;
            v[0].vx = -100 - (delta >> 2);
            v[1].vx = -100 - (delta >> 1);
        } else {
            delta = angles->vx - pitch;
            if (delta < 0)
                delta = -delta;
            v[0].vx = -200 - (delta >> 4);
            v[1].vx = -200 - (delta >> 3);
        }
        v[2].vx = v[1].vx + 20;
        RotTransPers3(v, v + 1, v + 2, (s32 *)&line->x0, (s32 *)&line->x1, (s32 *)label, &depth, &flag);
        if (!(flag & 0x80000000)) {
            line->r0 = r;
            line->g0 = g;
            line->b0 = b;
            line++;
            D_800BD074->lines++;
        }
        v[0].vx = -v[0].vx;
        v[1].vx = -v[1].vx;
        v[2].vx = v[1].vx - 20;
        RotTransPers3(v, v + 1, v + 2, (s32 *)&line->x0, (s32 *)&line->x1, (s32 *)label, &depth, &flag);
        if (!(flag & 0x80000000)) {
            line->r0 = r;
            line->g0 = g;
            line->b0 = b;
            line++;
            D_800BD074->lines++;
        }
        angles->vx += 227;
    }

    angles->vx = pitch;
    v[0].vx = -208;
    v[1].vx = -192;
    v[2].vx = -152;
    v[0].vy = -angleSinTable[angles->vx & 0x3FFF] >> 4;
    v[0].vz = angleSinTable[(angles->vx & 0x3FFF) + 0x1000] >> 4;
    v[1].vy = v[0].vy;
    v[2].vy = v[0].vy;
    v[1].vz = v[0].vz;
    v[2].vz = v[0].vz;
    RotTransPers3(v, v + 1, v + 2, (s32 *)&line->x0, (s32 *)&line->x1, (s32 *)label, &depth, &flag);
    if (!(flag & 0x80000000)) {
        line->r0 = D_800C6D60.f8;
        line->g0 = D_800C6D60.f9;
        line->b0 = D_800C6D60.fA;
        line++;
        D_800BD074->lines++;
    }
    first = flag;
    left = *label;
    v[0].vx = -v[0].vx;
    v[1].vx = -v[1].vx;
    v[2].vx = -v[2].vx;
    RotTransPers3(v, v + 1, v + 2, (s32 *)&line->x0, (s32 *)&line->x1, (s32 *)label, &depth, &flag);
    if (!(flag & 0x80000000)) {
        line->r0 = D_800C6D60.f8;
        line->g0 = D_800C6D60.f9;
        line->b0 = D_800C6D60.fA;
        D_800BD074->lines++;
    }
    first |= flag;
    right = *label;
    if (!(first & 0x80000000)) {
        digit = &D_800BD078->sprites[D_800BD074->sprites];
        degrees = pitch * 360 / 16384;
        if (degrees < 0) {
            func_8003B7B0(-1, left.vx - 9, left.vy - 3, 3, digit++, D_800C6D60.f11);
            D_800BD074->sprites++;
            func_8003B7B0(-1, right.vx - 9, right.vy - 3, 3, digit++, D_800C6D60.f11);
            D_800BD074->sprites++;
            degrees = -degrees;
        }
        value = (degrees / 10) % 10;
        func_8003B7B0(value, left.vx - 4, left.vy - 3, 3, digit++, D_800C6D60.f11);
        D_800BD074->sprites++;
        func_8003B7B0(value, right.vx - 4, right.vy - 3, 3, digit++, D_800C6D60.f11);
        D_800BD074->sprites++;
        value = degrees % 10;
        func_8003B7B0(value, left.vx + 1, left.vy - 3, 3, digit++, D_800C6D60.f11);
        D_800BD074->sprites++;
        func_8003B7B0(value, right.vx + 1, right.vy - 3, 3, digit, D_800C6D60.f11);
        D_800BD074->sprites++;
    }
    return 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80065598);

#define COMPASS_QUAD(a, b, c, d, letter) { \
    poly->tpage = 0x36; \
    poly->clut = 0x7F98; \
    poly->r0 = D_800C6D60.fB >> 2; \
    poly->g0 = D_800C6D60.fC >> 2; \
    poly->b0 = D_800C6D60.fD >> 2; \
    *(s32 *)&poly->x0 = xy[a]; \
    *(s32 *)&poly->x1 = xy[b]; \
    *(s32 *)&poly->x2 = xy[c]; \
    *(s32 *)&poly->x3 = xy[d]; \
    { \
        u8 *uv = D_800BCDD4[D_800B2C38[dir][letter]]; \
        poly->u0 = uv[0]; \
        poly->v0 = 40; \
        poly->u1 = uv[0] + uv[1]; \
        poly->v1 = 40; \
        poly->u2 = uv[0]; \
        poly->v2 = 50; \
        poly->u3 = uv[0] + uv[1]; \
        poly->v3 = 50; \
    } \
}

s32 func_800657B0(Unk80063E4C *ctx, s32 angle)
{
    SVECTOR v[6];
    s32 xy[6];
    long depth, flag;
    s32 dir, y, top;
    s32 x0, x1, x2, z0, z1, z2;
    POLY_FT4 *poly;

    angle &= 0x3FFF;
    if (angle & 0x7FF)
        return -1;

    dir = angle >> 11;
    if (angle & 0x800) {
        x0 = angleSinTable[(angle - 192) & 0x3FFF] >> 3;
        x1 = angleSinTable[angle & 0x3FFF] >> 3;
        z0 = angleSinTable[((angle - 192) & 0x3FFF) + 0x1000] >> 3;
        x2 = angleSinTable[(angle + 192) & 0x3FFF] >> 3;
        y = ((angleSinTable[-ctx->angles->vx & 0x3FFF] >> 2) * 3) >> 2;
        z1 = angleSinTable[(angle & 0x3FFF) + 0x1000] >> 3;
        z2 = angleSinTable[((angle + 192) & 0x3FFF) + 0x1000] >> 3;
        top = y - 144;

        v[0].vx = x0;
        v[0].vz = z0;
        v[1].vx = x1;
        v[1].vz = z1;
        v[2].vx = x2;
        v[2].vz = z2;
        v[3].vx = x0;
        v[3].vz = z0;
        v[4].vx = x1;
        v[4].vz = z1;
        v[5].vx = x2;
        v[5].vz = z2;
        v[3].vy = y;
        v[4].vy = y;
        v[5].vy = y;
        v[0].vy = top;
        v[1].vy = top;
        v[2].vy = top;

        RotTransPers3(v, v + 1, v + 2, xy, xy + 1, xy + 2, &depth, &flag);
        RotTransPers3(v + 3, v + 4, v + 5, xy + 3, xy + 4, xy + 5, &depth, &flag);

        poly = &D_800BD078->textured[D_800BD074->textured];
        COMPASS_QUAD(0, 1, 3, 4, 0);
        poly++;
        D_800BD074->textured++;
        COMPASS_QUAD(1, 2, 4, 5, 1);
    } else {
        x0 = angleSinTable[(angle - 128) & 0x3FFF] >> 3;
        x1 = angleSinTable[(angle + 128) & 0x3FFF] >> 3;
        z0 = angleSinTable[((angle - 128) & 0x3FFF) + 0x1000] >> 3;
        y = ((angleSinTable[-ctx->angles->vx & 0x3FFF] >> 2) * 3) >> 2;
        top = y - 196;
        z1 = angleSinTable[((angle + 128) & 0x3FFF) + 0x1000] >> 3;
        v[0].vx = x0;
        v[0].vz = z0;
        v[1].vx = x1;
        v[1].vz = z1;
        v[2].vx = x0;
        v[2].vz = z0;
        v[3].vx = x1;
        v[3].vz = z1;
        v[2].vy = y;
        v[3].vy = y;
        v[0].vy = top;
        v[1].vy = top;

        RotTransPers3(v, v + 1, v + 2, xy, xy + 1, xy + 2, &depth, &flag);
        RotTransPers(v + 3, xy + 3, &depth, &flag);

        poly = &D_800BD078->textured[D_800BD074->textured];
        COMPASS_QUAD(0, 1, 2, 3, 0);
    }
    return ++D_800BD074->textured;
}

#undef COMPASS_QUAD


s32 func_80065D8C(Unk80063E4C *arg0, s32 arg1)
{
    union {
        struct { DVECTOR pad[2]; VECTOR local; } view;
        DVECTOR xy[3];
    } scratch;
    Unk800C6ED0 *target;
    Unk800C67A0 *screen;
    LINE_G4 *line;
    s32 angle, elevation, i;
    s32 dx, dy;
    s16 height;
    s32 width;
    s32 sine, cosine;
    u8 r, g, b;

    if (D_800C6D60.fE == 0xFF)
        return 0;
    target = D_800C6ED0[D_800C6D60.fE];
    if (!target)
        return 0;
    if (!(target->f0 & 1))
        return 0;
    if (target->f18 < 0x400 && (~target->f20 & 0x20000))
        return 0;
    if (target->f20 & 0x20000) {
        screen = D_800C67A0[D_800C6D60.fE];
        if (!screen)
            return 0;
        dx = screen->f8 - 160;
        dy = screen->fA - 120;
        if (SquareRoot0(dx * dx + dy * dy) < 64)
            return 0;
    }
    func_80044F94(&D_800BCE54->f28->f4, &D_800BCE5C[D_800C6D60.fE]->f8, &scratch.view.local);
    angle = angleAtan2(scratch.view.local.vx, scratch.view.local.vy);
    elevation = angleAtan2(SquareRoot0(scratch.view.local.vx * scratch.view.local.vx +
                                        scratch.view.local.vy * scratch.view.local.vy),
                              scratch.view.local.vz);
    height = angleSinTable[(elevation >> 1) & 0x3FFF] >> 9;
    scratch.xy[0].vx = 0;
    width = height;
    scratch.xy[0].vy = width;
    if (width < 6)
        scratch.xy[0].vy = 6;
    width = 11 - (height >> 1);
    if (width < 3)
        width = 3;
    scratch.xy[1].vx = width;
    scratch.xy[2].vx = -width;
    scratch.xy[1].vy = 0;
    scratch.xy[2].vy = 0;
    sine = angleSinTable[angle & 0x3FFF];
    cosine = angleSinTable[(angle & 0x3FFF) + 0x1000];
    dx = ((sine * 3) >> 10) + 160;
    dy = ((cosine * 3) >> 10) + 120;
    for (i = 0; i < 3; i++) {
        s16 x = scratch.xy[i].vx;
        s16 y = scratch.xy[i].vy;
        scratch.xy[i].vx = ((cosine * x + sine * y) >> 14) + dx;
        scratch.xy[i].vy = ((-sine * x + cosine * y) >> 14) + dy;
    }
    r = D_800C6D60.f8 >> 2;
    g = D_800C6D60.f9 >> 2;
    b = D_800C6D60.fA >> 2;
    line = &D_800BD078->path[D_800BD074->path];
    line->r0 = r;
    line->g0 = g;
    line->b0 = b;
    line->r1 = D_800C6D60.f8;
    line->g1 = D_800C6D60.f9;
    line->b1 = D_800C6D60.fA;
    line->r2 = r;
    line->g2 = g;
    line->b2 = b;
    line->r3 = r;
    line->g3 = g;
    line->b3 = b;
    *(s32 *)&line->x0 = *(s32 *)&scratch.xy[1];
    *(s32 *)&line->x1 = *(s32 *)&scratch.xy[0];
    *(s32 *)&line->x2 = *(s32 *)&scratch.xy[2];
    *(s32 *)&line->x3 = *(s32 *)&scratch.xy[1];
    D_800BD074->path++;
    return 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800660F8);

/* The index of the newest of the 32 saved points, and of the one drawn. */
u8 D_800BD070[2];
extern VECTOR predictedPositions[32];
extern s32 D_800C6EC8[];

int func_800662B4(void)
{
    MATRIX m;
    VECTOR ahead;
    VECTOR out;
    SVECTOR sv;
    int sxy[2];
    long p;
    long flag;
    Unk800BCE4C *obj;
    Unk800C6ED0 *target;
    VECTOR *pt;
    VECTOR *points;
    VECTOR *shown;
    SPRT *icon;
    s32 back;
    s32 row;
    s32 newest;

    obj = D_800BCE5C[0];
    func_80030778(&obj->f18, &m);
    SetRotMatrix(&m);
    ahead.vx = 0;
    ahead.vy = 0;
    ahead.vz = 0x1580000;
    ApplyRotMatrixLV(&ahead, &out);
    if (~D_800BCE60->f0 & 0x20000000) {
        D_800BD070[0]++;
    }
    if (D_800BD070[0] >= 32) {
        D_800BD070[0] = 0;
    }
    points = predictedPositions;
    newest = D_800BD070[0];
    pt = points + newest;
    pt->vx = obj->f8.vx + out.vx + (obj->f38.vx << 5);
    pt->vy = obj->f8.vy + out.vy + (obj->f38.vy << 5);
    pt->vz = obj->f8.vz + out.vz + (obj->f38.vz << 5);
    target = D_800C6ED0[D_800C6D60.fE];
    if (target == 0) {
        return 1;
    }
    back = (target->f4 << 5) / D_800C6EC8[0];
    if (back >= 32) {
        back = 31;
    }
    row = back >> 1;
    row = (row & 3) + (row & 12) * 16;
    {
        Unk800BCE54_28 *view = D_800BCE54->f28;

        D_800BD070[1] = (newest - back) & 31;
        func_800308F0((SVECTOR *)((char *)view + 0x14), &m);
    }
    m.t[0] = m.t[1] = m.t[2] = 0;
    shown = points + D_800BD070[1];
    sv.vx = (shown->vx - D_800BCE54->f28->f4) >> 12;
    sv.vy = (shown->vy - D_800BCE54->f28->f8) >> 12;
    sv.vz = (shown->vz - D_800BCE54->f28->fC) >> 12;
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    RotTransPers(&sv, sxy, &p, &flag);
    if (flag < 0) {
        return 0;
    }
    if (target->f0 & 0x20) {
        icon = &D_800BD078->icon;
        icon->r0 = D_800C6D60.fB;
        icon->g0 = D_800C6D60.fC;
        icon->b0 = D_800C6D60.fD;
        icon->clut = row + 0x7E18;
        icon->x0 = ((DVECTOR *)sxy)->vx - 10;
        icon->y0 = ((DVECTOR *)sxy)->vy - 10;
        D_800BD074->icon++;
    }
}

s32 func_80066A74(s32, s32);

void func_80066590(Unk80063E4C *ctx)
{
    SVECTOR point;
    SVECTOR screen;
    MATRIX matrix;
    VECTOR offset;
    long depth, flag;
    Unk800BCE4C *player = D_800BCE5C[0];
    LINE_F2 *line;
    VECTOR *camera;
    s32 idx = D_800C6D60.fE;
    s32 height, delta, frames;

    if (idx != 0xFF && (D_800BCE60->f38C == 13 || (~D_800C6FD0[idx] & 0x400))) {
        height = D_800BCE5C[idx]->f8.vy;
        if (height < player->f8.vy)
            height = ctx->f2C;
    } else {
        height = ctx->f2C;
    }
    delta = 0;
    if (player->f8.vy < height)
        delta = height - player->f8.vy;
    frames = func_80066A74(delta, player->f38.vy + (player->f38.vy >> 1));
    if (D_800BCE60->f3AA == 9 || (func_8003A5C0() == 1 && D_800BCE60->f3AB == 9)) {
        offset.vx = player->f38.vx * frames;
        offset.vz = player->f38.vz * frames;
    } else {
        offset.vx = (player->f38.vx + (player->f38.vx >> 1)) * frames;
        offset.vz = (player->f38.vz + (player->f38.vz >> 1)) * frames;
    }
    camera = (VECTOR *)&D_800BCE54->f28->f4;
    point.vx = (player->f8.vx + offset.vx - camera->vx) >> 12;
    point.vy = (height - camera->vy) >> 12;
    point.vz = (player->f8.vz + offset.vz - camera->vz) >> 12;
    func_800308F0((SVECTOR *)&D_800BCE54->f28->f14, &matrix);
    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTransPers(&point, (s32 *)&screen, &depth, &flag);
    line = &D_800BD078->lines[D_800BD074->lines];
    line->r0 = D_800C6D60.f8;
    line->g0 = D_800C6D60.f9;
    line->b0 = D_800C6D60.fA;
    line->x0 = screen.vx - 10;
    line->y0 = screen.vy - 10;
    line->x1 = screen.vx + 10;
    line->y1 = screen.vy + 10;
    D_800BD074->lines++;
    line++;
    line->r0 = D_800C6D60.f8;
    line->g0 = D_800C6D60.f9;
    line->b0 = D_800C6D60.fA;
    line->x0 = screen.vx - 10;
    line->y0 = screen.vy + 10;
    line->x1 = screen.vx + 10;
    line->y1 = screen.vy - 10;
    D_800BD074->lines++;
    line++;
    line->r0 = D_800C6D60.f8;
    line->g0 = D_800C6D60.f9;
    line->b0 = D_800C6D60.fA;
    line->x0 = screen.vx;
    line->y0 = screen.vy - 6;
    line->x1 = screen.vx + 6;
    line->y1 = screen.vy;
    D_800BD074->lines++;
    line++;
    line->r0 = D_800C6D60.f8;
    line->g0 = D_800C6D60.f9;
    line->b0 = D_800C6D60.fA;
    line->x0 = screen.vx + 6;
    line->y0 = screen.vy;
    line->x1 = screen.vx;
    line->y1 = screen.vy + 6;
    D_800BD074->lines++;
    line++;
    line->r0 = D_800C6D60.f8;
    line->g0 = D_800C6D60.f9;
    line->b0 = D_800C6D60.fA;
    line->x0 = screen.vx;
    line->y0 = screen.vy + 6;
    line->x1 = screen.vx - 6;
    line->y1 = screen.vy;
    D_800BD074->lines++;
    line++;
    line->r0 = D_800C6D60.f8;
    line->g0 = D_800C6D60.f9;
    line->b0 = D_800C6D60.fA;
    line->x0 = screen.vx - 6;
    line->y0 = screen.vy;
    line->x1 = screen.vx;
    line->y1 = screen.vy - 6;
    D_800BD074->lines++;
}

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

/* Blends two vertex lists (a count, then five-word records of three packed
   positions as func_800616B0 reads them) by arg0 into a third: each vertex of
   the first goes to IR1-3, the matching one of the second to the far colour,
   and INTPL gives the result. Returns the end of the output. The second
   parameter's register then holds the first list's packed depth word. */
u_long *func_80066A9C(s32 arg0, s32 *arg1, s32 *arg2, u_long *arg3)
{
    s32 *a;
    s32 *b;
    s16 *o;
    s32 n;
    s32 ax;
    s32 ay;
    s32 az;
    s32 bx;
    s32 by;
    s32 bz;
    s32 wb;

    gte_mtc2(arg0, 8);
    a = arg1 + 1;
    b = arg2 + 1;
    o = (s16 *)arg3 - 8;
    n = arg1[0];
    arg3[0] = n;
    do {
        ax = a[0];
        az = *(s16 *)&a[3];
        arg1 = (s32 *)a[3];
        ay = ax >> 16;
        ax = (s16)ax;
        gte_mtc2(ax, 9);
        gte_mtc2(ay, 10);
        gte_mtc2(az, 11);
        bx = b[0];
        bz = *(s16 *)&b[3];
        by = bx >> 16;
        bx = (s16)bx;
        wb = b[3];
        gte_ctc2(bx, 21);
        gte_ctc2(by, 22);
        gte_ctc2(bz, 23);
        gte_intpl();
        o += 10;
        bx = b[1];
        bz = wb >> 16;
        by = bx >> 16;
        bx = (s16)bx;
        gte_mfc2(ax, 9);
        gte_mfc2(ay, 10);
        gte_mfc2(az, 11);
        o[0] = ax;
        o[1] = ay;
        o[6] = az;
        ax = a[1];
        az = (s32)arg1 >> 16;
        ay = ax >> 16;
        ax = (s16)ax;
        gte_mtc2(ax, 9);
        gte_mtc2(ay, 10);
        gte_mtc2(az, 11);
        gte_ctc2(bx, 21);
        gte_ctc2(by, 22);
        gte_ctc2(bz, 23);
        gte_intpl();
        bx = b[2];
        bz = *(s16 *)&b[4];
        by = bx >> 16;
        bx = (s16)bx;
        gte_mfc2(ax, 9);
        gte_mfc2(ay, 10);
        gte_mfc2(az, 11);
        o[2] = ax;
        o[3] = ay;
        o[7] = az;
        ax = a[2];
        az = *(s16 *)&a[4];
        ay = ax >> 16;
        ax = (s16)ax;
        gte_mtc2(ax, 9);
        gte_mtc2(ay, 10);
        gte_mtc2(az, 11);
        gte_ctc2(bx, 21);
        gte_ctc2(by, 22);
        gte_ctc2(bz, 23);
        gte_intpl();
        a += 5;
        b += 5;
        n -= 3;
        gte_mfc2(ax, 9);
        gte_mfc2(ay, 10);
        gte_mfc2(az, 11);
        o[4] = ax;
        o[5] = ay;
        o[8] = az;
    } while (n > 0);
    o += 10;
    return (u_long *)o;
}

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

extern void *D_800B2C48[];
extern void *D_800B2C60[];

/* Sorts the frame's object list (16-byte entries ended by a 0xFF model) into
   four draw lists and a list of screen marks. An entry further than 0x22018
   taxicab units (in 1/1024ths) from the eye is dropped. One with no flag in
   0xF is a far object: one fixed model, position only. The others pick one
   of three models by distance and one of three meshes of it (lod 0 to 2),
   then go to the plain list (flags 9), the list with animated parts (flag 2,
   which also gets the control filter and a second matrix) or the list of
   parts without animation. Each is culled against the view by its radius
   projected at its depth. Every list ends with a marker.
   cam->f20, f22 and the filter axes are read as unsigned and cast back. */
#define TB ((DrawTables *)arg0)
#define O1 ((DrawPlain *)arg2)
#define O2 ((DrawParts *)arg3)
#define O3 ((DrawParts *)arg4)
#define O4 ((DrawFar *)arg5)
#define MK ((DrawMarks *)arg6)

void func_80067494(s32 arg0, Unk80067380 *arg1, void *arg2, void *arg3, void *arg4, void *arg5, s32 *arg6)
{
    MATRIX m;
    SVECTOR ang;
    Unk800BCE54_28 *cam;
    VECTOR *eye;
    MATRIX *rot;
    MATRIX *rot2;
    int lim;
    int h;
    int halfw;
    int halfh;
    AxisFilter *filter;
    int lod;
    int x, y, z;
    int idx;

    cam = D_800BCE54->f28;
    h = cam->f24;
    lim = h << 2;
    lim += h << 3;
    eye = (VECTOR *)&cam->f4;
    rot = &D_800BCE54->f4C;
    rot2 = (MATRIX *)((char *)D_800BCE54 + 0x6C);
    halfw = (s16)*(u16 *)&cam->f20 >> 1;
    halfh = (s16)*(u16 *)&cam->f22 >> 1;
    for (; arg1->f0 != 0xFF; arg1++) {
        VECTOR *pos = arg1->f8;
        int dx = pos->vx - eye->vx;
        int dy = pos->vy - eye->vy;
        int dz = pos->vz - eye->vz;
        int dist;

        x = dx >> 10;
        y = dy >> 10;
        z = dz >> 10;
        dist = abs(x) + abs(y) + abs(z);
        if (dist > 0x22018) {
            continue;
        }
        if (arg1->f4 & 0xF) {
            DrawModel *model;
            void *mesh;

            idx = arg1->f0;
            idx *= 4;
            filter = D_800BD090;
            if (lim * 4 < dist) {
                idx += 2;
            } else if (lim * 2 < dist) {
                idx += 1;
            }
            model = TB->near[idx];
            if (lim < dist) {
                lod = 0;
                mesh = model->mesh[0];
            } else if ((lim >> 1) < dist) {
                lod = 1;
                mesh = model->mesh[1];
            } else {
                lod = 2;
                mesh = model->mesh[2];
            }
            x >>= 2 - lod;
            y >>= 2 - lod;
            z >>= 2 - lod;
            gte_SetRotMatrix(rot);
            gte_mtc2_2((x & 0xFFFF) | (y << 16), z, 0, 1);
            gte_rtps();
            if (arg1->f4 & 9) {
                O1->f0 = arg1->f1;
                O1->f2 = arg1->f2;
                O1->slot = &TB->near[idx];
                O1->lod = lod;
                O1->model = model;
                O1->mesh = mesh;
                O1->f34 = D_800B2C48[arg1->f6];
                gte_stlvnl(O1->m.t);
            }
            if (arg1->f4 & 2) {
                DrawModel **parts;
                int k;

                O2->filter = filter;
                O2->f9C = D_800B2C60[arg1->f7];
                parts = (DrawModel **)TB->near[3];
                for (k = 0; k < 2; k++) {
                    DrawModel *p = parts[k];
                    void *v;

                    if (lod == 0) {
                        v = p->mesh[0];
                    } else if (lod == 1) {
                        v = p->mesh[1];
                    } else {
                        v = p->mesh[2];
                    }
                    O2->f4[k] = v;
                    O2->f18[k] = p;
                }
                O2->f20 = parts[2];
                O2->f24 = parts[7];
                O2->f28 = parts[9];
                for (k = 0; k < 10; k++) {
                    DrawModel *p = parts[k + 2];
                    void *v;

                    if (lod == 0) {
                        v = p->mesh[0];
                    } else if (lod == 1) {
                        v = p->mesh[1];
                    } else {
                        v = p->mesh[2];
                    }
                    O2->f2C[k] = v;
                    if (k == 0) {
                        O2->fC = v;
                    }
                    if (k == 5) {
                        O2->f10 = v;
                    }
                    if (k == 7) {
                        O2->f14 = v;
                    }
                }
                O2->lod = lod;
                gte_stlvnl(O2->m.t);
            } else {
                DrawModel **parts;
                DrawModel *a, *b, *c;
                void *va, *vb, *vc;
                int k;

                O3->filter = 0;
                O3->f9C = 0;
                parts = (DrawModel **)TB->near[3];
                for (k = 0; k < 2; k++) {
                    DrawModel *p = parts[k];
                    void *v;

                    if (lod == 0) {
                        v = p->mesh[0];
                    } else if (lod == 1) {
                        v = p->mesh[1];
                    } else {
                        v = p->mesh[2];
                    }
                    O3->f4[k] = v;
                    O3->f18[k] = p;
                }
                O3->f20 = parts[2];
                O3->f24 = parts[7];
                O3->f28 = parts[9];
                a = parts[2];
                b = parts[7];
                c = parts[9];
                if (lod == 0) {
                    va = a->mesh[0];
                    vb = b->mesh[0];
                    vc = c->mesh[0];
                } else if (lod == 1) {
                    va = a->mesh[1];
                    vb = b->mesh[1];
                    vc = c->mesh[1];
                } else {
                    va = a->mesh[2];
                    vb = b->mesh[2];
                    vc = c->mesh[2];
                }
                O3->f14 = vc;
                O3->fC = va;
                O3->f10 = vb;
                O3->lod = lod;
                gte_stlvnl(O3->m.t);
            }
            gte_mfc2_n(z, 27);
            z >>= lod;
            dist = model->radius >> (2 - lod);
            if (z < -dist) {
                continue;
            }
            gte_mfc2(y, 14);
            if (arg1->f4 & 2) {
                O2->depth = z;
            } else if (arg1->f4 & 4) {
                O3->depth = z;
            }
            if (z <= 0) {
                z = 1;
            }
            z = dist * h / z;
            x = (y << 16) >> 16;
            y >>= 16;
            if (dist * 16 < z) {
                z = dist * 4;
            }
            if (abs(x) > halfw + z) {
                continue;
            }
            if (abs(y) > halfh + z) {
                continue;
            }
            func_80030778((SVECTOR *)((char *)arg1->f8 + 0x10), &m);
            if (arg1->fC != 0) {
                int n = MK->count;

                MK->marks[n].id = arg1->fC;
                MK->marks[n].x = x;
                MK->marks[n].y = y;
                MK->count = n + 1;
            }
            if (arg1->f4 & 9) {
                gte_ldclmv(&m);
                gte_rtir();
                gte_stclmv(&O1->m);
                gte_ldclmv((char *)&m + 2);
                gte_rtir();
                gte_stclmv((char *)&O1->m + 2);
                gte_ldclmv((char *)&m + 4);
                gte_rtir();
                gte_stclmv((char *)&O1->m + 4);
                arg2 = O1 + 1;
            } else if (arg1->f4 & 2) {
                if (arg1->f5 != 0) {
                    int ax = cam->fB4;
                    int ay = cam->fB6;
                    u16 bx = cam->fB4;
                    int sway = (abs(ax) + abs(ay)) * 4;
                    int az;

                    if (sway > 0x1000) {
                        sway = 0x1000;
                    }
                    sway = 0x1000 - sway;
                    ax = ((s16)*(u16 *)&filter->x >> 4) * sway / 4096;
                    ay = ((s16)*(u16 *)&filter->y >> 6) * sway / 4096;
                    az = ((s16)*(u16 *)&filter->z >> 3) * sway / 4096;
                    ang.vx = bx - ax;
                    ang.vy = cam->fB6 - ay;
                    ang.vz = cam->fB8 - az;
                    func_800308F0(&ang, &O2->m);
                    O2->m.t[0] = -cam->f2C >> (-lod + 6);
                    O2->m.t[1] = -cam->f2E >> (-lod + 6);
                    O2->m.t[2] = -cam->f30 >> (-lod + 6);
                } else {
                    gte_ldclmv(&m);
                    gte_rtir();
                    gte_stclmv(&O2->m);
                    gte_ldclmv((char *)&m + 2);
                    gte_rtir();
                    gte_stclmv((char *)&O2->m + 2);
                    gte_ldclmv((char *)&m + 4);
                    gte_rtir();
                    gte_stclmv((char *)&O2->m + 4);
                }
                gte_SetRotMatrix(rot2);
                gte_ldclmv(&m);
                gte_rtir();
                gte_stclmv(&O2->m2);
                gte_ldclmv((char *)&m + 2);
                gte_rtir();
                gte_stclmv((char *)&O2->m2 + 2);
                gte_ldclmv((char *)&m + 4);
                gte_rtir();
                gte_stclmv((char *)&O2->m2 + 4);
                arg3 = O2 + 1;
            } else {
                gte_ldclmv(&m);
                gte_rtir();
                gte_stclmv(&O3->m);
                gte_ldclmv((char *)&m + 2);
                gte_rtir();
                gte_stclmv((char *)&O3->m + 2);
                gte_ldclmv((char *)&m + 4);
                gte_rtir();
                gte_stclmv((char *)&O3->m + 4);
                gte_SetRotMatrix(rot2);
                gte_ldclmv(&m);
                gte_rtir();
                gte_stclmv(&O3->m2);
                gte_ldclmv((char *)&m + 2);
                gte_rtir();
                gte_stclmv((char *)&O3->m2 + 2);
                gte_ldclmv((char *)&m + 4);
                gte_rtir();
                gte_stclmv((char *)&O3->m2 + 4);
                arg4 = O3 + 1;
            }
        } else {
            DrawModel *model;
            DrawModel **slot;

            x = dx >> 12;
            y = dy >> 12;
            z = dz >> 12;
            gte_SetRotMatrix(rot);
            gte_mtc2_2((x & 0xFFFF) | (y << 16), z, 0, 1);
            gte_rtps();
            O4->f0 = arg1->f1;
            O4->f2 = arg1->f2;
            idx = arg1->f0;
            model = TB->far[idx];
            O4->slot = &TB->far[idx];
            O4->model = model;
            gte_stMAC123(x, y, z);
            O4->x = x;
            O4->y = y;
            O4->z = z;
            gte_mfc2(z, 27);
            dist = model->radius;
            if (z < -dist) {
                continue;
            }
            gte_mfc2(y, 14);
            if (z <= 0) {
                z = 1;
            }
            z = dist * h / z;
            x = (y << 16) >> 16;
            y >>= 16;
            if (dist * 16 < z) {
                z = dist * 4;
            }
            if (abs(x) > halfw + z) {
                continue;
            }
            if (abs(y) > halfh + z) {
                continue;
            }
            arg5 = O4 + 1;
            if (arg1->fC != 0) {
                int n = MK->count;

                MK->marks[n].id = arg1->fC;
                MK->marks[n].x = x;
                MK->marks[n].y = y;
                MK->count = n + 1;
            }
        }
    }
    O1->lod = -1;
    O2->lod = -1;
    O3->lod = -1;
    O4->model = 0;
}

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

Unk800BD080_33E4 *func_80068454(int a0, int a1, unsigned short a2, int a3)
{
    u32 used = D_800BD080->f33E0;
    s32 i;
    Unk800BD080_33E4 *entry;

    if (used == 0xFFFFFFFF)
        return 0;
    for (i = 0; used & (1U << i); i++)
        ;
    used |= 1U << i;
    entry = &D_800BD080->f33E4[i];
    D_800BD080->f33E0 = used;
    entry->f0 = a3;
    entry->f2 = a2;
    entry->f4 = a1;
    entry->f8 = a0;
    return entry;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800684D4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800685C0);

/* The initialized tables in .data supply these small commons at link time. */
u16 D_800BCDDC[4], D_800BCDE4[4], D_800BCDEC[4];
u16 D_800BCDF4[4], D_800BCDFC[4], D_800BCE04[4];

Unk800BD080_C8 *func_80068800(s32 arg0, void *arg1, void *arg2, s32 arg3, s32 flags)
{
    Unk800BD080_C8 *p;
    s32 a, b, c;

    p = func_800685C0(arg0, arg1, arg2, arg3);
    if (p == 0) {
        return 0;
    }
    if (~flags & 0x1000000) {
        p->f35 |= 8;
    }
    if (flags & 0x2000000) {
        p->f35 |= 0x20;
    } else {
        p->f35 |= 0x10;
    }
    if (flags & 0x4000000) {
        p->f0 |= 0x80;
    }
    if (flags & 0x8000000) {
        p->f0 |= 0x100;
    }
    p->f0 |= 8;
    p->f6 = 0;
    p->f7 = 0;
    a = flags & 0xFF;
    b = (flags >> 8) & 0xFF;
    c = (flags >> 16) & 0xFF;
    if (a == 2) {
        a = func_80083DFC(arg1, p->f74) >= 5000;
    }
    switch (a) {
    case 0:
        p->f5 = 0;
        p->f18 = D_800BCDEC[b];
        p->f7C = D_800BCDDC[c];
        p->f7E = D_800BCDE4[c];
        p->f80 = 0x50000;
        p->f84 = 0x1E00;
        p->f88 = 0xE00;
        break;
    case 1:
        p->f5 = a;
        p->f18 = D_800BCE04[b];
        p->f7C = D_800BCDF4[c];
        p->f7E = D_800BCDFC[c];
        p->f80 = 0x78000;
        p->f84 = 0x1400;
        p->f88 = 0x1400;
        break;
    }
    return p;
}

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

int func_80068C80(s32 arg0, void *arg1, void *arg2, s32 arg3)
{
    Unk800BD080_C8 *p;

    p = func_800685C0(arg0, arg1, arg2, arg3);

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

Unk800BD080_C8 *func_80068FA8(s32 arg0, void *arg1, void *arg2, s32 arg3)
{
    Unk800BD080_C8 *p = func_800685C0(arg0, arg1, arg2, arg3);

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
            func_80068E28(p->f6C, &a, &p->f38, p->f70);
            a.f12 -= 0x555;
            func_80068E28(p->f6C, &a, &p->f38, p->f70);
            a.f10 -= 0x2AA;
            func_80068E28(p->f6C, &a, &p->f38, p->f70);
            a.f12 += 0x555;
            func_80068E28(p->f6C, &a, &p->f38, p->f70);
        } else {
            a.f14 = 0;
            func_80068E28(p->f6C, &a, &p->f38, p->f70);
            a.f10 += 0x471;
            func_80068E28(p->f6C, &a, &p->f38, p->f70);
            a.f10 -= 0x8E3;
            a.f12 += 0x800;
            func_80068E28(p->f6C, &a, &p->f38, p->f70);
            a.f12 -= 0x1000;
            func_80068E28(p->f6C, &a, &p->f38, p->f70);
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

const SVECTOR D_800245C8[] = {
    {      0,       0,       0, 0},
    { 0x1000,       0,       0, 0},
    {-0x1000,       0,       0, 0},
    {      0,  0x1000,       0, 0},
    {      0, -0x1000,       0, 0},
    {      0,       0,  0x1000, 0},
    {      0,       0, -0x1000, 0},
};

typedef struct {
    s32 x, y, z, flags;
} CollisionTarget;

typedef struct {
    s32 reach, radiusSq;
} CollisionRadius;

typedef struct {
    Unk800BD080_C8 *slot;
    Unk800BCE4C *obj;
} CollisionPair;

/* The stores precede the count check. Pair 8 uses the first two words
 * of the result vector, which only becomes live in the second pass. */
typedef union {
    CollisionPair pairs[9];
    struct {
        CollisionPair pairs[8];
        VECTOR point;
    } result;
} CollisionWork;

int func_8009B4EC(VECTOR *, VECTOR *, Unk8009B4EC *, VECTOR *, u_long *);

#define SLOT_ABS(x) ((x) >= 0 ? (x) : -(x))

void func_8006A11C(void)
{
    CollisionRadius radii[64];
    CollisionWork work;
    VECTOR hit;
    u32 active;
    CollisionTarget *targets = (CollisionTarget *)0x1F800000;
    CollisionRadius *r = radii;
    Unk800BCE4C *obj;
    Unk800BD080_C8 *slot;
    WorldBounds *bounds;
    Unk800BCE54_244 *map;
    u16 *tiles;
    s32 i, j, count, pending = 0;
    s32 flags, radius, speed, mask, dx, dy, dz, reachSq;
    s32 x, y, z, vx, vy, vz;
    s32 side, surface, result, start, end, index, limit;
    s32 x0, z0, x1, z1;
    const SVECTOR *normal;

    active = D_800BD080->f1548;
    if (!active)
        return;
    count = 0;
    for (i = 0; i < 64; i++) {
        s32 px, py, pz, flags;
        Unk800BCE4C *obj = D_800BCE5C[i];
        flags = obj->f0;
        if ((flags & 0x4200) == 0x4200) {
            count++;
            radius = obj->f4A;
            px = obj->f8.vx;
            py = obj->f8.vy;
            pz = obj->f8.vz;
            px = px >> 12;
            py = py >> 12;
            pz = pz >> 12;
            targets->x = px;
            targets->y = py;
            targets->z = pz;
            targets->flags = flags;
            targets++;
            r->reach = radius * 3;
            r->radiusSq = radius * radius;
            r++;
        }
    }

    slot = D_800BD080->fC8;
    for (i = 0; i < 32; i++, slot++) {
        s32 x, y, z;
        if (~active & (1U << i))
            continue;
        vx = slot->f38;
        vy = slot->f3C;
        vz = slot->f40;
        j = (SLOT_ABS(vx) + SLOT_ABS(vy) + SLOT_ABS(vz)) >> 13;
        speed = j;
        targets = (CollisionTarget *)0x1F800000;
        r = radii;
        x = (slot->f1C + vx) >> 12;
        y = (slot->f20 + vy) >> 12;
        z = (slot->f24 + vz) >> 12;
        mask = slot->f6C & 0x1C0;
        reachSq = speed * speed / 9;
        for (j = 0; j < count; j++, targets++, r++) {
            Unk800BCE4C *obj;
            s32 extent;
            s32 accept = ~mask & 0x1C0;
            flags = targets->flags;
            if (!(flags & accept))
                continue;
            dx = targets->x - x;
            dy = targets->y - y;
            dz = targets->z - z;
            if (SLOT_ABS(dx) + SLOT_ABS(dy) + SLOT_ABS(dz) > r->reach + speed)
                continue;
            extent = r->radiusSq;
            if (dx * dx + dy * dy + dz * dz > extent + reachSq)
                continue;
            obj = D_800BCE5C[flags & 0x3F];
            if (!(flags & 0x1800)) {
                obj->f54 |= (u16)slot->f1A;
                obj->f50 = slot->f6C;
                slot->f1C = x << 12;
                slot->f20 = y << 12;
                slot->f24 = z << 12;
                slot->f8C = slot->f38;
                slot->f90 = slot->f3C;
                slot->f94 = slot->f40;
                slot->f38 = 0;
                slot->f3C = 0;
                slot->f40 = 0;
                slot->f0 |= 2;
                slot->f18 = 0;
                slot->f4 = 2;
                slot->f8 = 0;
                slot->fA = 0;
            } else {
                work.pairs[pending].slot = slot;
                work.pairs[pending].obj = obj;
                if (pending < 8)
                    pending++;
            }
        }
    }

    for (i = 0; i < pending; i++) {
        Unk800BD080_C8 *slot;
        obj = work.pairs[i].obj;
        slot = work.pairs[i].slot;
        if ((obj->f0 & 0x1020) == 0x1020 && (~obj->f5 & 2)) {
            result = func_8009B4EC((VECTOR *)&slot->f1C, (VECTOR *)&slot->f38,
                                   (Unk8009B4EC *)obj, &work.result.point, (u_long *)0x1F800000);
        } else {
            work.result.point.vx = slot->f1C;
            work.result.point.vy = slot->f20;
            work.result.point.vz = slot->f24;
            result = 0;
        }
        if (result <= 0x7FFFFFFE) {
            obj->f54 |= (u16)slot->f1A;
            obj->f50 = slot->f6C;
            slot->f1C = work.result.point.vx;
            slot->f20 = work.result.point.vy;
            slot->f24 = work.result.point.vz;
            slot->f8C = slot->f38;
            slot->f90 = slot->f3C;
            slot->f94 = slot->f40;
            slot->f38 = 0;
            slot->f3C = 0;
            slot->f40 = 0;
            slot->f18 = 0;
            slot->f8 = 0;
            slot->fA = 0;
            slot->f0 |= 2;
            slot->f4 = 2;
        }
    }

    bounds = &D_800BCE54->bounds;
    map = &D_800BCE54->f244;
    tiles = map->f4;
    slot = D_800BD080->fC8;
    for (i = 0; i < 32; i++, slot++) {
        s32 px, py, pz;
        side = 0;
        if (~active & (1U << i))
            continue;
        px = slot->f1C;
        py = slot->f20;
        pz = slot->f24;
        x = slot->f38 + px;
        y = slot->f3C + py;
        z = slot->f40 + pz;
        surface = 0;
        if (x < bounds->minX) {
            side = 1;
            surface = 4;
            x = bounds->minX;
        }
        if (x > bounds->maxX) {
            side = 2;
            surface = 4;
            x = bounds->maxX;
        }
        if (y < bounds->minY) {
            side = 3;
            surface = 3;
            y = bounds->minY;
        }
        if (y > bounds->maxY) {
            side = 4;
            surface = 1;
            y = bounds->maxY;
        }
        if (z < bounds->minZ) {
            side = 5;
            surface = 4;
            z = bounds->minZ;
        }
        if (z > bounds->maxZ) {
            side = 6;
            surface = 4;
            z = bounds->maxZ;
        }
        if (side) {
            slot->f0 |= 4;
            normal = &D_800245C8[side];
            slot->f18 = 0;
            slot->f1C = x;
            slot->f20 = y;
            slot->f24 = z;
            slot->normal.vx = normal->vx;
            slot->normal.vy = normal->vy;
            slot->normal.vz = normal->vz;
            D_800BD0C4 = surface;
            slot->surface = surface;
            slot->f8C = slot->f38;
            slot->f90 = slot->f3C;
            slot->f94 = slot->f40;
            slot->f38 = 0;
            slot->f3C = 0;
            slot->f40 = 0;
            slot->f4 = 2;
            slot->f8 = 0;
            slot->fA = 0;
            continue;
        }
        x0 = (px >> 23) + 0x80;
        z0 = (pz >> 23) + 0x80;
        x1 = (x >> 23) + 0x80;
        z1 = (z >> 23) + 0x80;
        if (x0 < 0) x0 &= 7;
        if (z0 < 0) z0 &= 7;
        if (x1 < 0) x1 &= 7;
        if (z1 < 0) z1 &= 7;
        if (x0 >= 256) x0 = (x0 & 7) + 248;
        if (z0 >= 256) z0 = (z0 & 7) + 248;
        if (x1 >= 256) x1 = (x1 & 7) + 248;
        if (z1 >= 256) z1 = (z1 & 7) + 248;
        start = x0 + (z0 << 8);
        end = x1 + (z1 << 8);
        work.result.point.vx = x;
        work.result.point.vy = y;
        work.result.point.vz = z;
        if (start == end) {
            TerrainCell *cell;
            s32 h1, h2;
            index = tiles[start] & 0x1FF;
            if (!index)
                continue;
            cell = map->f8[index];
            h1 = py >> 12;
            limit = cell->f16;
            h2 = y >> 12;
            if (h1 < limit && h2 < limit)
                continue;
            side = func_8009A5D0(&slot->f1C, (s32 *)&work.result.point, (s32 *)&hit, 0x1F800000);
        } else {
            side = func_8009A800((VECTOR *)&slot->f1C, &work.result.point, &hit, 0x1F800000);
        }
        if (side <= 0x7FFFFFFE) {
            slot->f0 |= 4;
            slot->f18 = 0;
            slot->f1C = hit.vx;
            slot->f20 = hit.vy;
            slot->f24 = hit.vz;
            slot->f8C = slot->f38;
            slot->f90 = slot->f3C;
            slot->f94 = slot->f40;
            slot->f38 = 0;
            slot->f3C = 0;
            slot->f40 = 0;
            slot->normal.vx = D_800BD0C0[0];
            slot->normal.vy = D_800BD0C0[1];
            slot->normal.vz = D_800BD0C0[2];
            slot->surface = D_800BD0C4;
            slot->f4 = 2;
            slot->f8 = 0;
            slot->fA = 0;
        }
    }
}

#undef SLOT_ABS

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

void func_8006ABB8(void)
{
    u32 active = D_800BD080->f1548;
    Unk800BD080_C8 *slot;
    s32 i;

    if (!active)
        return;
    slot = D_800BD080->fC8;
    for (i = 0; i < 32; i++, slot++) {
        if (~active & (1U << i))
            continue;
        slot->f1C += slot->f38;
        slot->f20 += slot->f3C;
        slot->f24 += slot->f40;
    }
}

/* The two byte tables Unk800BD080 has as padding. */
typedef struct {
    char pad0[0x48];
    u8 users[0x40];
    u8 owners[0x40];
} EffectCounts;
#define EFFECT_COUNTS ((EffectCounts *)D_800BD080)
void func_80030EF8(VECTOR *m, SVECTOR *r, VECTOR *v);
void func_80030F64(SVECTOR *rot, SVECTOR *delta);
void func_800829BC(void *a0, void *a1, int a2);
void func_8007E930(int a0, void *a1, int a2);
void func_8007E968(void *a0);
void func_8006A978(Unk8006A978 *arg0, s32 arg1);

/* One pass over the 32 entries of fC8 whose bit is set in f1548: apply the
 * pending flag bits, count f18 down, and when it runs out close the entry
 * and release its two counts. */
void func_8006AC34(void)
{
    Unk800BD080 *tbl = D_800BD080;
    u32 active = tbl->f1548;
    s32 i;
    u32 bit;
    u32 flags;
    s32 owner;
    Unk800BD080_C8 *e;

    if (active == 0) {
        return;
    }
    for (i = 0, e = tbl->fC8; i < 32; i++, e++) {
        if (~active & (bit = 1 << i)) {
            continue;
        }
        flags = e->f0;
        if (flags & 0x2000) {
            flags &= ~0x2000;
            e->f30 += e->f5C;
        }
        if (flags & 0x1000) {
            func_80030F64((SVECTOR *)&e->f2C, (SVECTOR *)&e->f58);
            flags &= ~0x1000;
        }
        if (flags & 0x4000) {
            func_80030EF8((VECTOR *)&e->f48, (SVECTOR *)&e->f2C, (VECTOR *)&e->f38);
            flags &= ~0x4000;
        }
        if (flags & 0x40) {
            func_800829BC(&e->f1C, &e->f38, 0);
        }
        if (flags & 0x80) {
            func_800829BC(&e->f1C, &e->f38, 1);
        }
        e->f0 = flags;
        if (--e->f18 >= 0) {
            if (e->f6C & 0x2000) {
                func_8007E930(i, (void *)(s32)*(s16 *)&e->f34, (s32)&e->f1C);
            }
            continue;
        }
        if (e->f0 & 0x10) {
            func_8006A978((Unk8006A978 *)e, e->f9C);
        }
        if (e->f0 & 0x20) {
            func_8006AAFC((char *)e);
        }
        if (e->f6C & 0x2000) {
            func_8007E968((void *)i);
        }
        active &= ~bit;
        EFFECT_COUNTS->users[e->f6C & 0x3F]--;
        owner = e->f70;
        if (owner != -1) {
            if (--EFFECT_COUNTS->owners[owner & 0x3F] == 0) {
                if (owner & 0x20) {
                    D_800BD080->f4 &= ~(1 << (owner & 0x1F));
                } else {
                    D_800BD080->f0 &= ~(1 << (owner & 0x1F));
                }
                if (~e->f0 & 2) {
                    Unk800BCE4C *obj = D_800BCE5C[owner & 0x3F];

                    if ((obj->f54 & 0x7FC0) == 0) {
                        obj->f54 |= 0x8000;
                        obj->f50 = e->f6C;
                    }
                }
            }
        }
    }
    D_800BD080->f1548 = active;
}

void func_8006AF20(void)
{
    func_8006A11C();
    func_8006ABB8();
    func_80069FC8();
    func_8006AC34();
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006AF58);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006B034);

/* Three angles without SVECTOR's padding word, as func_8006B110 keeps them. */
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} Angles3;

/* One queued particle launch: the pool slot, the kind (as func_8006C760
   takes it), a word kept in the particle, the object that fires and the
   velocity to add. Eight of them follow the count at +0x154C of the block
   D_800BD080 points to (padding in the shared struct). */
typedef struct {
    s16 slot;
    s16 kind;
    s32 f4;
    Unk80071770 *owner;
    VECTOR *velocity;
} ParticleRequest;

typedef struct {
    char pad0[0x154C];
    s32 count;
    ParticleRequest requests[8];
} ParticleQueue;

void func_8007E8C4(void *a, int b, int c, int d);

/* Launches every queued particle and empties the queue. Each one starts at
   its owner's position less one step of velocity; the velocity is the kind's
   muzzle speed along the owner's facing plus the queued velocity, with a
   random spread unless flag bit 16 is set and a downward bias unless bit 1
   is. A request whose kept word has bit 13 set is also reported through
   func_8007E8C4. */
void func_8006B110(void)
{
    VECTOR out0;
    VECTOR out1;
    MATRIX m;
    Angles3 sv0;
    Angles3 sv1;
    Unk80071770 pose;
    s32 i;
    Unk800BD080_15D0 *p;
    Unk80071770 *owner;
    s32 rx;
    s32 ry;
    s32 rz;
    ParticleRequest *req;
    s32 x;
    s32 y;
    s32 z;

    req = ((ParticleQueue *)D_800BD080)->requests;
    for (i = 0; i < ((ParticleQueue *)D_800BD080)->count; i++, req++) {
        owner = req->owner;
        p = &D_800BD080->f15D0[req->slot];
        *(s32 *)p->pad38 = req->f4;
        x = owner->f10.vx;
        y = owner->f10.vy;
        z = owner->f10.vz;
        sv0.vx = x;
        sv0.vy = y;
        sv0.vz = z;
        func_80030778((SVECTOR *)&sv0, &m);
        gte_SetRotMatrix(&m);
        switch (req->kind) {
        case 0:
            p->flags = 0x20410;
            p->life = 0x25;
            sv0.vx = 0;
            sv0.vy = 0;
            sv0.vz = 0x1580;
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0x800;
            break;
        case 1:
            p->flags = 0x20820;
            p->life = 0x18;
            sv0.vx = 0;
            sv0.vy = 0;
            sv0.vz = 0x19C0;
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0x990;
            break;
        case 2:
            p->flags = 0x41040;
            p->life = 0x3E;
            sv0.vx = 0;
            sv0.vy = 0;
            sv0.vz = 0x1020;
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0x4C0;
            break;
        case 3:
            p->flags = 0x82080;
            p->life = 0x23;
            sv0.vx = 0;
            sv0.vy = 0;
            sv0.vz = 0x1120;
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0;
            break;
        case 4:
            p->flags = 0x94103;
            p->life = 0x10;
            sv0.vx = 0;
            sv0.vy = 0;
            sv0.vz = 0x35C0;
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0;
            break;
        case 5:
            p->flags = 0x98202;
            p->life = 0x10;
            sv0.vx = 0;
            sv0.vy = 0;
            sv0.vz = 0x2B00;
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0x800;
            break;
        }
        gte_ldv0(&sv0);
        gte_rtv0();
        gte_stlvnl(&out0);
        gte_ldv0(&sv1);
        gte_rtv0();
        gte_stlvnl(&out1);
        rx = ry = rz = 0;
        if (~p->flags & 0x10000) {
            rx = (0x4000 - rand()) >> 1;
            ry = (0x4000 - rand()) >> 1;
            rz = (0x4000 - rand()) >> 1;
        }
        if (~p->flags & 2) {
            ry -= 0x3332;
        }
        p->velocity.vx = (out0.vx << 7) + req->velocity->vx + rx;
        p->velocity.vy = (out0.vy << 7) + req->velocity->vy + ry;
        p->velocity.vz = (out0.vz << 7) + req->velocity->vz + rz;
        x = owner->f0.vx - p->velocity.vx;
        y = owner->f0.vy - p->velocity.vy;
        z = owner->f0.vz - p->velocity.vz;
        p->start.vx = x;
        p->start.vy = y;
        p->start.vz = z;
        p->end.vx = x + (out1.vx << 8);
        p->end.vy = y + (out1.vy << 8);
        p->end.vz = z + (out1.vz << 8);
        if (*(s32 *)p->pad38 & 0x2000) {
            pose.f0.vx = p->start.vx;
            pose.f0.vy = p->start.vy;
            pose.f0.vz = p->start.vz;
            pose.f10.vx = owner->f10.vx;
            pose.f10.vy = owner->f10.vy;
            pose.f10.vz = owner->f10.vz;
            func_8007E8C4((void *)(s32)req->slot, (int)&pose, (int)&p->velocity, req->kind);
        }
    }
    ((ParticleQueue *)D_800BD080)->count = 0;
}

void func_800800E0(void *a0, int a1);
void func_800804B8(int x, int a1, int a2);
void func_8007E900(void *a0);

/* Advances the 128 shots of the pool at 0x15D0 by one frame, in five passes.
   1: lists the live targets (flags 0x4200 of the table at 0x800BCE5C) in the
      scratchpad as whole-unit positions, with a reach and its square per target.
   2: tests each shot's next position against every target of another side,
      first by taxicab distance and then by squared distance. A plain target
      takes the hit at once; one with flags 0x1800 is queued, up to 8.
   3: resolves the queue, with the exact segment test for a shaped target.
   4: clips each shot to the world box and to the ground of the cell or cells
      its step crosses.
   5: ages the shots, moves the survivors, applies gravity and drag, and frees
      the trail of each expired shot.
   The word at 0x38 of a shot (pad38 in Unk800BD080_15D0) holds its owner's
   flags; the side bits are 0x1C0 and 0x2000 marks a shot with a trail. */
typedef struct {
    s32 x, y, z;
    s32 flags;
} ShotTarget;

typedef struct {
    s32 reach;
    s32 reach2;
} ShotRange;

typedef struct {
    Unk800BD080_15D0 *shot;
    Unk800BCE4C *target;
} ShotPair;

#define SHOT_OWNER(s) (*(s32 *)(s)->pad38)
#define TARGETS ((ShotTarget *)0x1F800000)

void func_8006B504(void)
{
    ShotRange range[64];
    u8 dead[8];
    ShotPair pairs[8];
    VECTOR at;
    VECTOR hit;
    ShotTarget *tg;
    ShotRange *rg;
    u32 *wp;
    int count;
    int pending;
    int i;
    int j;
    int n;
    WorldBounds *box;
    Unk800BCE54_244 *grid;
    u16 *cells;

    tg = TARGETS;
    rg = range;
    pending = 0;
    count = 0;
    for (i = 0; i < 64; i++) {
        Unk800BCE4C *t = D_800BCE5C[i];
        int f = t->f0;
        int x, y, z, r;

        if ((f & 0x4200) == 0x4200) {
            count++;
            x = t->f8.vx;
            y = t->f8.vy;
            z = t->f8.vz;
            r = t->f4A;
            x >>= 12;
            y >>= 12;
            z >>= 12;
            tg->x = x;
            tg->y = y;
            tg->z = z;
            tg->flags = f;
            tg++;
            rg->reach = r * 3;
            rg->reach2 = r * r;
            rg++;
        }
    }
    wp = D_800BD080->f33D0;
    for (i = 0; i < 128; i += 32, wp++) {
        u32 mask = *wp;
        int bit;

        if (mask == 0) {
            continue;
        }
        for (bit = 0; bit < 32; bit++) {
            Unk800BD080_15D0 *s;
            int vx, vy, vz;
            int px, py, pz;
            int reach;
            int reach2;
            int own;

            if (!(mask & (1 << bit))) {
                continue;
            }
            s = &D_800BD080->f15D0[i + bit];
            vx = s->velocity.vx;
            vy = s->velocity.vy;
            vz = s->velocity.vz;
            j = (abs(vx) + abs(vy) + abs(vz)) >> 13;
            reach = j;
            px = (s->start.vx + vx) >> 12;
            py = (s->start.vy + vy) >> 12;
            pz = (s->start.vz + vz) >> 12;
            own = SHOT_OWNER(s) & 0x1C0;
            reach2 = j * j / 9;
            tg = TARGETS;
            rg = range;
            for (j = 0; j < count; j++, tg++, rg++) {
                Unk800BCE4C *t;
                int side = ~own & 0x1C0;
                int f = tg->flags;
                int dx, dy, dz;

                if (!(f & side)) {
                    continue;
                }
                dx = tg->x - px;
                dy = tg->y - py;
                dz = tg->z - pz;
                if (abs(dx) + abs(dy) + abs(dz) > rg->reach + reach) {
                    continue;
                }
                if (rg->reach2 + reach2 < dx * dx + dy * dy + dz * dz) {
                    continue;
                }
                t = D_800BCE5C[f & 0x3F];
                if (!(f & 0x1800)) {
                    int sf = s->flags;
                    int id;
                    int loud;
                    int kind;

                    if (sf & 0x400) {
                        t->f54 |= 1;
                    } else if (sf & 0x800) {
                        t->f54 |= 2;
                    } else if (sf & 0x1000) {
                        t->f54 |= 4;
                    } else if (sf & 0x2000) {
                        t->f54 |= 8;
                    } else if (sf & 0x4000) {
                        t->f54 |= 0x10;
                    } else if (sf & 0x8000) {
                        t->f54 |= 0x20;
                    }
                    id = 0x1E;
                    t->f50 = SHOT_OWNER(s);
                    loud = 2;
                    s->start.vx = px << 12;
                    s->start.vy = py << 12;
                    s->start.vz = pz << 12;
                    s->life = 0;
                    if (j == 0) {
                        if (s->flags & 0xC0000) {
                            id = 0x2A;
                        } else {
                            id = 0x1F;
                        }
                    } else if (s->flags & 0x40000) {
                        id = 0x28;
                    } else if (s->flags & 0x80000) {
                        id = 0x29;
                        loud = 1;
                    }
                    func_8002F460(id, &s->start, loud);
                    sf = s->flags;
                    kind = 0;
                    if (sf & 0x20) {
                        kind = 1;
                    } else if (sf & 0x40) {
                        kind = 2;
                    } else if (sf & 0x80) {
                        kind = 3;
                    } else if (sf & 0x100) {
                        kind = 4;
                    } else if (sf & 0x200) {
                        kind = 5;
                    }
                    func_800800E0(&s->start, kind);
                } else {
                    pairs[pending].shot = s;
                    pairs[pending].target = t;
                    if (pending < 8) {
                        pending++;
                    }
                }
            }
        }
    }
    for (i = 0; i < pending; i++) {
        Unk800BCE4C *t = pairs[i].target;
        Unk800BD080_15D0 *s = pairs[i].shot;
        int f;
        int kind;
        int id;
        int loud;
        int r;

        if ((t->f0 & 0x1020) == 0x1020 && (~t->f5 & 2)) {
            r = func_8009B4EC(&s->start, &s->velocity, (Unk8009B4EC *)t, &at, (u_long *)0x1F800000);
        } else {
            at.vx = s->start.vx;
            at.vy = s->start.vy;
            at.vz = s->start.vz;
            r = 0;
        }
        if (r > 0x7FFFFFFE) {
            continue;
        }
        f = s->flags;
        if (f & 0x400) {
            t->f54 |= 1;
        } else if (f & 0x800) {
            t->f54 |= 2;
        } else if (f & 0x1000) {
            t->f54 |= 4;
        }
        id = 0x1E;
        t->f50 = SHOT_OWNER(s);
        loud = 2;
        s->life = 0;
        f = s->flags;
        if (f & 0x20000) {
            if ((D_800BD0C4 & 0xF) == 1) {
                id = 0x23;
            }
        } else if (f & 0x40000) {
            id = 0x28;
            if ((D_800BD0C4 & 0xF) == 1) {
                id = 0x23;
            }
        } else if (f & 0x80000) {
            id = 0x29;
            loud = 1;
        }
        func_8002F460(id, &at, loud);
        f = s->flags;
        kind = 0;
        if (f & 0x20) {
            kind = 1;
        } else if (f & 0x40) {
            kind = 2;
        } else if (f & 0x80) {
            kind = 3;
        } else if (f & 0x100) {
            kind = 4;
        } else if (f & 0x200) {
            kind = 5;
        }
        func_800804B8((int)&at, D_800BD0C4, kind);
    }
    box = &D_800BCE54->bounds;
    grid = &D_800BCE54->f244;
    wp = D_800BD080->f33D0;
    cells = grid->f4;
    for (i = 0; i < 128; i += 32, wp++) {
        u32 mask = *wp;
        int bit;

        if (mask == 0) {
            continue;
        }
        for (bit = 0; bit < 32; bit++) {
            Unk800BD080_15D0 *s;
            int id;
            int loud;
            int edge;
            int ox, oy, oz;
            int nx, ny, nz;
            int f;
            int kind;

            if (!(mask & (1 << bit))) {
                continue;
            }
            s = &D_800BD080->f15D0[i + bit];
            ox = s->start.vx;
            oy = s->start.vy;
            oz = s->start.vz;
            nx = s->velocity.vx + ox;
            ny = s->velocity.vy + oy;
            nz = s->velocity.vz + oz;
            edge = 0;
            if (nx < box->minX) {
                edge = 4;
                nx = box->minX;
            }
            if (box->maxX < nx) {
                edge = 4;
                nx = box->maxX;
            }
            if (ny < box->minY) {
                edge = 3;
                ny = box->minY;
            }
            if (box->maxY < ny) {
                edge = 1;
                ny = box->maxY;
            }
            if (nz < box->minZ) {
                edge = 4;
                nz = box->minZ;
            }
            if (box->maxZ < nz) {
                edge = 4;
                nz = box->maxZ;
            }
            if (edge != 0) {
                id = 0x1E;
                s->life = 0;
                hit.vx = nx;
                hit.vy = ny;
                hit.vz = nz;
                f = s->flags;
                D_800BD0C4 = edge;
                loud = 2;
                if (f & 0x20000) {
                    if ((D_800BD0C4 & 0xF) == 1) {
                        id = 0x23;
                    }
                } else if (f & 0x40000) {
                    id = 0x28;
                } else if (f & 0x80000) {
                    id = 0x29;
                    loud = 1;
                }
                func_8002F460(id, &hit, loud);
                f = s->flags;
                kind = 0;
                if (f & 0x20) {
                    kind = 1;
                } else if (f & 0x40) {
                    kind = 2;
                } else if (f & 0x80) {
                    kind = 3;
                } else if (f & 0x100) {
                    kind = 4;
                } else if (f & 0x200) {
                    kind = 5;
                }
                func_800804B8((int)&hit, D_800BD0C4, kind);
            } else {
                int cx0, cz0, cx1, cz1;
                int cell0, cell1;

                cx0 = (ox >> 23) + 0x80;
                cz0 = (oz >> 23) + 0x80;
                cx1 = (nx >> 23) + 0x80;
                cz1 = (nz >> 23) + 0x80;
                if (cx0 < 0) {
                    cx0 &= 7;
                }
                if (cz0 < 0) {
                    cz0 &= 7;
                }
                if (cx1 < 0) {
                    cx1 &= 7;
                }
                if (cz1 < 0) {
                    cz1 &= 7;
                }
                if (cx0 >= 0x100) {
                    cx0 = (cx0 & 7) + 0xF8;
                }
                if (cz0 >= 0x100) {
                    cz0 = (cz0 & 7) + 0xF8;
                }
                if (cx1 >= 0x100) {
                    cx1 = (cx1 & 7) + 0xF8;
                }
                if (cz1 >= 0x100) {
                    cz1 = (cz1 & 7) + 0xF8;
                }
                cell0 = cx0 + (cz0 << 8);
                cell1 = cx1 + (cz1 << 8);
                at.vx = nx;
                at.vy = ny;
                at.vz = nz;
                if (cell0 == cell1) {
                    int n = cells[cell0] & 0x1FF;
                    TerrainCell *cell;
                    int y0, y1;

                    if (n == 0) {
                        continue;
                    }
                    cell = grid->f8[n];
                    y0 = oy >> 12;
                    y1 = ny >> 12;
                    if (y0 < cell->f16 && y1 < cell->f16) {
                        continue;
                    }
                    edge = func_8009A5D0((s32 *)&s->start, (s32 *)&at, (s32 *)&hit, 0x1F800000);
                } else {
                    edge = func_8009A800(&s->start, &at, &hit, 0x1F800000);
                }
                if (edge > 0x7FFFFFFE) {
                    continue;
                }
                loud = 2;
                id = 0x1E;
                f = s->flags;
                s->life = 0;
                if (f & 0x20000) {
                    if ((D_800BD0C4 & 0xF) == 1) {
                        id = 0x23;
                    }
                } else if (f & 0x40000) {
                    id = 0x28;
                    if ((D_800BD0C4 & 0xF) == 1) {
                        id = 0x23;
                    }
                } else if (f & 0x80000) {
                    id = 0x29;
                    loud = 1;
                }
                func_8002F460(id, &hit, loud);
                f = s->flags;
                kind = 0;
                if (f & 0x20) {
                    kind = 1;
                } else if (f & 0x40) {
                    kind = 2;
                } else if (f & 0x80) {
                    kind = 3;
                } else if (f & 0x100) {
                    kind = 4;
                } else if (f & 0x200) {
                    kind = 5;
                }
                func_800804B8((int)&hit, D_800BD0C4, kind);
            }
        }
    }
    wp = D_800BD080->f33D0;
    gte_lddp(0xFA0);
    n = 0;
    for (i = 0; i < 128; i += 32, wp++) {
        u32 mask = *wp;
        int bit;

        if (mask == 0) {
            continue;
        }
        for (bit = 0; bit < 32; bit++) {
            Unk800BD080_15D0 *s;
            int b = 1 << bit;
            int k;
            int f;
            int vx, vy, vz;

            if (!(mask & b)) {
                continue;
            }
            k = i + bit;
            s = &D_800BD080->f15D0[k];
            if (--s->life < 0) {
                mask &= ~b;
                dead[n] = k;
                n++;
                continue;
            }
            vx = s->velocity.vx;
            vy = s->velocity.vy;
            vz = s->velocity.vz;
            s->start.vx += vx;
            s->start.vy += vy;
            s->start.vz += vz;
            s->end.vx += vx;
            s->end.vy += vy;
            s->end.vz += vz;
            f = ~s->flags;
            if (f & 2) {
                vy += 0x444;
            }
            vx >>= 6;
            vy >>= 6;
            vz >>= 6;
            if (f & 1) {
                gte_mtc2(vx, 9);
                gte_mtc2(vy, 10);
                gte_mtc2(vz, 11);
                gte_gpf12();
                gte_stMAC123(vx, vy, vz);
            }
            s->velocity.vx = vx << 6;
            s->velocity.vy = vy << 6;
            s->velocity.vz = vz << 6;
        }
        *wp = mask;
    }
    for (i = 0; i < n; i++) {
        int k = dead[i];

        if (SHOT_OWNER(&D_800BD080->f15D0[k]) & 0x2000) {
            func_8007E900((void *)k);
        }
    }
}

#undef SHOT_OWNER
#undef TARGETS

/* Projects every live particle of the pool into one of six line lists, picked
   by the particle's flag bits 4 to 8 (else the sixth); each list ends with a
   state of -1. Both ends are taken relative to the camera in 1/4096 units and
   must fit 16 bits; near particles are scaled up by 2 or 4 before the
   projection and the depths scaled back down. A depth outside 1..0x77F7
   zeroes the state, which is otherwise the remaining lifetime. */
#define ABS(v) ((v) >= 0 ? (v) : -(v))

void func_8006C20C(Unk80090A74 *a, Unk80090A74 *b, Unk80090A74 *c,
                   Unk80090A74 *d, Unk80090A74 *e, Unk80090A74 *f)
{
    int i;
    int j;
    int range;
    int cx;
    int cy;
    int cz;
    u32 *bits;
    u32 mask;
    Unk800BD080_15D0 *p;
    Unk80090A74 *q;
    int x;
    int y;
    int z;
    int sum;
    int scale;
    int state;
    int depth;
    int screen;
    int dummy;
    VECTOR *camera;

    camera = (VECTOR *)&D_800BCE54->f28->f4;
    cx = camera->vx;
    cy = camera->vy;
    cz = camera->vz;
    range = D_800BCE54->f28->f24 << 2;
    range += D_800BCE54->f28->f24 << 3;
    bits = D_800BD080->f33D0;
    for (i = 0; i < 128; i += 32, bits++) {
        mask = *bits;
        if (mask == 0) {
            continue;
        }
        for (j = 0; j < 32; j++) {
            if (!(mask & (1 << j))) {
                continue;
            }
            p = &D_800BD080->f15D0[i + j];
            x = (p->start.vx - cx) >> 12;
            y = (p->start.vy - cy) >> 12;
            z = (p->start.vz - cz) >> 12;
            if (ABS(x) > 0x7FFF || ABS(y) > 0x7FFF || ABS(z) > 0x7FFF) {
                continue;
            }
            sum = ABS(x) + ABS(y) + ABS(z);
            if (sum > range) {
                scale = 0;
            } else if (sum > (range >> 1)) {
                scale = 1;
            } else {
                scale = 2;
            }
            x <<= scale;
            y <<= scale;
            z <<= scale;
            gte_mtc2((x & 0xFFFF) | (y << 16), 0);
            gte_mtc2(z, 1);
            x = (p->end.vx - cx) >> 12;
            y = (p->end.vy - cy) >> 12;
            z = (p->end.vz - cz) >> 12;
            if (ABS(x) > 0x7FFF || ABS(y) > 0x7FFF || ABS(z) > 0x7FFF) {
                continue;
            }
            x <<= scale;
            y <<= scale;
            z <<= scale;
            gte_mtc2((x & 0xFFFF) | (y << 16), 2);
            gte_mtc2(z, 3);
            gte_rtpt();
            /* one variable: the flag word picks the list, then it holds the
               lifetime that becomes the line's state */
            state = p->flags;
            if (state & 0x10) {
                q = a++;
            } else if (state & 0x20) {
                q = b++;
            } else if (state & 0x40) {
                q = c++;
            } else if (state & 0x80) {
                q = d++;
            } else if (state & 0x100) {
                q = e++;
            } else {
                q = f++;
            }
            state = p->life;
            gte_mfc2_n(depth, 17);
            if (depth <= 0 || depth >= 0x77F8) {
                state = 0;
            }
            depth >>= scale;
            gte_mfc2_n(screen, 12);
            q->f0 = screen;
            q->f8 = depth;
            gte_mfc2(dummy, 12);
            gte_mfc2_n(depth, 18);
            if (depth <= 0 || depth >= 0x77F8) {
                state = 0;
            }
            depth >>= scale;
            gte_mfc2_n(screen, 13);
            q->f4 = screen;
            q->fA = depth;
            q->fC = state;
        }
    }
    a->fC = -1;
    b->fC = -1;
    c->fC = -1;
    d->fC = -1;
    e->fC = -1;
    f->fC = -1;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006C530);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006C588);

void func_8006C5B4(void)
{
    func_8006B110();
    func_8006B504();
    func_8006AF20();
    func_800684D4();
}

u_long *func_8006C5EC(u_long *ot, u_long *prim)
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
    return func_80091370(buf6, ot, (POLY_FT4 *)r);
}

void func_8006C6B8(int index, int flags, Unk80071770 *pose)
{
    Unk800BD080_C8 *slot = D_800BD080->fC8;

    slot += index;

    D_800BD080->f1548 |= 1U << index;
    slot->f34 = flags;
    slot->f35 = flags >> 8;
    slot->f1C = pose->f0.vx;
    slot->f20 = pose->f0.vy;
    slot->f24 = pose->f0.vz;
    slot->f2C = pose->f10.vx;
    slot->f2E = pose->f10.vy;
    slot->f30 = pose->f10.vz;
}

void func_8006C740(int index)
{
    D_800BD080->f1548 &= ~(1U << index);
}

/* Starts particle `slot` of the pool func_8006C9B8 steps: marks it live, sets
   its flags and lifetime by kind, puts both ends at pos (the second pushed
   out along the facing that follows pos, by a length that depends on the
   kind) and stores the velocity. An unknown kind leaves the offset vector
   unset, as retail does. */
void func_8006C760(int slot, VECTOR *pos, VECTOR *velocity, int kind)
{
    MATRIX m;
    VECTOR out;
    SVECTOR sv;
    Unk800BD080_15D0 *e;
    u32 *mask;

    mask = D_800BD080->f33D0;
    mask += slot >> 5;
    *mask |= 1 << (slot & 0x1F);
    func_80030778((SVECTOR *)((char *)pos + 0x10), &m);
    gte_SetRotMatrix(&m);
    e = &D_800BD080->f15D0[slot];
    switch (kind) {
    case 0:
        e->flags = 0x20410;
        e->life = 0x25;
        sv.vx = 0;
        sv.vy = 0;
        sv.vz = 0x800;
        break;
    case 1:
        e->flags = 0x20820;
        e->life = 0x18;
        sv.vx = 0;
        sv.vy = 0;
        sv.vz = 0x990;
        break;
    case 2:
        e->flags = 0x41040;
        e->life = 0x3E;
        sv.vx = 0;
        sv.vy = 0;
        sv.vz = 0x4C0;
        break;
    case 3:
        e->flags = 0x82080;
        e->life = 0x23;
        sv.vx = 0;
        sv.vy = 0;
        sv.vz = 0;
        break;
    case 4:
        e->flags = 0x94103;
        e->life = 0x10;
        sv.vx = 0;
        sv.vy = 0;
        sv.vz = 0;
        break;
    case 5:
        e->flags = 0x98202;
        e->life = 0x10;
        sv.vx = 0;
        sv.vy = 0;
        sv.vz = 0x800;
        break;
    }
    gte_ldv0(&sv);
    gte_rtv0();
    gte_stlvnl(&out);
    e->start.vx = pos->vx;
    e->start.vy = pos->vy;
    e->start.vz = pos->vz;
    e->end.vx = e->start.vx + (out.vx << 8);
    e->end.vy = e->start.vy + (out.vy << 8);
    e->end.vz = e->start.vz + (out.vz << 8);
    e->velocity.vx = velocity->vx;
    e->velocity.vy = velocity->vy;
    e->velocity.vz = velocity->vz;
}

void func_8006C99C(int a0)
{
    Unk800BD080_15D0 *entry = &D_800BD080->f15D0[a0];

    entry->life = 0;
}

/* Steps the 128 particles of the pool at +0x15D0 (60 bytes each, live ones
   marked in the four mask words at +0x33D0): counts the lifetime down and
   clears the bit when it runs out, adds the velocity to the two positions,
   then, by the complement of the flag word, adds gravity (bit 1) and scales
   the velocity by 4000/4096 through GPF (bit 0). */
void func_8006C9B8(void)
{
    u32 *mask;
    int i;
    int j;
    u32 m;

    mask = (u32 *)((char *)D_800BD080 + 0x33D0);
    gte_mtc2(4000, 8);
    for (i = 0; i < 0x80; i += 0x20, mask++) {
        m = *mask;
        if (m == 0) {
            continue;
        }
        for (j = 0; j < 0x20; j++) {
            int bit;
            int *p;
            int flags;
            int vx;
            int vy;
            int vz;

            bit = 1 << j;
            if (!(m & bit)) {
                continue;
            }
            p = (int *)((char *)D_800BD080 + 0x15D0 + (i + j) * 60);
            if (--p[1] < 0) {
                m &= ~bit;
                continue;
            }
            vx = p[10];
            vy = p[11];
            vz = p[12];
            p[2] += vx;
            p[3] += vy;
            p[4] += vz;
            p[6] += vx;
            p[7] += vy;
            p[8] += vz;
            flags = ~p[0];
            if (flags & 2) {
                vy += 0x444;
            }
            vx >>= 6;
            vy >>= 6;
            vz >>= 6;
            if (flags & 1) {
                gte_mtc2(vx, 9);
                gte_mtc2(vy, 10);
                gte_mtc2(vz, 11);
                gte_gpf12();
                gte_mfc2(vx, 25);
                gte_mfc2(vy, 26);
                gte_mfc2(vz, 27);
            }
            p[10] = vx << 6;
            p[11] = vy << 6;
            p[12] = vz << 6;
        }
        *mask = m;
    }
}

void func_8006CB10(void)
{
    func_8006C9B8();
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006CB30);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006CB44);
