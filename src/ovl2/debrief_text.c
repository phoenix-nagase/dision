#include "ovl2/picture_pages.h"

void selectOverlayFont(int a0)
{
    Ovl2Text *p;

    switch (a0) {
    case 1:
        TXT->font.w = 6;
        TXT->font.h = 6;
        TXT->font.cols = 0x10;
        TXT->font.sy = 2;
        TXT->font.tx = 0x140;
        TXT->font.ty = 0x140;
        TXT->font.cx = 0x140;
        TXT->font.cy = 0x158;
        TXT->font.first = 0x20;
        TXT->font.prop = 0;
        TXT->font.abe = 0;
        TXT->font.abr = 0;
        break;
    case 2:
        TXT->font.w = 6;
        TXT->font.h = 6;
        TXT->font.cols = 0x20;
        TXT->font.sy = 2;
        TXT->font.tx = 0x188;
        TXT->font.ty = 0x118;
        TXT->font.cx = 0x180;
        TXT->font.cy = 0x1FE;
        TXT->font.first = 0x20;
        TXT->font.prop = 0;
        TXT->font.abe = 0;
        TXT->font.abr = 0;
        break;
    case 3:
        TXT->font.w = 0x10;
        TXT->font.h = 0x15;
        TXT->font.cols = 0x10;
        TXT->font.sy = 1;
        TXT->font.tx = 0x300;
        TXT->font.ty = 0x17E;
        TXT->font.cx = 0x190;
        TXT->font.cy = 0x2D;
        TXT->font.first = 0x21;
        TXT->font.prop = 1;
        TXT->font.widths = font3Advances;
        TXT->font.spaceWidth = 4;
        TXT->font.abe = 1;
        TXT->font.abr = 2;
        break;
    case 4:
        TXT->font.w = 0x10;
        TXT->font.h = 0x15;
        TXT->font.cols = 0x10;
        TXT->font.sy = 1;
        TXT->font.tx = 0x300;
        TXT->font.ty = 0x100;
        TXT->font.cx = 0x190;
        TXT->font.cy = 0x2D;
        TXT->font.first = 0x21;
        TXT->font.prop = 1;
        TXT->font.widths = font4Advances;
        TXT->font.spaceWidth = 4;
        TXT->font.abe = 1;
        TXT->font.abr = 2;
        break;
    case 5:
        TXT->font.w = 0xC;
        TXT->font.h = 0x10;
        TXT->font.cols = 0x15;
        TXT->font.sy = 1;
        TXT->font.tx = 0x340;
        TXT->font.ty = 0;
        TXT->font.cx = 0x1A0;
        TXT->font.cy = 0x13;
        TXT->font.first = 0x21;
        TXT->font.prop = 1;
        TXT->font.widths = font56Advances;
        TXT->font.spaceWidth = 4;
        TXT->font.abe = 0;
        TXT->font.abr = 0;
        break;
    case 6:
        TXT->font.w = 0xC;
        TXT->font.h = 0x10;
        TXT->font.cols = 0x15;
        TXT->font.sy = 1;
        TXT->font.tx = 0x340;
        TXT->font.ty = 0;
        TXT->font.cx = 0x1A0;
        TXT->font.cy = 0x15;
        TXT->font.first = 0x21;
        TXT->font.prop = 1;
        TXT->font.widths = font56Advances;
        TXT->font.spaceWidth = 4;
        TXT->font.abe = 1;
        TXT->font.abr = 2;
        break;
    case 7:
        TXT->font.w = 6;
        TXT->font.h = 0xA;
        TXT->font.cols = 0x19;
        TXT->font.sy = 1;
        TXT->font.tx = 0x180;
        TXT->font.ty = 0x180;
        TXT->font.cx = 0x190;
        TXT->font.cy = 0x1FF;
        TXT->font.first = 0x30;
        TXT->font.prop = 0;
        TXT->font.spaceWidth = 6;
        TXT->font.abe = 0;
        TXT->font.abr = 0;
        break;
    case 8:
        TXT->font.w = 8;
        TXT->font.h = 0x1D;
        TXT->font.cols = 0xC;
        TXT->font.sy = 1;
        TXT->font.tx = 0x396;
        TXT->font.ty = 0x180;
        TXT->font.cx = 0x1B0;
        TXT->font.cy = 0x2F;
        TXT->font.first = 0x30;
        TXT->font.prop = 0;
        TXT->font.spaceWidth = 6;
        TXT->font.abe = 0;
        TXT->font.abr = 0;
        TXT->font.prop = 1;
        TXT->font.widths = font8Advances;
        break;
    case 9:
        TXT->font.w = 8;
        TXT->font.h = 0x1D;
        TXT->font.cols = 0xC;
        TXT->font.sy = 1;
        TXT->font.tx = 0x380;
        TXT->font.ty = 0x180;
        TXT->font.cx = 0x1B0;
        TXT->font.cy = 0x30;
        TXT->font.first = 0x30;
        TXT->font.prop = 0;
        TXT->font.spaceWidth = 6;
        TXT->font.abe = 0;
        TXT->font.abr = 0;
        TXT->font.prop = 1;
        TXT->font.widths = font9Advances;
        break;
    }
    p = TXT;
    p->font.tpage = getTPage(0, p->font.abr, p->font.tx, p->font.ty);
    p->font.clut = getClut(p->font.cx, p->font.cy);
    p->font.u = (short)(p->font.tx % 64) * 4;
    p->font.v = p->font.ty % 256;
}

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/debrief_text", debriefLabelText);

void initOverlayText(void)
{
    int k, j;

    menuText = (char *)allocResidentBytes(0xA914);
    for (k = 0; k < 2; k++) {
        TXT->font.orderingTables[k] = (int)allocResidentBytes(4);
        TXT->cur = TXT->sprt[k];
        TXT->font.abe = 0;
        TXT->font.abr = 0;
        selectOverlayFont(4);
        for (j = 0; j < 300; j++) {
            setlen(TXT->cur, 4);
            setcode(TXT->cur, 0x64);
            TXT->cur->r0 = 0x80;
            TXT->cur->g0 = 0x80;
            TXT->cur->b0 = 0x80;
            TXT->cur++;
        }
    }
    TXT->font.textLength = 0;
    TXT->font.tween = 0;
    setOverlayTextPosition(10, 0xC8);
    setOverlayTextColor(0x80, 0x80, 0x80);
}

void beginOverlayTextFrame(u_long *ot)
{
    char *base;
    char *upper;
    char *context;
    u_long *tag;
    int hi = 0x8000;

    context = gameDisplayState;
    base = menuText;
    *(char **)(base + 0x5DC0) = base + ((Ovl2Ctx *)context)->displayBufferIndex * 12000;
    *(char **)(base + hi + 0xCA4) = base + (((Ovl2Ctx *)context)->displayBufferIndex * 6000 + 0x5DC4);
    *(char **)(base + hi + 0x28C8) = base + (((Ovl2Ctx *)context)->displayBufferIndex * 3600 + 0x8CA8);
    upper = base + hi;
    base += ((Ovl2Ctx *)context)->displayBufferIndex * 4;
    base += hi;
    tag = *(u_long **)(base + 0x28D4);
    ((OverlayFontView *)upper)->font.ot = tag;
    *(u_long **)(upper + 0x28E0) = tag;
    ClearOTagR(((OverlayFontView *)upper)->font.ot, 1);
    upper = menuText + hi;
    addPrim(ot, ((OverlayFontView *)upper)->font.ot);
}

void setOverlayTextOrderingTable(int a0)
{
    if (a0 == -1) {
        char *b = menuText + 0x8000;
        *(int *)(b + 0x28DC) = *(int *)(b + 0x28E0);
    } else {
        char *b = menuText + 0x8000;
        *(int *)(b + 0x28DC) = a0;
    }
}

void drawSpriteGlyph(int c)
{
    SPRT *p;
    int t, q, r, n;
    u16 u, v;

    t = c - FONT.first;
    q = (t & 0xFF) / FONT.cols;
    r = (t & 0xFF) % FONT.cols;
    u = (u16)FONT.u + r * FONT.w;
    v = (u16)FONT.v + q * FONT.h;
    p = FONT_VIEW->cur;
    p->u0 = u;
    p->v0 = v;
    *(int *)&p->w = FONT.w | (FONT.h << 16);
    *(int *)&p->x0 = (u16)FONT.x | (FONT.y << 16);
    p->clut = FONT.clut;
    p->r0 = FONT.r;
    p->g0 = FONT.g;
    p->b0 = FONT.b;
    setSemiTrans(p, FONT.abe);
    p->tag = *FONT.ot | 0x04000000;
    *FONT.ot = (u_long)p << 8 >> 8;
    if (FONT.prop)
        FONT.x += FONT.widths[t & 0xFF];
    else {
        n = FONT.w + 1;
        FONT.x += n;
    }
    FONT_VIEW->cur++;
}

#define OVL2_QCUR (*(POLY_FT4 **)(menuText + 0x5DC0))
/* A textured quad as packed words: position pairs and texture pairs with CLUT and page. */
typedef struct {
    u_long tag;
    u_long rgb;
    u_long xy0, uv0, xy1, uv1, xy2, uv2, xy3, uv3;
} Ovl2QuadW;

/* PROTO: integer result; only the early exit returns 0, the rest falls off the end as retail does. */
int drawQuadGlyph(int a0)
{
    OverlayFontView *p;
    Ovl2QuadW *q;
    unsigned char c;
    short u, v;

    p = FONT_VIEW;
    c = a0 - p->font.first;
    q = (Ovl2QuadW *)OVL2_QCUR;
    u = p->font.u + (c % p->font.cols) * p->font.w;
    v = p->font.v + (c / p->font.cols) * p->font.h;
    q->uv0 = u | (v << 8) | (p->font.clut << 16);
    q->uv1 = (u + (p->font.w - 1)) | (v << 8) | (p->font.tpage << 16);
    q->uv2 = u | ((v + (p->font.h - 1)) << 8);
    q->uv3 = (u + (p->font.w - 1)) | ((v + (p->font.h - 1)) << 8);
    q->rgb = p->font.r | (p->font.g << 8) | (p->font.b << 16);
    if (p->font.tween == 1 && p->font.t < p->font.t0)
        return 0;
    if (p->font.tween == 1 && p->font.t < p->font.t1) {
        q->xy0 = ((p->font.y + p->font.h * p->font.sy / 2 * (p->font.t1 - p->font.t) / (p->font.t1 - p->font.t0)) << 16) | (unsigned short)p->font.x;
        q->xy1 = ((p->font.y + p->font.h * p->font.sy / 2 * (p->font.t1 - p->font.t) / (p->font.t1 - p->font.t0)) << 16) | ((p->font.x + (p->font.w - 1)) & 0xFFFF);
        q->xy2 = ((p->font.y + p->font.h * p->font.sy / 2 * (p->font.t1 - p->font.t) / (p->font.t1 - p->font.t0) + (p->font.h - 1) * p->font.sy * (p->font.t - p->font.t0) / (p->font.t1 - p->font.t0)) << 16) | (unsigned short)p->font.x;
        q->xy3 = ((p->font.y + p->font.h * p->font.sy / 2 * (p->font.t1 - p->font.t) / (p->font.t1 - p->font.t0) + (p->font.h - 1) * p->font.sy * (p->font.t - p->font.t0) / (p->font.t1 - p->font.t0)) << 16) | ((p->font.x + (p->font.w - 1)) & 0xFFFF);
    } else {
        q->xy0 = (p->font.y << 16) | (unsigned short)p->font.x;
        q->xy1 = (p->font.y << 16) | ((p->font.x + (p->font.w - 1)) & 0xFFFF);
        q->xy2 = ((p->font.y + (p->font.h - 1) * p->font.sy) << 16) | (unsigned short)p->font.x;
        q->xy3 = ((p->font.y + (p->font.h - 1) * p->font.sy) << 16) | ((p->font.x + (p->font.w - 1)) & 0xFFFF);
    }
    setlen(q, 9);
    setcode(q, 0x2C);
    setSemiTrans(q, FONT.abe);
    q->tag = *FONT.ot | 0x09000000;
    *FONT.ot = (u_long)q << 8 >> 8;
    if (FONT.prop)
        FONT.x += FONT.widths[c];
    else
        FONT.x += FONT.w + 1;
    OVL2_QCUR++;
}

void drawOverlaySpriteText(int a0, int a1, unsigned char *s)
{
    int i;
    char *p;
    int n;
    unsigned char *q;

    SetDrawMode(*(void **)(menuText + 0x8000 + 0x28C8), 0, 0, 0, 0);
    addPrim(FONT.ot, *(u_long **)(menuText + 0x8000 + 0x28C8));
    *(char **)(menuText + 0x8000 + 0x28C8) += 0xC;
    for (i = 0; i < FONT.textLength; i++) {
        q = s + i;
        if (*q == 10) {
            *(unsigned short *)(menuText + 0x8000 + 0x28E4) = *(unsigned short *)(menuText + 0x8000 + 0x28E8);
            *(unsigned short *)(menuText + 0x8000 + 0x28E6) += FONT.h * FONT.sy;
        } else if (*q == 9) {
            *(unsigned short *)(menuText + 0x8000 + 0x28E4) = *(unsigned short *)(menuText + 0x8000 + 0x28E8);
        } else if (*q == 0x20) {
            p = menuText + 0x8000;
            if (((OverlayFontView *)p)->font.prop)
                *(unsigned short *)(p + 0x28E4) += ((OverlayFontView *)p)->font.spaceWidth;
            else {
                n = ((OverlayFontView *)p)->font.w + 1;
                *(unsigned short *)(p + 0x28E4) += n;
            }
        } else {
            drawSpriteGlyph(*q);
        }
    }
    SetDrawMode(*(void **)(menuText + 0x8000 + 0x28C8), 0, 0, FONT.tpage, 0);
    addPrim(FONT.ot, *(u_long **)(menuText + 0x8000 + 0x28C8));
    *(char **)(menuText + 0x8000 + 0x28C8) += 0xC;
}

void drawOverlayQuadText(int a0, int a1, unsigned char *s)
{
    int i;
    char *p;
    int n;
    unsigned char *q;

    for (i = 0; i < FONT.textLength; i++) {
        q = s + i;
        if (*q == 10) {
            *(unsigned short *)(menuText + 0x8000 + 0x28E4) = *(unsigned short *)(menuText + 0x8000 + 0x28E8);
            *(unsigned short *)(menuText + 0x8000 + 0x28E6) += FONT.h * FONT.sy;
        } else if (*q == 9) {
            *(unsigned short *)(menuText + 0x8000 + 0x28E4) = *(unsigned short *)(menuText + 0x8000 + 0x28E8);
        } else if (*q == 0x20) {
            p = menuText + 0x8000;
            if (((OverlayFontView *)p)->font.prop)
                *(unsigned short *)(p + 0x28E4) += ((OverlayFontView *)p)->font.spaceWidth;
            else {
                n = ((OverlayFontView *)p)->font.w + 1;
                *(unsigned short *)(p + 0x28E4) += n;
            }
        } else {
            drawQuadGlyph(*q);
        }
    }
}

void drawOverlayString(char *s)
{
    OverlayFontView *p = FONT_VIEW;
    p->font.textLength = strlen(s);
    drawOverlaySpriteText(FONT.x, FONT.y, (unsigned char *)s);
}

void printOverlayQuadText(const char *fmt, ...)
{
    char buf[0x200];
    int t;
    char *p;

    t = formatTextBuffer(buf, fmt, (char *)&fmt + 4);
    p = menuText + 0x8000;
    ((OverlayFontView *)p)->font.textLength = t;
    drawOverlayQuadText(((OverlayFontView *)p)->font.x, ((OverlayFontView *)p)->font.y, buf);
}

void printZeroFilledOverlayQuadText(char *fmt, ...)
{
    char buf[0x200];
    int i;

    FONT.textLength = formatTextBuffer(buf, fmt, (char *)&fmt + 4);
    i = 0;
    if (FONT.textLength > 0) {
        do {
            if (buf[i] == 0x20) {
                buf[i] = 0x30;
            }
            i++;
        } while (i < FONT.textLength);
    }
    drawOverlayQuadText(FONT.x,
                  FONT.y, buf);
}

typedef struct { u8 x, y, color, active; } ReplayMarker;
typedef struct { char label[40]; u8 id, value; u8 pad[2]; } MenuEntry;
typedef struct {
    u8 mode, next;
    s16 time;
    u8 pad[12];
    ReplayMarker markers[64];
    MenuEntry first[8], second[8];
    u8 countA, countB, finished, pad3D3;
    u16 ticks;
} MenuLists;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(DebriefLabelText) == 0x180, "label pool");
_Static_assert(sizeof(MenuEntry) == 44, "debrief row");
_Static_assert(__builtin_offsetof(MenuLists, first) == 0x110, "first list");
_Static_assert(__builtin_offsetof(MenuLists, ticks) == 0x3D4, "timer");
#endif

#define LISTS ((MenuLists *)menuLists)
#define REPLAY ((ReplayData *)menuReplay)

POLY_FT4 *drawDebriefMap(POLY_FT4 *p)
{
    POLY_FT4 *q;
    int a, b, y;

    a = REPLAY->path[LISTS->time / 4][0];
    b = REPLAY->path[LISTS->time / 4][1];
    y = (0xFF - b) * 2;
    q = p;
    p++;
    setPolyFT4(q);
    setUVWH(q, 0, 0, 0x80, 0x40);
    q->r0 = 0x80;
    q->g0 = 0x80;
    q->b0 = 0x80;
    q->tpage = 0x1F;
    q->clut = 0x603C;
    setXYWH(q, 0x54 - a, 0xBE - y, 0x100, 0x100);
    addPrim(*(u_long **)((char *)menuGraphics + 8), q);
    q = p;
    p++;
    setPolyFT4(q);
    setUVWH(q, 0, 0x40, 0x80, 0x40);
    q->r0 = 0x80;
    q->g0 = 0x80;
    q->b0 = 0x80;
    q->tpage = 0x1F;
    q->clut = 0x603C;
    setXYWH(q, 0x54 - a, 0x1BE - y, 0x100, 0x100);
    addPrim(*(u_long **)((char *)menuGraphics + 8), q);
    return p;
}

#define TRAIL_INDEX(age) (LISTS->time / 4 - (age))

/* Draw the last 40 replay segments, fading toward the oldest sample. */
int drawDebriefTrail(int cursor)
{
    LINE_G2 *line;
    DR_MODE *mode;
    int i;
    short bx, by;
    short x0, y0, x1, y1;
    short c0, c1;

    bx = REPLAY->path[LISTS->time / 4][0];
    by = 255 - REPLAY->path[LISTS->time / 4][1];

    for (i = 0; i < 40; i++) {
        if (TRAIL_INDEX(i) > 0 && TRAIL_INDEX(i) < REPLAY->samples) {
            x0 = REPLAY->path[TRAIL_INDEX(i)][0] - bx + 0x53;
            y0 = ((255 - REPLAY->path[TRAIL_INDEX(i)][1]) - by) * 2 + 0xC0;
            x1 = REPLAY->path[TRAIL_INDEX(i) - 1][0] - bx + 0x53;
            y1 = ((255 - REPLAY->path[TRAIL_INDEX(i) - 1][1]) - by) * 2 + 0xC0;

            line = (LINE_G2 *)cursor;
            cursor += sizeof(LINE_G2);
            c0 = 128 - i * 2;
            c1 = 128 - (i + 1) * 2;
            setLineG2(line);
            setSemiTrans(line, 1);
            line->r0 = c0;
            line->g0 = c0;
            line->b0 = c0;
            line->r1 = c1;
            line->g1 = c1;
            line->b1 = c1;
            line->x0 = x0;
            line->y0 = y0;
            line->x1 = x1;
            line->y1 = y1;
            addPrim(OVL2_GS->activeOrderingTable, line);
        }
    }

    mode = (DR_MODE *)cursor;
    cursor += sizeof(DR_MODE);
    SetDrawMode(mode, 0, 0, 0x20, 0);
    addPrim(OVL2_GS->activeOrderingTable, mode);
    return cursor;
}

#undef TRAIL_INDEX

int stepDebriefEvents(void)
{
    ReplayEvent *event;
    ReplayMarker *marker;
    int i, kind, found;
    u8 id;

    if (LISTS->next >= REPLAY->count)
        return 0;
    event = &REPLAY->events[LISTS->next];
    marker = &LISTS->markers[LISTS->next];
    id = event->id;
    if (id < 48)
        kind = 1;
    else if ((unsigned)(id - 0x70) < 5)
        kind = 2;
    else
        kind = 0;
    while (event->time <= LISTS->time && LISTS->next < REPLAY->count) {
        marker->active = 1;
        marker->x = event->x;
        marker->y = event->y;
        marker->color = event->color;
        LISTS->next++;
        found = 0;
        if (kind == 1) {
            for (i = 0; i < LISTS->countA; i++) {
                if (LISTS->first[i].id == event->id) {
                    found = 1;
                    LISTS->first[i].value++;
                    break;
                }
            }
            if (!found) {
                LISTS->first[i].id = event->id;
                strcpy(LISTS->first[i].label, debriefUnitLabels[event->id]);
                LISTS->first[i].value = 1;
                LISTS->countA++;
            }
            playGameSample(0x2E);
        } else if (kind == 2) {
            for (i = 0; i < LISTS->countB; i++) {
                if (LISTS->second[i].id == event->id) {
                    found = 1;
                    LISTS->second[i].value++;
                    break;
                }
            }
            if (!found) {
                LISTS->second[i].id = event->id;
                strcpy(LISTS->second[i].label, debriefTargetLabels[event->id - 0x70]);
                LISTS->second[i].value = 1;
                LISTS->countB++;
            }
            playGameSample(0x2F);
        }
        if (LISTS->next == REPLAY->count)
            break;
        event = &REPLAY->events[LISTS->next];
        marker = &LISTS->markers[LISTS->next];
        id = event->id;
        if (id < 48)
            kind = 1;
        else if ((unsigned)(id - 0x70) < 5)
            kind = 2;
        else
            kind = 0;
    }
    return 1;
}

/* recordDebriefEvent supplies colors 0 through 4. The byte shifts below
 * intentionally wrap before the second diagonal. */
void *drawDebriefMarkers(void *p)
{
    Ovl2PrimSrc2 line;
    DrawModeSrc mode;
    int i, x, y;
    short px, py;
    ReplayMarker *m;

    px = REPLAY->path[LISTS->time / 4][0];
    py = 255 - REPLAY->path[LISTS->time / 4][1];
    for (i = 0; i < 64; i++) {
        m = &LISTS->markers[i];
        if (!m->active)
            return p;
        x = m->x - px;
        y = ((255 - m->y) - py) * 2;
        mode.dfe = 0;
        mode.dtd = 0;
        mode.tp = 0;
        mode.abr = 0;
        mode.x = 0;
        mode.y = 0;
        p = emitMenuDrawMode(&mode, p, OVL2_GS->activeOrderingTable);
        if (m->color == 0) {
            line.r = 255;
            line.g = 255;
            line.b = 255;
        }
        if (m->color == 1) {
            line.r = 0;
            line.g = 0;
            line.b = 255;
        }
        if (m->color == 2) {
            line.r = 0;
            line.g = 0;
            line.b = 0;
        }
        if (m->color == 3) {
            line.r = 255;
            line.g = 255;
            line.b = 0;
        }
        if (m->color == 4) {
            line.r = 255;
            line.g = 0;
            line.b = 0;
        }
        line.abe = 1;
        line.x0 = x + 80;
        line.y0 = y + 184;
        line.x1 = x + 88;
        line.y1 = y + 200;
        p = emitMenuLinePacket(&line, p, OVL2_GS->activeOrderingTable);
        line.x0 = x + 78;
        line.x1 = x + 86;
        p = emitMenuLinePacket(&line, p, OVL2_GS->activeOrderingTable);
        line.r <<= 1;
        line.g <<= 1;
        line.b <<= 1;
        line.x0 = x + 79;
        line.x1 = x + 87;
        p = emitMenuLinePacket(&line, p, OVL2_GS->activeOrderingTable);
        line.abe = 1;
        line.r >>= 1;
        line.g >>= 1;
        line.b >>= 1;
        line.x0 = x + 80;
        line.y0 = y + 200;
        line.x1 = x + 88;
        line.y1 = y + 184;
        p = emitMenuLinePacket(&line, p, OVL2_GS->activeOrderingTable);
        line.x0 = x + 78;
        line.x1 = x + 86;
        p = emitMenuLinePacket(&line, p, OVL2_GS->activeOrderingTable);
        line.abe = 1;
        line.r <<= 1;
        line.g <<= 1;
        line.b <<= 1;
        line.x0 = x + 79;
        line.x1 = x + 87;
        p = emitMenuLinePacket(&line, p, OVL2_GS->activeOrderingTable);
        mode.abr = 0;
        p = emitMenuDrawMode(&mode, p, OVL2_GS->activeOrderingTable);
    }
    return p;
}

#undef REPLAY

void drawDebriefEventCounts(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        if (LISTS->first[i].value == 0)
            break;
        setOverlayTextPosition(0xB2, i * 0x16 + 0x36);
        printOverlayQuadText(LISTS->first[i].label);
        setOverlayTextPosition(0x10E, i * 0x16 + 0x3B);
        printZeroFilledOverlayQuadText("%2d\n", LISTS->first[i].value);
    }
    for (i = 0; i < 8; i++) {
        if (LISTS->second[i].value == 0)
            break;
        setOverlayTextPosition(0xB2, i * 0x16 + 0xD8);
        printOverlayQuadText(LISTS->second[i].label);
        setOverlayTextPosition(0x10E, i * 0x16 + 0xDF);
        printZeroFilledOverlayQuadText("%2d\n", LISTS->second[i].value);
    }
}
#undef LISTS

void drawMenuTimer(void)
{
    u8 fraction;
    int ticks;
    short seconds;
    unsigned char *p;

    ticks = ((GameDisplayState *)gameDisplayState)->replay.frames.ticks;
    p = menuLists;
    if (p[0] == 0)
        fraction = 0;
    else if (((MenuLists *)p)->time < ticks / 30)
        fraction = func_800ADD48() % 30 + 30;
    else
        fraction = (ticks % 30 * 100) / 30;
    setOverlayTextPosition(30, 0x153);
    seconds = *(unsigned short *)(menuLists + 2);
    printZeroFilledOverlayQuadText("%2d:%2d@%2d", (short)((short)(seconds / 60) % 60), (short)(seconds % 60), fraction & 0xFF);
}

void stepDebriefMode(void)
{
    MenuLists *s = (MenuLists *)menuLists;
    short h;

    h = s->ticks + 1;
    s->ticks = h;
    if (h < debriefDurations[s->mode])
        return;
    if (s->mode == 0)
        s->mode = s->mode + 1;
    else
        s->finished = 1;
    ((MenuLists *)menuLists)->ticks = 0;
}

int advanceDebriefTime(void)
{
    unsigned char *p;
    short *s;

    p = menuLists;
    if (*p != 0) {
        s = (short *)(p + 2);
        if (*s < (unsigned short)(((GameDisplayState *)gameDisplayState)->replay.frames.ticks / 30U)) {
            goto inc; /* FAKE(goto): the increment sits after the return */
        }
    }
    return 0;
inc:
    (*s)++;
}

void drawDebriefModeLabel(void)
{
    setOverlayTextPosition(10, 0x14A);
    printOverlayQuadText("RMODE : %d\n", *menuLists);
}

void initDebriefMarkers(void)
{
    int i;

    i = 0;
    menuReplay = (char *)&((GameDisplayState *)gameDisplayState)->replay;
    do {
        ((MenuLists *)menuLists)->markers[i].active = 0;
        i++;
    } while (i < 0x40);
}

int checkFiveMissionRanks(int a0)
{
    char *p = gameDisplayState + 0x95C;

    if (OVL2_CX->menuEntryMode != 1)
        return 0;
    if (!(p[0x2E2] || p[0x31E] || p[0x35A] || p[0x396] || a0 == 0x22))
        return 0;
    if (!(p[0x2E7] || p[0x323] || p[0x35F] || p[0x39B] || a0 == 0x27))
        return 0;
    if (!(p[0x2D2] || p[0x30E] || p[0x34A] || p[0x386] || a0 == 0x12))
        return 0;
    if (!(p[0x2F5] || p[0x331] || p[0x36D] || p[0x3A9] || a0 == 0x35))
        return 0;
    if (!p[0x2F0] && !p[0x32C] && !p[0x368] && !p[0x3A4] && a0 != 0x30)
        return 0;
    return 1;
}
