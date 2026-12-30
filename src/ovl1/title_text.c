#include "ovl1/title_display.h"

void getMenuTextCursor(short *a0, short *a1)
{
    void **p = (void **)&menuTextState;

    *a0 = ((MenuTextState *)*p)->cursorX;
    *a1 = ((MenuTextState *)*p)->cursorY;
}

void initMenuText(void)
{
    s32 i;
    s32 j;

    menuTextState = (MenuTextState *)allocResidentBytes(0x4C);
    for (i = 0; i < 2; i++) {
        menuTextState->packetBuffers[i] = (POLY_FT4 *)allocResidentBytes(1000 * sizeof(POLY_FT4));
        menuTextState->orderingTables[i] = (void *)allocResidentBytes(4);
        menuTextState->packetCursor = menuTextState->packetBuffers[i];
        menuTextState->semiTransparent = 0;
        menuTextState->blendMode = 0;
        selectMenuFont(4);
        for (j = 0; j < 1000; j++) {
            setPolyFT4(menuTextState->packetCursor);
            menuTextState->packetCursor++;
        }
    }
    menuTextState->formattedByteCount = 0;
    menuTextState->revealMode = 0;
    setMenuTextOrigin(10, 0xC8);
    setMenuTextColor(0x80, 0x80, 0x80);
}

void beginMenuText(u_long *ot)
{
    menuTextState->packetCursor = menuTextState->packetBuffers[gameDisplayState->displayBufferIndex];
    menuTextState->activeOrderingTable = menuTextState->orderingTables[gameDisplayState->displayBufferIndex];
    ClearOTagR(menuTextState->activeOrderingTable, 1);
    addPrim(ot, menuTextState->activeOrderingTable);
}

s32 appendMenuTextGlyph(u8 ch)
{
    u8 idx;
    s32 row, col;
    s16 u;
    u8 v;

    idx = ch - menuTextState->firstChar;
    row = idx / menuTextState->glyphsPerRow;
    col = idx % menuTextState->glyphsPerRow;
    u = col * menuTextState->cellWidth + menuTextState->textureX % 64 * 4;
    v = row * menuTextState->cellHeight;
    v += menuTextState->textureY % 256;
    setUVWH(menuTextState->packetCursor, u, v, menuTextState->cellWidth - 1, menuTextState->cellHeight - 1);
    setSemiTrans(menuTextState->packetCursor, menuTextState->semiTransparent);
    menuTextState->packetCursor->r0 = menuTextState->red;
    menuTextState->packetCursor->g0 = menuTextState->green;
    menuTextState->packetCursor->b0 = menuTextState->blue;
    {
        MenuTextState *t = menuTextState;

        t->packetCursor->tpage = getTPage(0, t->blendMode, t->textureX, t->textureY);
        t->packetCursor->clut = t->clut;
        if (t->revealMode == 1) {
            if (t->revealTick < t->revealStartTick) {
                return 0;
            }
            if (t->revealTick < t->revealEndTick) {
                setXYWH(t->packetCursor, t->cursorX,
                        t->cursorY + t->cellHeight * t->verticalScale / 2 * (t->revealEndTick - t->revealTick) / (t->revealEndTick - t->revealStartTick),
                        t->cellWidth - 1,
                        (t->cellHeight - 1) * t->verticalScale * (t->revealTick - t->revealStartTick) / (t->revealEndTick - t->revealStartTick));
            } else {
                setXYWH(t->packetCursor, t->cursorX, t->cursorY, t->cellWidth - 1, (t->cellHeight - 1) * t->verticalScale);
            }
        } else {
            setXYWH(t->packetCursor, t->cursorX, t->cursorY, t->cellWidth - 1, (t->cellHeight - 1) * t->verticalScale);
        }
    }
    {
        MenuTextState *t = menuTextState;

        addPrim(t->activeOrderingTable, t->packetCursor);
        if (t->proportional) {
            t->cursorX += t->glyphAdvances[idx];
        } else {
            t->cursorX += t->cellWidth;
        }
    }
    menuTextState->packetCursor++;
    /* no value on this path: retail sets v0 only for the clipped glyph, and the caller reads neither */
}

void drawMenuTextBuffer(u8 *str)
{
    s32 i;

    for (i = 0; i < menuTextState->formattedByteCount; i++) {
        if (str[i] == 10) {
            menuTextState->cursorX = menuTextState->originX;
            menuTextState->cursorY += menuTextState->cellHeight * menuTextState->verticalScale;
        } else if (str[i] == 9) {
            menuTextState->cursorX = menuTextState->originX;
        } else if (str[i] == 32) {
            MenuTextState *t = menuTextState;
            s32 w;

            if (t->proportional) {
                w = t->spaceAdvance;
            } else {
                w = t->cellWidth;
            }
            w &= 0xFF; /* FAKE(expr): a mask that changes nothing puts the width in v1 and the state pointer in a0 */
            t->cursorX += w;
        } else {
            appendMenuTextGlyph(str[i]);
        }
    }
}

void printMenuText(__builtin_va_alist)
    char *__builtin_va_alist;
{
    char buf[512];

    menuTextState->formattedByteCount = formatTextBuffer(buf, __builtin_va_alist, (void *)(&__builtin_va_alist + 1));
    drawMenuTextBuffer(buf);
}

s32 readMenuFileIntoArena(char *pathPrefix, char *pathSuffix, s32 byteCount, s32 *readResult)
{
    char buf[0x50];
    char *p;
    void *ret;
    s32 q;

    strcpy(buf, pathPrefix);
    p = buf + strlen(pathPrefix);
    strcpy(p, pathSuffix);
    ret = allocResidentBytes(byteCount);
    q = open(buf, 1);
    if (q != -1) {
        *readResult = read(q, ret, byteCount);
    } else {
        *readResult = q;
        ret = 0;
    }
    close(q);
    return (s32)ret;
}

int uploadTitleMenuTimList(int *list)
{
    int *scratch = allocResidentBytes(0x30000);
    int count = *list;
    int *source;
    int **items;

    if (count == 0x1A7A6C55) {
        decodeUlz(list, scratch);
        source = scratch;
        count = *scratch;
    } else {
        source = list;
    }
    items = relocateOffsetList(source, count);
    {
        /* FAKE(asm): jpn1 relocateOffsetList leaves its final loop count in
         * a1. Capture it after the call, alongside the list returned in v0. */
        register s32 relocatedCount __asm__("$5");
        __asm__ volatile("" : "=r"(relocatedCount) : "r"(items));
        uploadTimList(items, relocatedCount);
    }
    DrawSync(0);
    setResidentArenaCursor((u32)scratch);
    return 1;
}

void uploadMenuTimList(int *list)
{
    int n;
    int scratch;
    int **items;
    int *e;
    int i;

    n = *list;
    scratch = (int)allocResidentBytes(0x10000);
    items = relocateOffsetList(list, *list);
    for (i = 0; i < n; i++) {
        e = items[i];
        if (*e == 0x1A7A6C55) {
            decodeUlz(e, (void *)scratch);
            e = (int *)scratch;
        }
        uploadTim(e);
        DrawSync(0);
    }
    setResidentArenaCursor(scratch);
}

void uploadTitleMenuTim(s32 timAddress)
{
    s32 r;

    r = (s32)allocResidentBytes(0x10000);
    if (*(s32 *)timAddress == 0x1A7A6C55)
    {
        decodeUlz((void *)timAddress, (void *)r);
        uploadTim((void *)r);
    }
    else
    {
        uploadTim((void *)timAddress);
    }
    DrawSync(0);
    setResidentArenaCursor(r);
}

void uploadTitleMenuTimAt(void *a0, short a1, short a2, short a3, short a4)
{
    int x;

    x = (s32)allocResidentBytes(0x10000);
    if (*(int *)a0 == 0x1A7A6C55)
    {
        decodeUlz(a0, (void *)x);
        a0 = (void *)x;
        uploadTimAt(a0, a1, a2, a3, a4);
    }
    else
    {
        uploadTimAt(a0, a1, a2, a3, a4);
    }
    DrawSync(0);
    setResidentArenaCursor(x);
}

void uploadMenuTimPalette(s32 *src, s32 *saved, s32 *gray)
{
    RECT rect;
    s32 scratch;
    s32 *tim;
    int i;

    rect.x = 0x1B0;
    rect.y = 0x38;
    rect.w = 0x10;
    rect.h = 8;
    scratch = (int)allocResidentBytes(0x10000);
    if (*src == 0x1A7A6C55) {
        decodeUlz(src, (void *)scratch);
        tim = (s32 *)scratch;
        uploadTim(tim);
    } else {
        uploadTim(src);
        tim = src;
    }
    for (i = 0; i < 8; i++) {
        saved[i] = tim[i + 5];
        gray[i] = 0xCE73CE73;
    }
    LoadImage(&rect, (u_long *)gray);
    DrawSync(0);
    setResidentArenaCursor(scratch);
}

void titleMenuCallbackNoOp(void) {
}

typedef struct {
    u8 dfe, dtd, tp, abr;
    u16 x, y;
} DrawModeArgs;

DR_MODE *appendMenuDrawMode(DrawModeArgs *src, DR_MODE *buf, u_long *ot)
{
    DR_MODE *p = buf++;

    SetDrawMode(p, src->dfe, src->dtd,
                  ((src->tp & 3) << 7) | ((src->abr & 3) << 5)
                  | (s16)((s16)(src->y & 0x100) >> 4)
                  | ((src->x & 0x3FF) >> 6)
                  | ((s16)(src->y & 0x200) << 2), 0);
    addPrim(ot, p);
    return buf;
}

void *emitTitleMenuLine(LineQ *q, void *p, u_long *ot)
{
    LINE_F2 *l;

    l = (LINE_F2 *)p;
    p = (char *)p + sizeof(LINE_F2);
    setLineF2(l);
    setSemiTrans(l, q->semi);
    l->r0 = q->r;
    l->g0 = q->g;
    l->b0 = q->b;
    l->x0 = q->x0;
    l->y0 = q->y0;
    l->x1 = q->x1;
    l->y1 = q->y1;
    addPrim(ot, l);
    return p;
}

void *emitTitleMenuLinePair(LineQ *q, void *p, u_long *ot)
{
    void *r;

    r = emitTitleMenuLine(q, p, ot);
    q->y0 = (u16)q->y0 + 1;
    q->y1 = (u16)q->y1 + 1;
    return emitTitleMenuLine(q, r, ot);
}

u8 *emitTitleMenuThreePointLine(u8 *src, u8 *dest, u32 *ot)
{
    u8 *p;
    u32 v;

    p = dest;
    dest += 0x18;
    p[3] = 5;
    p[7] = 0x48;
    *(u32 *)(p + 0x14) = 0x55555555;
    if (src[0xF])
    {
        p[7] |= 2;
    }
    else
    {
        p[7] &= 0xFD;
    }
    v = *(u32 *)p;
    p[4] = src[0xC];
    p[5] = src[0xD];
    p[6] = src[0xE];
    *(u16 *)(p + 0x8) = *(u16 *)(src + 0x0);
    *(u16 *)(p + 0xA) = *(u16 *)(src + 0x2);
    *(u16 *)(p + 0xC) = *(u16 *)(src + 0x4);
    *(u16 *)(p + 0xE) = *(u16 *)(src + 0x6);
    *(u16 *)(p + 0x10) = *(u16 *)(src + 0x8);
    *(u16 *)(p + 0x12) = *(u16 *)(src + 0xA);
    *(u32 *)p = (v & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)p & 0xFFFFFF);
    return dest;
}

u8 *emitTitleMenuThreePointLinePair(s16 *src, u8 *dest, u32 *ot)
{
    u8 *next;

    next = emitTitleMenuThreePointLine((u8 *)src, dest, ot);
    src[1]++;
    src[3]++;
    src[5]++;
    return emitTitleMenuThreePointLine((u8 *)src, next, ot);
}

LINE_F4 *emitTitleMenuFourPointLine(Quad *q, LINE_F4 *p, u_long *ot)
{
    LINE_F4 *line = p;
    p++;
    setLineF4(line);
    setSemiTrans(line, q->semi);
    line->r0 = q->r;
    line->g0 = q->g;
    line->b0 = q->b;
    line->x0 = q->x0;
    line->y0 = q->y0;
    line->x1 = q->x1;
    line->y1 = q->y1;
    line->x2 = q->x2;
    line->y2 = q->y2;
    line->x3 = q->x3;
    line->y3 = q->y3;
    addPrim(ot, line);
    return p;
}

LINE_F4 *emitTitleMenuFourPointLinePair(Quad *q, LINE_F4 *p, u_long *ot)
{
    LINE_F4 *next;

    next = emitTitleMenuFourPointLine(q, p, ot);
    q->y0++;
    q->y1++;
    q->y2++;
    return emitTitleMenuFourPointLine(q, next, ot);
}

TILE *drawMenuBox(MenuBox *q, TILE *p, u_long *ot)
{
    TILE *tile = p;
    p++;
    setTile(tile);
    setSemiTrans(tile, q->semi);
    tile->r0 = q->r;
    tile->g0 = q->g;
    tile->b0 = q->b;
    tile->x0 = q->x;
    tile->y0 = q->y;
    tile->w = q->w;
    tile->h = q->h;
    addPrim(ot, tile);
    return p;
}

POLY_G4 *emitTitleMenuGouraudQuad(GQuad *q, POLY_G4 *p, u_long *ot)
{
    POLY_G4 *poly = p;
    p++;
    setPolyG4(poly);
    setSemiTrans(poly, q->semi);
    poly->r0 = q->r0;
    poly->g0 = q->g0;
    poly->b0 = q->b0;
    poly->r1 = q->r1;
    poly->g1 = q->g1;
    poly->b1 = q->b1;
    poly->r2 = q->r2;
    poly->g2 = q->g2;
    poly->b2 = q->b2;
    poly->r3 = q->r3;
    poly->g3 = q->g3;
    poly->b3 = q->b3;
    poly->x0 = q->x0;
    poly->y0 = q->y0;
    poly->x1 = q->x1;
    poly->y1 = q->y1;
    poly->x2 = q->x2;
    poly->y2 = q->y2;
    poly->x3 = q->x3;
    poly->y3 = q->y3;
    addPrim(ot, poly);
    return p;
}

POLY_G3 *emitTitleMenuGouraudTriangle(GQuad *q, POLY_G3 *p, u_long *ot)
{
    POLY_G3 *poly = p;
    p++;
    setPolyG3(poly);
    setSemiTrans(poly, q->semi);
    poly->r0 = q->r0;
    poly->g0 = q->g0;
    poly->b0 = q->b0;
    poly->r1 = q->r1;
    poly->g1 = q->g1;
    poly->b1 = q->b1;
    poly->r2 = q->r2;
    poly->g2 = q->g2;
    poly->b2 = q->b2;
    poly->x0 = q->x0;
    poly->y0 = q->y0;
    poly->x1 = q->x1;
    poly->y1 = q->y1;
    poly->x2 = q->x2;
    poly->y2 = q->y2;
    addPrim(ot, poly);
    return p;
}

POLY_FT4 *emitTitleMenuTexturedQuad(TitleTextQuad *q, POLY_FT4 *p, u_long *ot)
{
    POLY_FT4 *poly = p;
    p++;
    setPolyFT4(poly);
    setSemiTrans(poly, q->semi);
    poly->r0 = q->r;
    poly->g0 = q->g;
    poly->b0 = q->b;
    poly->x0 = q->x0;
    poly->y0 = q->y0;
    poly->x1 = q->x1;
    poly->y1 = q->y1;
    poly->x2 = q->x2;
    poly->y2 = q->y2;
    poly->x3 = q->x3;
    poly->y3 = q->y3;
    poly->u0 = (q->u % 64) * 4;
    poly->v0 = q->v % 256;
    poly->u1 = q->w + ((q->u % 64) * 4);
    poly->v1 = q->v % 256;
    poly->u2 = (q->u % 64) * 4;
    poly->v2 = (q->v % 256) + q->h;
    poly->u3 = q->w + ((q->u % 64) * 4);
    poly->v3 = (q->v % 256) + q->h;
    poly->tpage = getTPage(0, q->abr, q->u, q->v);
    poly->clut = getClut(q->cx, q->cy);
    addPrim(ot, poly);
    return p;
}

/* The textured quad of emitTitleMenuTexturedQuad as this function fills it: the size as two halfwords. */
typedef struct {
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
    u8 r, g, b, semi;
    char pad14[3];
    u8 abr;
    char pad18[8];
    s16 u, v;
    s16 w, h;
    u16 cx, cy;
} Quad800D9A08;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(Quad800D9A08, semi) == 0x13, "rotating quad blend flag");
_Static_assert(__builtin_offsetof(Quad800D9A08, cy) == 0x2A, "rotating quad palette row");
#endif

/* A point (px, py) turned by the angle a; x is halved for the screen's pixel shape. */
#define TURN_X(a, px, py) ((rcos(a) * (px) / 4096 + rsin(a) * (py) / 4096) / 2)
#define TURN_Y(a, px, py) (-rsin(a) * (px) / 4096 + rcos(a) * (py) / 4096)

POLY_FT4 *queueCounterRotatingTitleMenuQuads(s16 x, s16 y, s32 angle, POLY_FT4 *p)
{
    Quad800D9A08 q;
    u_long *ot;

    ot = getMenuOrderingTable();
    q.u = 0x2E3;
    q.v = 0x94;
    q.w = 7;
    q.h = 15;
    q.cx = 0x180;
    q.cy = 10;
    q.r = 0x80;
    q.g = 0x80;
    q.b = 0x80;
    q.semi = 0;
    q.abr = 0;
    q.x0 = x + TURN_X(angle, -7, -7);
    q.y0 = y + TURN_Y(angle, -7, -7);
    q.x1 = x + TURN_X(angle, 7, -7);
    q.y1 = y + TURN_Y(angle, 7, -7);
    q.x2 = x + TURN_X(angle, -7, 7);
    q.y2 = y + TURN_Y(angle, -7, 7);
    q.x3 = x + TURN_X(angle, 7, 7);
    q.y3 = y + TURN_Y(angle, 7, 7);
    p = emitTitleMenuTexturedQuad((TitleTextQuad *)&q, p, ot);
    q.u = 0x2E2;
    q.v = 0xA4;
    q.w = 13;
    q.h = 27;
    q.x0 = x + TURN_X(-angle, -13, -13);
    q.y0 = y + TURN_Y(-angle, -13, -13);
    q.x1 = x + TURN_X(-angle, 13, -13);
    q.y1 = y + TURN_Y(-angle, 13, -13);
    q.x2 = x + TURN_X(-angle, -13, 13);
    q.y2 = y + TURN_Y(-angle, -13, 13);
    q.x3 = x + TURN_X(-angle, 13, 13);
    q.y3 = y + TURN_Y(-angle, 13, 13);
    return emitTitleMenuTexturedQuad((TitleTextQuad *)&q, p, ot);
}
