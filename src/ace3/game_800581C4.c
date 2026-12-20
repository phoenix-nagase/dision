#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

Unk800BD050 *D_800BD050;
Unk800BCDA0 *D_800BCDA0;
Unk800BD098 *D_800BD098;
Unk800BCE50 *D_800BCE50;
extern Unk80071770 D_800C7BC8;
extern Unk800C6D60 D_800C6D60;
AxisState *D_800BD088;
AxisOutput *D_800BD08C;
AxisFilter *D_800BD090;
Unk800BD094 *D_800BD094;
extern Unk80071770 *D_800BD0A0;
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

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800581C4);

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

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800592E0);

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

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80059BD8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_80059E1C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005A034);

extern u8 D_800C78F0[4][38];
extern s32 D_800C7990[4];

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
                D_800C78F0[side][i] = range * rand() / 32767;
                D_800C7990[side] = rand() * 4 / 32767;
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
                jitter = D_800C78F0[side][i];
                widths[side][i] = phase * (shape.samples[D_800C7990[side]][i] + jitter) / midpoint + 16;
            } else {
                jitter = D_800C78F0[side][i];
                widths[side][i] = shape.samples[D_800C7990[side]][i] + jitter + 16
                    - (phase - midpoint) * (shape.samples[D_800C7990[side]][i] + jitter) / midpoint;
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

extern Unk800B3B94 D_800B3B94[];
extern const s16 D_800104AC[];
extern Unk80071770 D_800C79B0;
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
        x = radius * D_800104AC[angle & 0x3FFF];
        z = radius * D_800104AC[(angle & 0x3FFF) + 0x1000];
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
            D_800C79B0 = pose;
        } else {
            pose = D_800C79B0;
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
        func_8004CEB0(id);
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
        func_8004CEB0(10);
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

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8005EB20);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_800581C4", D_8002456C);

extern char D_8002456C[];
extern char D_800BCDCC[];
extern int printf(const char *fmt, ...);
extern void func_8005EB20(unsigned short *dst, unsigned short *src, int len, int a, int b);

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
        y = -D_800104AC[angles->vx & 0x3FFF] >> 4;
        v[0].vy = v[1].vy = v[2].vy = y;
        z = D_800104AC[(angles->vx & 0x3FFF) + 0x1000] >> 4;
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
    v[0].vy = -D_800104AC[angles->vx & 0x3FFF] >> 4;
    v[0].vz = D_800104AC[(angles->vx & 0x3FFF) + 0x1000] >> 4;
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
        x0 = D_800104AC[(angle - 192) & 0x3FFF] >> 3;
        x1 = D_800104AC[angle & 0x3FFF] >> 3;
        z0 = D_800104AC[((angle - 192) & 0x3FFF) + 0x1000] >> 3;
        x2 = D_800104AC[(angle + 192) & 0x3FFF] >> 3;
        y = ((D_800104AC[-ctx->angles->vx & 0x3FFF] >> 2) * 3) >> 2;
        z1 = D_800104AC[(angle & 0x3FFF) + 0x1000] >> 3;
        z2 = D_800104AC[((angle + 192) & 0x3FFF) + 0x1000] >> 3;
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
        x0 = D_800104AC[(angle - 128) & 0x3FFF] >> 3;
        x1 = D_800104AC[(angle + 128) & 0x3FFF] >> 3;
        z0 = D_800104AC[((angle - 128) & 0x3FFF) + 0x1000] >> 3;
        y = ((D_800104AC[-ctx->angles->vx & 0x3FFF] >> 2) * 3) >> 2;
        top = y - 196;
        z1 = D_800104AC[((angle + 128) & 0x3FFF) + 0x1000] >> 3;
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

extern Unk800C67A0 *D_800C67A0[];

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
    angle = func_80030D54(scratch.view.local.vx, scratch.view.local.vy);
    elevation = func_80030D54(SquareRoot0(scratch.view.local.vx * scratch.view.local.vx +
                                        scratch.view.local.vy * scratch.view.local.vy),
                              scratch.view.local.vz);
    height = D_800104AC[(elevation >> 1) & 0x3FFF] >> 9;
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
    sine = D_800104AC[angle & 0x3FFF];
    cosine = D_800104AC[(angle & 0x3FFF) + 0x1000];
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

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800662B4);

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

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006B504);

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

const SVECTOR D_80024630[] = {
    {      0,       0,       0, 0},
    { 0x1000,       0,       0, 0},
    {-0x1000,       0,       0, 0},
    {      0,  0x1000,       0, 0},
    {      0, -0x1000,       0, 0},
    {      0,       0,  0x1000, 0},
    {      0,       0, -0x1000, 0},
};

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

void func_8006CCE0(void)
{
    AxisState *state;
    AxisFilter *filter;

    state = func_80027410(sizeof(AxisState));
    D_800BD088 = state;
    state->x = 0;
    state->y = 0;
    state->z = 0;
    state->throttle = 0;

    filter = func_80027410(sizeof(AxisFilter));
    D_800BD090 = filter;
    filter->z = 0;
    filter->x = 0;
    filter->y = 0;
    filter->throttle = 0;
    filter->brake = 0;
    filter->fA = 0;
    filter->fC = 0;

    D_800BD08C = func_80027410(sizeof(AxisOutput));
    D_800BD094 = func_80027410(0x70);
    D_800BD098 = func_80027410(0x3C);
    D_800BD0A0 = func_80027410(0x38);
}

extern char *D_800B3AC8[];

char *func_8006CD6C(int a0)
{
    int i;
    switch (a0) {
    case 1: case 12: i = 3; break;
    case 2: case 13: i = 4; break;
    case 3: i = 7; break;
    case 4: i = 8; break;
    case 5: i = 9; break;
    case 6: i = 10; break;
    case 7: i = 11; break;
    case 8: case 28: i = 0x13; break;
    case 9: i = 12; break;
    case 10: i = 1; break;
    case 11: i = 2; break;
    case 14: case 18: i = 5; break;
    case 15: case 19: i = 6; break;
    case 16: i = 0xD; break;
    case 17: case 29: i = 0x12; break;
    case 20: i = 0xF; break;
    case 21: i = 0x10; break;
    case 22: case 30: i = 0x14; break;
    case 23: i = 0xE; break;
    case 24: i = 0x11; break;
    case 25: i = 0x16; break;
    case 26: i = 0x15; break;
    case 27: i = 0x17; break;
    default: i = 0; break;
    }
    return D_800B3AC8[i];
}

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

#define AXIS_ABS(v) ((v) >= 0 ? (v) : -(v))

static inline void smooth_axes(AxisState *p, AxisFilter *f, s32 x, s32 y, s32 z, s32 throttle)
{
    s32 stepX, stepY, stepZ, brake;

    stepZ = (AXIS_ABS(f->z - z) >> 2) + 2;
    stepX = (AXIS_ABS(f->x - x) >> 2) + 2;
    stepY = (AXIS_ABS(f->y - y) >> 2) + 2;
    if (f->z > z)
        f->z -= stepZ;
    if (f->z < z)
        f->z += stepZ;
    if (f->x > x)
        f->x -= stepX;
    if (f->x < x)
        f->x += stepX;
    if (f->y > y)
        f->y -= stepY;
    if (f->y < y)
        f->y += stepY;
    if (AXIS_ABS(f->z - z) < stepZ)
        f->z = z;
    if (AXIS_ABS(f->x - x) < stepX)
        f->x = x;
    if (AXIS_ABS(f->y - y) < stepY)
        f->y = y;

    brake = 0;
    if (throttle < -0x800)
        brake = -(throttle + 0x800) << 1;
    if (f->brake < brake)
        f->brake += 0x80;
    if (f->brake > brake)
        f->brake -= 0x80;
    f->throttle = (p->throttle + 0x1000) >> 1;
}

static inline void clamp_axes(AxisState *p, s32 maxX, s32 maxY, s32 maxZ)
{
    if (p->x < -maxX)
        p->x = -maxX;
    if (p->x > maxX)
        p->x = maxX;
    if (p->y < -maxY)
        p->y = -maxY;
    if (p->y > maxY)
        p->y = maxY;
    if (p->z < -maxZ)
        p->z = -maxZ;
    if (p->z > maxZ)
        p->z = maxZ;
    if (p->throttle < -0x1000)
        p->throttle = -0x1000;
    if (p->throttle > 0x1000)
        p->throttle = 0x1000;
}

void func_8006D0DC(AxisInput *in, AxisState *p, AxisOutput *out, AxisFilter *f)
{
    s32 x, y, z, throttle;
    s32 maxX, maxY, maxZ;
    u32 buttons;
    s32 scaled;

    maxZ = 0x1000;
    maxY = 0x1000;
    maxX = 0x1000;
    throttle = 0;
    z = 0;
    y = 0;
    x = 0;
    buttons = in->buttons;
    if (in->analog & 1) {
        x += in->axis[0];
        maxX = AXIS_ABS(x);
    } else {
        if (buttons & 0x800000)
            x += maxX;
        if (buttons & 0x1000000)
            x -= maxX;
    }
    if (in->analog & 4) {
        y += in->axis[2];
        maxY = AXIS_ABS(y);
    } else {
        if (buttons & 0x20000000)
            y -= maxY;
        if (buttons & 0x40000000)
            y += maxY;
    }
    if (in->analog & 2) {
        z += in->axis[1];
        maxZ = AXIS_ABS(z);
    } else {
        if (buttons & 0x2000000)
            z -= maxZ;
        if (buttons & 0x4000000)
            z += maxZ;
    }
    if (in->analog & 8) {
        throttle += in->axis[3];
    } else {
        if (buttons & 0x8000000)
            throttle += 0x1000;
        if (buttons & 0x10000000)
            throttle -= 0x1000;
    }

    /* Decay an axis only when the requested magnitude has dropped. */
    if (AXIS_ABS(x) < AXIS_ABS(p->x)) {
        scaled = (p->x * 128) / 200;
        p->x = scaled;
    }
    if (AXIS_ABS(y) < AXIS_ABS(p->y)) {
        scaled = (p->y * 128) / 200;
        p->y = scaled;
    }
    if (AXIS_ABS(z) < AXIS_ABS(p->z)) {
        scaled = (p->z * 128) / 200;
        p->z = scaled;
    }
    if (AXIS_ABS(throttle) < AXIS_ABS(p->throttle)) {
        scaled = (p->throttle * 128) / 140;
        p->throttle = scaled;
    }

    smooth_axes(p, f, x, y, z, throttle);

    p->x += x >> 3;
    p->y += y >> 2;
    p->z += z >> 5;
    p->throttle += throttle >> 5;
    clamp_axes(p, maxX, maxY, maxZ);

    out->x = p->x;
    out->y = p->y;
    out->z = p->z;
    out->throttle = p->throttle;
}

void func_8007407C(Unk800BCE4C *player);

void func_8006D678(AxisInput *in, AxisState *p, AxisOutput *out, AxisFilter *f)
{
    s32 x, y, z, throttle;
    s32 maxX, maxY, maxZ;
    u32 buttons;
    s32 scaled;
    Unk800BCE4C *player = D_800BCE5C[0];

    if (in->buttons < 0 && (D_800BCE60->f4 || AXIS_ABS(player->f18.vz) >= 0x223)) {
        if (D_800BD094->f4 == 0x1000000)
            func_80073B18(player, p, out, f, 0);
        else
            func_8007407C(player);
        return;
    }
    maxZ = 0x1000;
    maxY = 0x1000;
    maxX = 0x1000;
    throttle = 0;
    z = 0;
    y = 0;
    x = 0;
    buttons = in->buttons;
    if (in->analog & 1) {
        x += in->axis[0];
        maxX = AXIS_ABS(x);
    } else {
        if (buttons & 0x800000)
            x += maxX;
        if (buttons & 0x1000000)
            x -= maxX;
    }
    if (in->analog & 4) {
        y += in->axis[2];
        maxY = AXIS_ABS(y);
    } else {
        if (buttons & 0x20000000)
            y -= maxY;
        if (buttons & 0x40000000)
            y += maxY;
    }
    if (in->analog & 2) {
        z += in->axis[1];
        maxZ = AXIS_ABS(z);
    } else {
        if (buttons & 0x2000000)
            z -= maxZ;
        if (buttons & 0x4000000)
            z += maxZ;
    }
    if (in->analog & 8) {
        throttle += in->axis[3];
    } else {
        if (buttons & 0x8000000)
            throttle += 0x1000;
        if (buttons & 0x10000000)
            throttle -= 0x1000;
    }

    /* Decay an axis only when the requested magnitude has dropped. */
    if (AXIS_ABS(x) < AXIS_ABS(p->x)) {
        scaled = (p->x * 128) / 220;
        p->x = scaled;
    }
    if (AXIS_ABS(y) < AXIS_ABS(p->y)) {
        scaled = (p->y * 128) / 220;
        p->y = scaled;
    }
    if (AXIS_ABS(z) < AXIS_ABS(p->z)) {
        scaled = (p->z * 128) / 220;
        p->z = scaled;
    }
    if (AXIS_ABS(throttle) < AXIS_ABS(p->throttle)) {
        scaled = (p->throttle * 128) / 140;
        p->throttle = scaled;
    }

    smooth_axes(p, f, x, y, z, throttle);

    p->x += x >> 5;
    p->y += y >> 5;
    p->z += z >> 5;
    p->throttle += throttle >> 5;
    clamp_axes(p, maxX, maxY, maxZ);

    out->throttle = p->throttle;
    out->x = p->x;
    if (D_800BCE60->input.flags & 4) {
        out->y = p->z;
        out->z = p->y + (p->z >> 5);
        if (out->z > 0x1000)
            out->z = 0x1000;
        if (out->z < -0x1000)
            out->z = -0x1000;
        player = D_800BCE5C[0];
        if (player->f18.vz > 12)
            player->f18.vz -= 12;
        if (player->f18.vz < -12)
            player->f18.vz += 12;
    } else {
        out->y = p->y;
        out->z = p->z;
    }
}

void func_8006DD5C(AxisInput *in, AxisState *p, AxisOutput *out, AxisFilter *f,
                   Unk800BCE4C *player, s32 *rates, Unk800BD094 *settings)
{
    SVECTOR *rot = &player->f18;
    s32 x, y, throttle, maxX, maxY;
    s32 z, maxZ, dz;
    s32 rawZ, rawX, correction, amount, angleFactor, bank, limit;
    s32 dx;
    u32 buttons;
    s32 scaled;

    maxY = 0x1000;
    maxX = 0x1000;
    throttle = 0;
    z = 0;
    y = 0;
    x = 0;
    rawX = 0;
    rawZ = 0;
    buttons = in->buttons;
    if (in->analog & 2) {
        rawZ += in->axis[1];
    } else {
        if (buttons & 0x2000000)
            rawZ -= 0x1000;
        if (buttons & 0x4000000)
            rawZ += 0x1000;
    }
    if (in->analog & 1) {
        rawX += in->axis[0];
    } else {
        if (buttons & 0x800000)
            rawX += maxX;
        if (buttons & 0x1000000)
            rawX -= maxX;
    }

    /* Ease the bank back toward level with the stick near center. */
    dx = 0;
    dz = 0;
    amount = AXIS_ABS(rawZ);
    limit = AXIS_ABS(rot->vz);
    angleFactor = 0x1000 - AXIS_ABS(rot->vx);
    if (amount < 0x800) {
        amount = 0x800 - amount;
        dz = (-rot->vz * amount / 0x800) * angleFactor / 0x1000;
    }
    if (rot->vz > 0x800)
        dz -= (limit - 0x800) * angleFactor / 0x1000;
    if (rot->vz < -0x800)
        dz += (limit - 0x800) * angleFactor / 0x1000;
    dz = dz * (0x1000 - AXIS_ABS(rawX)) / 0x1000;

    /* Reduce input that would steepen the bank. */
    angleFactor = AXIS_ABS(rot->vz);
    amount = 0x400;
    if ((rot->vz > 0 && rawZ > 0) || (rot->vz < 0 && rawZ < 0)) {
        limit = 0x1000;
        if (angleFactor >= amount)
            limit = 0x1000 - ((angleFactor - amount) << 12) / (0x800 - amount);
        if (limit > 0x1000)
            limit = 0x1000;
        if (limit < 0)
            limit = 0;
        amount = rates[0];
    } else {
        limit = 0x1000;
        amount = rates[1];
    }
    dz += limit * rawZ / 0x1000;
    limit = D_800104AC[rot->vz & 0x3FFF] >> 2;
    if (limit > 0x1000)
        limit = 0x1000;
    if (limit < -0x1000)
        limit = -0x1000;
    /* Round the signed product toward zero before shifting. */
    limit = limit * amount;
    if (limit < 0)
        limit += 0xFFF;
    limit >>= 12;
    limit = limit * settings->f4C / 0x1000;
    scaled = (u16)rot->vy + limit;
    rot->vy = scaled;

    /* Redistribute pitch input as the aircraft rolls. */
    scaled = rot->vz;
    bank = AXIS_ABS(scaled);
    amount = 0x1000;
    limit = 0x800;
    if (bank >= limit)
        amount = 0x1000 - ((bank - limit) << 12) / (0x1000 - limit);
    if (bank < 0x1000)
        dx += amount * rawX / 0x1000;
    else
        dx -= amount * rawX / 0x1000;
    amount = 0;
    if (bank >= limit)
        amount = ((bank - limit) << 12) / (0x1000 - limit);
    if (rot->vz < 0)
        correction = amount * AXIS_ABS(rawX) / 0x1000;
    else
        correction = -amount * AXIS_ABS(rawX) / 0x1000;
    amount = 0x1000 - AXIS_ABS(rot->vx);
    if (bank < 0x1000)
        dz += correction * amount / 0x1000;
    amount = AXIS_ABS(rot->vx) * AXIS_ABS(rawX) / 0x1000;
    limit = rates[1];
    if (bank > 0x1000)
        limit = -limit;
    limit = limit * settings->f4C / 0x1000;
    limit = limit * amount / 0x1000;
    rot->vx += limit;
    x += dx;
    maxX = AXIS_ABS(x);
    z += dz;
    maxZ = AXIS_ABS(z);
    if (in->analog & 4) {
        y += in->axis[2];
        maxY = AXIS_ABS(y);
    } else {
        if (buttons & 0x20000000)
            y -= maxY;
        if (buttons & 0x40000000)
            y += maxY;
    }
    if (y > 0x1000)
        y = 0x1000;
    if (y < -0x1000)
        y = -0x1000;
    if (maxY > 0x1000)
        maxY = 0x1000;
    if (maxY < -0x1000)
        maxY = -0x1000;
    if (in->analog & 8) {
        throttle += in->axis[3];
    } else {
        if (buttons & 0x8000000)
            throttle += 0x1000;
        if (buttons & 0x10000000)
            throttle -= 0x1000;
    }

    if (AXIS_ABS(x) < AXIS_ABS(p->x)) {
        scaled = (p->x * 128) / 200;
        p->x = scaled;
    }
    if (AXIS_ABS(y) < AXIS_ABS(p->y)) {
        scaled = (p->y * 128) / 200;
        p->y = scaled;
    }
    if (AXIS_ABS(z) < AXIS_ABS(p->z)) {
        scaled = (p->z * 128) / 200;
        p->z = scaled;
    }
    if (AXIS_ABS(throttle) < AXIS_ABS(p->throttle)) {
        scaled = (p->throttle * 128) / 140;
        p->throttle = scaled;
    }

    smooth_axes(p, f, x, y, z, throttle);

    p->x += x >> 3;
    p->y += y >> 2;
    p->z += z >> 5;
    p->throttle += throttle >> 5;
    clamp_axes(p, maxX, maxY, maxZ);

    out->x = p->x;
    out->y = p->y;
    out->z = p->z;
    out->throttle = p->throttle;
}

#undef AXIS_ABS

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

/* The constant direction func_8006EE38 rotates. Declared as an array so its
   address is formed the way retail forms it (as for a local initializer). */
extern SVECTOR D_800BCE0C[];

/* Aims a1 at where a0 faces: a0's rotation (transposed) times a1's own gives
   the matrix that turns the constant direction into a1's frame; the two
   angles of the result go to a1 + 0x38 and + 0x3A, and + 0x3C is cleared. */
void func_8006EE38(Unk8007599C_A *a0, Unk8007599C_B *a1)
{
    MATRIX m1;
    MATRIX m2;
    VECTOR out;
    SVECTOR v;

    v = D_800BCE0C[0];
    func_800308F0((SVECTOR *)&a0->f18, &m1);
    func_80030778((SVECTOR *)&a1->f40, &m2);
    MulMatrix(&m1, &m2);
    gte_SetRotMatrix(&m1);
    gte_ldv0(&v);
    gte_rtv0();
    gte_stlvnl(&out);
    *(s16 *)((char *)a1 + 0x38) = func_80030D54(-out.vy, out.vz);
    *(s16 *)((char *)a1 + 0x3A) = func_80030D54(out.vx, out.vz);
    *(s16 *)((char *)a1 + 0x3C) = 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_8006EF30);

void *memset(unsigned char *s, int c, int n);
void func_80030F64(void *, short *);
void func_800313A8(void *, void *, void *);
void func_80030EF8(VECTOR *m, SVECTOR *r, VECTOR *v);

/* The four blocks func_800702D8 works on, as far as it reads them: the body
   it moves, the control input, the per-craft limits and the flight state. */
typedef struct {
    char pad0[0x18];
    SVECTOR rot;
    char pad20[0x10];
    SVECTOR turn;
    VECTOR velocity;
} FlightBody;

typedef struct {
    char pad0[4];
    s16 pitch;
    s16 yaw;
    s16 roll;
    char padA[4];
    s16 throttle;
} FlightInput;

typedef struct {
    s32 pitchRate;
    char pad4[4];
    s32 yawRate;
    s32 rollRate;
    char pad10[0x2C];
    s32 maxSpeed;
    char pad40[8];
    s32 thrust;
} FlightLimits;

typedef struct {
    char pad0[0x30];
    s16 turn[3];
    char pad36[0xA];
    SVECTOR f40;
    s32 speed;
    s16 f4C;
} FlightState;

/* One step of flight control. The three stick axes scaled by their rate
   limits are added to the running turn rates, which are clamped, applied to
   the orientation and then decayed by 0xF7F/0x1000 (never below the input
   itself). The throttle gives a thrust along the nose, cut when it would
   push past the speed range; with a drag of 1/256 it changes the velocity,
   which is clamped per axis to 0xB4000. */
void func_800702D8(FlightBody *body, FlightInput *in, FlightLimits *lim, FlightState *st)
{
    SVECTOR sv;
    VECTOR acc;
    SVECTOR v;
    MATRIX m;
    VECTOR out;
    SVECTOR sv2;
    MATRIX m2;
    VECTOR out2;
    VECTOR drag;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 x;
    s32 y;
    s32 z;
    s32 l;
    s32 speed;
    s32 thrust;
    s32 fwd;
    s32 k;
    SVECTOR *rot;

    rot = &body->rot;
    memset((unsigned char *)&acc, 0, sizeof(acc));
    dx = in->pitch;
    dy = in->yaw;
    dz = in->roll;
    k = 0xF7F;
    l = lim->pitchRate;
    dx = dx * l / 4096;
    dy = dy * lim->yawRate / 4096;
    dz = dz * lim->rollRate / 4096;
    x = st->turn[0] + dx;
    y = st->turn[1] + dy;
    z = st->turn[2] + dz;
    x = x >= -l ? (l < x ? l : x) : -l;
    l = lim->yawRate;
    y = y >= -l ? (l < y ? l : y) : -l;
    l = lim->rollRate;
    if (z < -l) {
        z = -l;
    } else if (z > l) {
        z = l;
    }
    sv.vx = x;
    sv.vy = y;
    sv.vz = z;
    if (ABS(dx) < ABS(x)) {
        x = x * k / 4096;
        if (ABS(x) < ABS(dx)) {
            x = dx;
        }
    }
    if (ABS(dy) < ABS(y)) {
        y = y * k / 4096;
        if (ABS(y) < ABS(dy)) {
            y = dy;
        }
    }
    if (ABS(dz) < ABS(z)) {
        z = z * k / 4096;
        if (ABS(z) < ABS(dz)) {
            z = dz;
        }
    }
    st->turn[0] = x;
    st->turn[1] = y;
    st->turn[2] = z;
    body->turn.vx = sv.vx;
    body->turn.vy = sv.vy;
    body->turn.vz = sv.vz;
    func_80030F64(&body->rot, (short *)&body->turn);
    speed = func_80083F40(-body->velocity.vx >> 6, -body->velocity.vy >> 6, -body->velocity.vz >> 6) << 6;
    func_800308F0(rot, &m);
    gte_SetRotMatrix(&m);
    v.vx = body->velocity.vx >> 6;
    v.vy = body->velocity.vy >> 6;
    v.vz = body->velocity.vz >> 6;
    gte_ldv0(&v);
    gte_rtv0();
    gte_stlvnl(&out);
    thrust = lim->thrust;
    thrust = in->throttle * thrust >> 12;
    fwd = out.vz << 6;
    if (fwd < 0 && thrust < 0) {
        thrust = 0;
    }
    if (fwd > lim->maxSpeed && thrust > 0) {
        thrust = 0;
    }
    sv2.vx = 0;
    sv2.vy = 0;
    sv2.vz = thrust;
    func_80030778(rot, &m2);
    gte_SetRotMatrix(&m2);
    gte_ldv0(&sv2);
    gte_rtv0();
    gte_stlvnl(&out2);
    acc.vx += out2.vx;
    acc.vy += out2.vy;
    acc.vz += out2.vz;
    drag.vx = -body->velocity.vx >> 8;
    drag.vy = -body->velocity.vy >> 8;
    drag.vz = -body->velocity.vz >> 8;
    acc.vx += drag.vx;
    acc.vy += drag.vy;
    acc.vz += drag.vz;
    body->velocity.vx += acc.vx;
    body->velocity.vy += acc.vy;
    body->velocity.vz += acc.vz;
    if (body->velocity.vx > 0xB4000) {
        body->velocity.vx = 0xB4000;
    }
    if (body->velocity.vx < -0xB4000) {
        body->velocity.vx = -0xB4000;
    }
    if (body->velocity.vy > 0xB4000) {
        body->velocity.vy = 0xB4000;
    }
    if (body->velocity.vy < -0xB4000) {
        body->velocity.vy = -0xB4000;
    }
    if (body->velocity.vz > 0xB4000) {
        body->velocity.vz = 0xB4000;
    }
    if (body->velocity.vz < -0xB4000) {
        body->velocity.vz = -0xB4000;
    }
    st->speed = speed;
    func_80031BB4(&body->velocity, &st->f40);
    func_8006EE38((Unk8007599C_A *)body, (Unk8007599C_B *)st);
    st->f4C = 0x1000;
}

/* Applies an object's pending orientation requests (the bits of the word at
   +0x54, cleared afterwards except the top byte) when both of bits 14 and 15
   of its first word are set: angle and vector updates from its own rotation
   or from ref's, and last the aim of func_8006EE38, here inline. */
void func_8007084C(Unk800BCE4C *obj, Unk800BD094 *ref)
{
    MATRIX m1;
    MATRIX m2;
    VECTOR out;
    SVECTOR v;

    if ((~((int *)obj)[0] & 0xC000) != 0) {
        return;
    }
    if (((int *)obj)[0x54 / 4] & 0x400000) {
        func_80030F64((int *)obj + 0x18 / 4, (short *)((int *)obj + 0x30 / 4));
    }
    if (((int *)obj)[0x54 / 4] & 0x100000) {
        func_80030F64((int *)ref + 0x40 / 4, (short *)((int *)obj + 0x30 / 4));
        if (((int *)obj)[0x54 / 4] & 0x100000) {
            func_800313A8((int *)obj + 0x18 / 4, (int *)obj + 0x30 / 4, (int *)ref + 0x40 / 4);
        }
    }
    if (((int *)obj)[0x54 / 4] & 0x20000) {
        func_80030EF8((VECTOR *)((int *)obj + 0x20 / 4), (SVECTOR *)((int *)obj + 0x18 / 4), (VECTOR *)((int *)obj + 0x38 / 4));
    }
    if (((int *)obj)[0x54 / 4] & 0x10000) {
        func_80030EF8((VECTOR *)((int *)obj + 0x20 / 4), (SVECTOR *)((int *)ref + 0x40 / 4), (VECTOR *)((int *)obj + 0x38 / 4));
    }
    if (((int *)obj)[0x54 / 4] & 0xF80000) {
        v = D_800BCE0C[0];
        func_800308F0((SVECTOR *)((int *)obj + 0x18 / 4), &m1);
        func_80030778((SVECTOR *)((int *)ref + 0x40 / 4), &m2);
        MulMatrix(&m1, &m2);
        gte_SetRotMatrix(&m1);
        gte_ldv0(&v);
        gte_rtv0();
        gte_stlvnl(&out);
        *(short *)((char *)ref + 0x38) = func_80030D54(-out.vy, out.vz);
        *(short *)((char *)ref + 0x3A) = func_80030D54(out.vx, out.vz);
        *(short *)((char *)ref + 0x3C) = 0;
    }
    ((int *)obj)[0x54 / 4] &= 0xFF000000;
}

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

void func_80070CF4(Unk800BCE4C *obj, Unk800BD094 *p)
{
    VECTOR next, other;
    s32 side = 0;
    s32 surface = 0;
    s32 x, y, z;
    WorldBounds *bounds;
    s32 limit, paddedY;
    s32 px, py, pz;
    s32 x0, z0, x1, z1;
    s32 start, end, index, height, hit;
    Unk800BCE54_244 *map;
    u16 *tiles;
    TerrainCell *cell;
    const SVECTOR *normal;

    px = obj->f8.vx;
    py = obj->f8.vy;
    pz = obj->f8.vz;
    x = obj->f38.vx + px;
    y = obj->f38.vy + py;
    z = obj->f38.vz + pz;
    bounds = &D_800BCE54->bounds;
    if (x < bounds->minX + 0x84) {
        surface = 4;
        side = 1;
        x = bounds->minX + 0x84;
    }
    if (x > bounds->maxX - 0x84) {
        surface = 4;
        side = 2;
        x = bounds->maxX - 0x84;
    }
    if (y < bounds->minY + 0x84) {
        surface = 3;
        side = 3;
        y = bounds->minY + 0x84;
    }
    if (y > bounds->maxY - 0x84) {
        surface = 1;
        side = 4;
        y = bounds->maxY - 0x84;
    }
    if (z < bounds->minZ + 0x84) {
        surface = 4;
        side = 5;
        z = bounds->minZ + 0x84;
    }
    if (z > bounds->maxZ - 0x84) {
        surface = 4;
        side = 6;
        z = bounds->maxZ - 0x84;
    }
    if (side) {
        normal = D_80024630;
        obj->f8.vx = x;
        obj->f8.vy = y;
        obj->f8.vz = z;
        p->normal.vx = normal[side].vx;
        p->normal.vy = normal[side].vy;
        p->normal.vz = normal[side].vz;
        D_800BD0C4 = surface;
        p->surface = surface;
        p->f10 |= 2;
    }

    if (obj->f8.vy < -0xBB8000)
        return;
    map = &D_800BCE54->f244;
    tiles = map->f4;
    next.vx = obj->f8.vx + obj->f38.vx;
    next.vy = obj->f8.vy + obj->f38.vy;
    next.vz = obj->f8.vz + obj->f38.vz;
    x1 = (next.vx >> 23) + 0x80;
    z1 = (next.vz >> 23) + 0x80;
    x0 = (obj->f8.vx >> 23) + 0x80;
    z0 = (obj->f8.vz >> 23) + 0x80;
    /* Out-of-range coordinates wrap within the eight tiles at each edge. */
    if (x0 < 0) x0 &= 7;
    if (z0 < 0) z0 &= 7;
    if (x1 < 0) x1 &= 7;
    if (z1 < 0) z1 &= 7;
    if (x0 >= 0x100) x0 = (x0 & 7) + 0xF8;
    if (z0 >= 0x100) z0 = (z0 & 7) + 0xF8;
    if (x1 >= 0x100) x1 = (x1 & 7) + 0xF8;
    if (z1 >= 0x100) z1 = (z1 & 7) + 0xF8;
    start = x0 + (z0 << 8);
    end = x1 + (z1 << 8);
    index = tiles[start] & 0x1FF;
    if (!index)
        return;
    cell = map->f8[index];
    paddedY = (obj->f8.vy >> 12) + 0x84;
    limit = cell->f16;
    height = next.vy >> 12;
    if (paddedY < limit && height + 0x84 < limit && start == end)
        return;

    if (start == end)
        hit = func_8009A5D0((s32 *)&obj->f8, (s32 *)&next, (s32 *)&p->contact, 0x1F800000);
    else
        hit = func_8009A800(&obj->f8, &next, &p->contact, 0x1F800000);
    if (hit <= 0x7FFFFFFE) {
        p->normal.vx = D_800BD0C0[0];
        p->normal.vy = D_800BD0C0[1];
        p->normal.vz = D_800BD0C0[2];
        p->surface = D_800BD0C4;
        p->f10 |= 1;
    }

    /* Probe vertically in the direction of motion. */
    if (cell->f16 < height + 0x63) {
        next.vx = obj->f8.vx;
        next.vy = obj->f8.vy + obj->f38.vy + 0x44000;
        next.vz = obj->f8.vz;
        other.vx = obj->f8.vx;
        other.vy = obj->f8.vy + obj->f38.vy - 0x44000;
        other.vz = obj->f8.vz;
        if (obj->f38.vy > 0)
            hit = func_8009A5D0((s32 *)&other, (s32 *)&next, (s32 *)&p->contact, 0x1F800000);
        else
            hit = func_8009A5D0((s32 *)&next, (s32 *)&other, (s32 *)&p->contact, 0x1F800000);
        if (hit <= 0x7FFFFFFE) {
            p->normal.vx = D_800BD0C0[0];
            p->normal.vy = D_800BD0C0[1];
            p->normal.vz = D_800BD0C0[2];
            p->surface = D_800BD0C4;
            p->f10 |= 2;
            if (obj->f38.vy > 0)
                obj->f8.vy = p->contact.vy - 0x42000;
            else
                obj->f8.vy = p->contact.vy + 0x42000;
        }
    }
    if (cell->f14 < height - 60) {
        obj->f8.vy = (cell->f14 - 60) << 12;
        p->normal.vx = 0;
        p->normal.vy = -0x1000;
        p->normal.vz = 0;
        p->f10 |= 4;
        p->contact.vx = obj->f8.vx;
        p->contact.vy = obj->f8.vy;
        p->contact.vz = obj->f8.vz;
        p->surface = 0;
    }
}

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
    tab = D_800BCE54->f244.f4;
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
    func_8006B034(obj->f0, &D_800C7BC8, &obj->f38, arg0);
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

void func_800718E0(void)
{
    int i;

    for (i = 0; i < 12; i++) {
        if (D_800BD094->f58[i]) {
            D_800BD094->f58[i]--;
        }
    }
    for (i = 0; i < 12; i++) {
        if (D_800BD094->f64[i]) {
            D_800BD094->f64[i]--;
        }
    }
}

extern void func_80029448(int);

void func_80071950(char *a0)
{
    Unk800BCE4C *r;
    Unk80071770 buf;

    if (D_800BD098->f1C == 0)
        return;
    if (func_800718A0(a0, D_800BD098->f4, 0x96) == 0)
        return;

    D_800BD094->f10 |= 0x4000;
    D_800BD098->f1C--;

    r = *D_800BCE5C;
    func_8002DB4C(0xE);
    func_80029448(1);
    func_80071770(r, &buf);
    func_80068800(r->f0, &buf, &r->f38, D_800BD098->f18, 0x10102);
}

void func_80071A00(char *a0)
{
    Unk800BCE4C *r;
    Unk80071770 buf;

    if (D_800BD098->f1C == 0)
        return;
    if (func_800718A0(a0, D_800BD098->f4, 0x96) == 0)
        return;

    D_800BD094->f10 |= 0x4000;
    D_800BD098->f1C--;

    r = *D_800BCE5C;
    func_8002DB4C(0x1A);
    func_80029448(10);
    func_80071770(r, &buf);
    func_80068800(r->f0, &buf, &r->f38, D_800BD098->f18, 0x7010102);
}

void func_80071AB0(char *a0)
{
    Unk80071770 buf;
    Unk800BCE4C *q;

    if (D_800BD098->f1C != 0) {
        if (func_800718A0(a0, D_800BD098->f4, 0x4B) != 0) {
            D_800BD094->f10 |= 0x4000;
            D_800BD098->f1C--;
            q = *D_800BCE5C;
            func_8002DB4C(0xE);
            func_80029448(2);
            func_80071770(q, &buf);
            func_80068C0C(q->f0, &buf, &q->f38, D_800BD098->f18);
        }
    }
}

void func_80071B54(char *a0)
{
    Unk800BCE4C *s0;
    Unk80071770 buf;

    if (D_800BD098->f1C == 0)
        return;
    if (func_800718A0(a0, D_800BD098->f4, 0x96) == 0)
        return;
    D_800BD094->f10 |= 0x4000;
    D_800BD098->f1C--;
    s0 = *D_800BCE5C;
    func_8002DB4C(0x10);
    func_80029448(3);
    func_80071770(s0, &buf);
    func_80068C80(s0->f0, &buf, &s0->f38, D_800BD098->f18);
}

void func_80071BF8(char *arg)
{
    Unk80071770 buf;
    Unk800BCE4C *s0;

    if (D_800BD098->f1C != 0) {
        if (func_800718A0(arg, D_800BD098->f4, 0xFA) != 0) {
            D_800BD094->f10 |= 0x4000;
            D_800BD098->f1C--;
            s0 = *D_800BCE5C;
            func_8002DB4C(0xE);
            func_80029448(4);
            func_80071770(s0, &buf);
            func_80068D0C(s0->f0, &buf, &s0->f38, D_800BD098->f18);
        }
    }
}

void func_80071C9C(char *a0)
{
    Unk800BCE4C *s;
    Unk80071770 buf;

    if (D_800BD098->f1C == 0) {
        return;
    }
    if (func_800718A0(a0, D_800BD098->f4, 0xB4) == 0) {
        return;
    }
    D_800BD094->f10 |= 0x4000;
    D_800BD098->f1C--;
    s = *D_800BCE5C;
    func_8002DB4C(0x10);
    func_80029448(5);
    func_80071770(s, &buf);
    func_80068A58(s->f0, &buf, &s->f38, D_800BD098->f18);
}

void func_80071D40(char *a0)
{
    Unk800BCE4C *s;
    Unk80071770 buf;

    if (D_800BD098->f1C == 0) {
        return;
    }
    if (func_800718A0(a0, D_800BD098->f4, 0xB4) == 0) {
        return;
    }
    D_800BD094->f10 |= 0x4000;
    D_800BD098->f1C--;
    s = *D_800BCE5C;
    func_8002DB4C(0xF);
    func_80029448(6);
    func_80071770(s, &buf);
    func_80068AFC(s->f0, &buf, &s->f38, D_800BD098->f18);
}

extern void func_8008350C(void *, void *);

void func_80071DE4(char *a0)
{
    Unk800BD098 *a1;
    Unk800BCE4C *s0;
    Unk800BCE4C *p;

    a1 = D_800BD098;
    if (a1->f1C != 0 && a1->f18 != -1) {
        if (func_800718A0(a0, a1->f4, 0xB4) != 0) {
            D_800BD094->f10 |= 0x4000;
            a1 = D_800BD098;
            a1->f1C--;
            s0 = *D_800BCE5C;
            func_8002DB4C(0x19);
            func_80029448(7);
            func_80068F34(s0->f0, &s0->f8, &s0->f38, D_800BD098->f18);
            p = D_800BCE5C[D_800BD098->f18 & 0x3F];
            func_8008350C(&p->f8, &p->f38);
        }
    }
}

void func_80071EBC(char *a0)
{
    Unk800BCE4C *s;
    Unk80071770 buf;

    if (D_800BD098->f1C == 0) {
        return;
    }
    if (func_800718A0(a0, D_800BD098->f4, 0x5A) == 0) {
        return;
    }
    D_800BD094->f10 |= 0x4000;
    D_800BD098->f1C--;
    s = *D_800BCE5C;
    func_8002DB4C(0xE);
    func_80029448(8);
    func_80071770(s, &buf);
    func_80068BA8(s->f0, &buf, &s->f38, D_800BD098->f18);
}

void func_80071F60(char *arg0)
{
    Unk800BCE4C *s0;
    Unk80071770 buf;

    if (D_800BD098->f1C == 0)
        return;
    if (func_800718A0(arg0, D_800BD098->f4, 0xB4) == 0)
        return;
    D_800BD094->f10 |= 0x4000;
    D_800BD098->f1C--;
    s0 = *D_800BCE5C;
    func_8002DB4C(0x10);
    func_80029448(9);
    func_80071770(s0, &buf);
    func_800689E8(s0->f0, &buf, &s0->f38, D_800BD098->f18);
}

void func_80072004(char *a0)
{
    Unk800BCE4C *s0;
    if (D_800BD098->f1C) {
        if (func_800718A0(a0, D_800BD098->f4, 0xB4)) {
            D_800BD094->f10 |= 0x4000;
            D_800BD098->f1C--;
            s0 = *D_800BCE5C;
            func_8002DB4C(0x58);
            func_80068FA8(s0->f0, &s0->f8, &s0->f38, D_800BD098->f18);
        }
    }
}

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

typedef struct {
    s32 f0, f4;
    u16 throttle;
    s16 fA, fC;
} Unk800C7BE8;

extern Unk800C7BE8 D_800C7BE8;
void func_800301F0(Unk800C7BE8 *);

void func_80072114(void)
{
    Unk800BD094 *p = D_800BD094;
    AxisOutput *out = D_800BD08C;

    D_800C7BE8.f4 = D_800BD098->f2C;
    D_800C7BE8.f0 = p->f48;
    D_800C7BE8.throttle = out->throttle;
    D_800C7BE8.fC = p->f30;
    D_800C7BE8.fA = p->f34;
    func_800301F0(&D_800C7BE8);
}

void func_800293F0(int);
void func_800295CC(void);
void func_80029604(void);
s32 func_8003A624(void);
s32 func_8003A62C(void);
void func_8007084C(Unk800BCE4C *, Unk800BD094 *);
void func_80070A80(Unk800BCE4C *, Unk800BD094 *);
void func_80082BAC(int *, int, int *, int);
extern s16 D_800B3B28[];

void func_80072178(s32 flags)
{
    Unk800BCE4C *obj = D_800BCE5C[0];
    Unk800BD098_0 *spec = D_800BD098->f0;
    s32 damage, ground, capacity, selection;
    s32 gun, weapon, alt;
    u8 *timers;

    if (flags & 1) {
        damage = 0;
        if (obj->f54 & 0x3F) {
            obj->f54 &= ~0x3F;
            damage = 1;
            obj->f4E -= spec->f88;
        }
        if (obj->f54 & 0x7FC0) {
            obj->f54 &= ~0x7FC0;
            damage |= 2;
            obj->f4E -= spec->f8A;
        }
        if (D_800BD094->f4C < 8)
            damage |= 0x10;
        else if (D_800BD094->f4C < 0x600)
            damage |= 8;
        D_800BD098->f24 = damage;
    }
    if (flags & 4)
        func_8007084C(obj, D_800BD094);
    if (D_800BD094->f10 & 0x1000) {
        D_800BD094->f10 &= ~0x1000;
        obj->f5 |= 8;
    } else {
        obj->f5 &= ~8;
    }
    D_800BD094->f10 &= ~0x20;
    func_80070A80(obj, D_800BD094);
    D_800BD094->f10 &= ~0xF;
    if (flags & 2)
        func_80070CF4(obj, D_800BD094);
    if (flags & 4)
        func_80070A34(obj);
    if (flags & 2) {
        ground = func_800711FC((V3_800711FC *)&obj->f8, &D_800BD098->normal.vx, &D_800BD098->f38);
        if (((ground - obj->f8.vy) >> 12) < 66)
            D_800BD094->f10 |= 8;
        D_800BD098->f28 = ground;
        D_800BD098->f2C = ground - obj->f8.vy;
    }
    if (D_800BD094->f10 & 0x20) {
        obj->f4E = -1;
        obj->f38.vx = 0;
        obj->f38.vy = 0;
        obj->f38.vz = 0;
        obj->f8.vx = D_800BD094->contact.vx;
        obj->f8.vy = D_800BD094->contact.vy;
        obj->f8.vz = D_800BD094->contact.vz;
    }
    if ((flags & 2) && (D_800BD094->f10 & 0xF)) {
        if ((D_800BD094->f10 & 1) && (flags & 0x40))
            obj->f4E = -1;
        if (flags & 0x10) {
            s32 factor = 0xF00;
            obj->f18.vx = obj->f18.vx * factor / 0x1000;
            obj->f18.vz = obj->f18.vz * factor / 0x1000;
            if (obj->f38.vy > 0)
                obj->f38.vy = 0;
            if (flags & 0x20) {
                damage = 5;
                if (D_800BCE60->f394 <= 0)
                    damage = 3;
                if (D_800BCE60->f394 >= 2)
                    damage = 100;
                obj->f4E -= damage;
                D_800BD098->f24 |= 4;
                if (!((s32)D_800BCE60->f28 & 7))
                    func_8002DBE0(0x27);
                func_80082BAC((int *)&obj->f8, (int)&obj->f38, (int *)&D_800BD094->contact, 0);
            }
        }
    }

    if (!(D_800BD094->f0 & 0x7000)) {
        if (D_800BD098->f24 & 1) {
            func_800295CC();
            D_800BD094->f54 = 1;
        }
        if (D_800BD098->f24 & 2) {
            func_80029604();
            D_800BD094->f54 = 12;
        }
        if (D_800BD098->f24 & 4) {
            func_80029588();
            D_800BD094->f54 = 1;
        }
        if (D_800BD094->f4C < 0x400)
            func_8006CB44(0);
        func_80072114();
    }
    if (D_800BD094->f54) {
        D_800BD094->f54--;
        func_8006CB44(1);
    }
    if (D_800BD094->f48 > 0x8C000) {
        func_8006CB44(2);
        func_800293F0(0x800);
    }

    alt = func_8003A5C0();
    gun = D_800BCE60->f3A9;
    if (!alt) {
        weapon = D_800BCE60->f3AA;
        capacity = spec->f7C;
        timers = D_800BD094->f58;
    } else {
        weapon = D_800BCE60->f3AB;
        capacity = spec->f7E;
        timers = D_800BD094->f64;
    }
    selection = func_8003A624();
    if (selection >= 0)
        gun = selection;
    selection = func_8003A62C();
    if (selection >= 0)
        weapon = selection;
    if (capacity > D_800B3B28[weapon])
        capacity = D_800B3B28[weapon];
    D_800BD098->f4 = capacity;
    func_800718E0();
    if (flags & 8) {
        if (D_800BD094->f56)
            D_800BD094->f56--;
        D_800BD094->f10 &= ~0x2000;
        if (D_800BCE60->input.buttons & 0x800)
            func_80072094(gun);
        D_800BD094->f10 &= ~0x4000;
        if (D_800BCE60->input.fC & 0x1000)
            func_800720D4(weapon, (int)timers);
    }
    D_800BD098->f20 = D_800BD098->f4 - func_800718A0((char *)timers, D_800BD098->f4, 0);
}

void func_80072780(Unk80071770 *pose)
{
    SVECTOR forward;
    MATRIX m;
    VECTOR velocity;
    Unk800BCE4C *player = D_800BCE5C[0];
    Unk800BD094 *p = D_800BD094;
    AxisState *state = D_800BD088;
    AxisOutput *out = D_800BD08C;
    AxisFilter *filter = D_800BD090;

    player->f0 |= 0x1C000;
    p->f30 = 0;
    p->f32 = 0;
    p->f34 = 0;
    p->f38 = 0;
    p->f3A = 0;
    p->f3C = 0;
    p->f4C = 0x1000;
    out->x = 0;
    out->y = 0;
    out->z = 0;
    out->fA = 0;
    out->fC = 0;
    out->throttle = 0x1000;
    filter->z = 0;
    filter->x = 0;
    filter->y = 0;
    filter->throttle = 0;
    filter->brake = 0;
    filter->fC = 0;
    state->x = 0;
    state->y = 0;
    state->z = 0;
    state->throttle = 0;
    *(Unk80071770 *)&player->f8 = *pose;
    p->f48 = 0x21000;
    forward.vx = 0;
    forward.vy = 0;
    forward.vz = 0x1080;
    func_80030778(&player->f18, &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(&forward);
    gte_rtv0();
    gte_stlvnl(&velocity);
    velocity.vx <<= 5;
    velocity.vy <<= 5;
    velocity.vz <<= 5;
    player->f38.vx = velocity.vx;
    player->f38.vy = velocity.vy;
    player->f38.vz = velocity.vz;
    D_800BD094->f10 = 0;
    D_800BD098->f24 = 0;
    func_8006EE38((Unk8007599C_A *)player, (Unk8007599C_B *)p);
}

void func_80072938(Unk800BCE4C *player, s32 *rates)
{
    Unk800BCE60 *p = D_800BCE60;

    if (p->input.buttons < 0) {
        func_80073B18(player, D_800BD088, D_800BD08C, D_800BD090, 0);
    } else if (p->input.flags & 4) {
        func_8006DD5C(&p->input, D_800BD088, D_800BD08C, D_800BD090, player, rates, D_800BD094);
    } else {
        func_8006D0DC(&p->input, D_800BD088, D_800BD08C, D_800BD090);
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800581C4", func_800729DC);
