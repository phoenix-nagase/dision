#include "ovl1/title_display.h"

const RECT menuCaptureRect = {0, 0, 320, 480};

const char menuDumpNameFormat[] = "sim:\\usr\\src\\t_dp%4d.tim";

void writeTitleMenuTimCapture(void *a0)
{
    RECT buf;
    char buf2[0x50];
    int *p = (int *)0x80200000;
    int handle;

    buf = menuCaptureRect;
    p[0] = 0x10;
    p[1] = 2;
    p[2] = 0x2580C;
    p[3] = 0;
    p[4] = 0x1E00140;
    buf.y = 0;
    StoreImage2(&buf, (u_long *)0x80200014);
    formatTextBuffer(buf2, menuDumpNameFormat, a0);
    handle = open(buf2, 0x202);
    write(handle, (int *)0x80200000, 0x4B014);
    close(handle);
}

/* The card format packs all 80 entries at +0x3EC into 20 bytes. */
void resetMenuRecords(void)
{
    u8 *base = (u8 *)gameDisplayState + 0x95C;
    int i;
    u8 *p;

    for (i = 179, p = base + i; i >= 0; i--, p--)
        p[0x43C] = 0;
    for (i = 79, p = base + i; i >= 0; i--, p--)
        p[0x3EC] = 0;
    for (i = 0; i < 60; i++) {
        MenuRecordBlock *q = (MenuRecordBlock *)base;

        q->bestRank[3][i] = 0;
        q->bestRank[2][i] = 0;
        q->bestRank[1][i] = 0;
        q->bestRank[0][i] = 0;
        q->lastRank[i] = 0;
        q->bestFrames[3][i] = 0xD2F0;
        q->bestFrames[2][i] = 0xD2F0;
        q->bestFrames[1][i] = 0xD2F0;
        q->bestFrames[0][i] = 0xD2F0;
        q->lastFrames[i] = 0xD2F0;
        q->lastDebriefEventCount[i] = 0;
        q->missionCrashes[i] = 0;
    }
    ((MenuRecordBlock *)base)->totalMissionFrames = 0;
    ((MenuRecordBlock *)base)->totalDebriefEvents = 0;
    ((MenuRecordBlock *)base)->totalCrashes = 0;
}

void initMenuAudio(void)
{
    MenuAudio *p;

    menuAudio = allocResidentBytes(sizeof(MenuAudio));
    p = menuAudio;
    p->fields[3] = 0x3FFF;
    p->fields[1] = 0;
    p->fields[2] = 0;
    p->fields[0] = 0;
    p->fields[4] = 0xFF;
    p->fields[5] = 0;
}

short *menuChannelSamples(int channel)
{
    int half;
    short *left, *right;
    short *result;

    half = SpuReadDecodedData(&menuAudio->samples, 5);
    SpuIsTransferCompleted(1);
    if (half == 0) {
        left = menuAudio->samples.cd_left + 100;
        right = menuAudio->samples.cd_right + 100;
    } else {
        left = menuAudio->samples.cd_left;
        right = menuAudio->samples.cd_right;
    }

    if (channel == 0)
        result = left;
    else if (channel == 1)
        result = right;
    else
        return (short *)1;
    return result;
}

int measureTitleMenuCdLevel(void)
{
    int sum0;
    int sum1;
    int i;
    short *p0;
    short *p1;

    sum0 = 0;
    sum1 = 0;
    p0 = menuChannelSamples(0);
    p1 = menuChannelSamples(1);

    for (i = 0; i < 100; i++)
    {
        sum0 += abs(*p0++);
        sum1 += abs(*p1++);
    }
    sum0 /= 100;
    sum1 /= 100;
    return (short)((sum0 + sum1) / 2);
}

void initMenuHistory(s32 offsetList)
{
    int i;

    menuHistory = (unsigned char *)allocResidentBytes(0xC);
    *(s32 *)(menuHistory + 8) = (s32)relocateOffsetList((char *)offsetList);
    for (i = 0; i < 8; i++)
        menuHistory[i] = 0;
    menuHistoryNoOp(i);
}

void menuHistoryNoOp(int unused)
{
    int i = 5;

    do {
        i--;
    } while (i >= 0);
}

void pushMenuHistoryCode(int c)
{
    unsigned char *p = menuHistory;
    int i = 7;

    do {
        p[i + 1] = p[i];
        i--;
    } while (i >= 0);

    p[0] = c;
    menuHistoryNoOp(c);
}

int getMenuDiscCheckResult(void)
{
    return menuDiscCheck->result;
}

void setMenuDiscCheckStage(s32 stage)
{
    menuDiscCheck->stage = stage;
}

int resetMenuDiscCheck(void)
{
    menuDiscCheck->retry = 0;
    menuDiscCheck->result = 0;
    return 1;
}

s32 checkMenuStageDisc(void)
{
    s32 r = getDiscStatus();
    s32 c;

    if (r == 0) {
        menuDiscCheck->result = 1;
        return 0;
    }
    c = menuStageDiscMask[menuDiscCheck->stage];
    if (c == 3 || r == 3) {
        menuDiscCheck->result = 0;
        return 2;
    }
    if (r == 4 || r == -1) {
        if (c == 1) {
            menuDiscCheck->result = menuDiscCheck->retry == 0 ? 2 : 4;
        }
        if (menuStageDiscMask[menuDiscCheck->stage] == 2) {
            menuDiscCheck->result = menuDiscCheck->retry == 0 ? 3 : 5;
        }
        beginCdStop();
        return 1;
    }
    if (r == 1) {
        if (c == 1) {
            menuDiscCheck->result = 6;
            return 2;
        }
        if (menuDiscCheck->retry == 0) {
            menuDiscCheck->result = 3;
        } else {
            menuDiscCheck->result = 5;
        }
        beginCdStop();
        return 1;
    }
    if (r == 2) {
        if (c == 2) {
            menuDiscCheck->result = 6;
            return 2;
        }
        if (menuDiscCheck->retry == 0) {
            menuDiscCheck->result = 2;
        } else {
            menuDiscCheck->result = 4;
        }
        beginCdStop();
        return 1;
    }
    return 0;
}

int waitForMenuDiscPhaseThree(void)
{
    return (getCdRecoveryPhase() ^ 3) == 0;
}

int resumeMenuDiscCheck(void)
{
    int a;

    a = getCdRecoveryPhase();
    if (a != 1)
        return 0;
    menuDiscCheck->result = a;
    menuDiscCheck->retry = a;
    return 4;
}

u_long *getMenuOrderingTable(void)
{
    return menuDrawContext->activeOrderingTable;
}

void setMenuSlot(int id, s16 a, s16 x, s16 y, s16 z)
{
    MenuDrawContext *p;
    if ((unsigned)id < 32) {
        p = menuDrawContext;
        p->pageSlots[id].mode = a;
        p->pageSlots[id].offsetX = x;
        p->pageSlots[id].offsetY = y;
        p->pageSlots[id].f8 = z;
    }
}

void resetMenuSlot(int a0)
{
    setMenuSlot(a0, 1, 0, 0, 0);
}

void reverseMenuSlot(int id)
{
    MenuDrawContext *d = menuDrawContext;
    int off = id * sizeof(*d->pageSlots);
    TitlePageSlot *p = (void *)(off + (unsigned)d->pageSlots);

    setMenuSlot(id, 2, p->offsetX, p->offsetY, (short)-p->f8);
}

s16 getMenuSlotMode(int idx)
{
    MenuDrawContext *d = menuDrawContext;
    return d->pageSlots[idx].mode;
}

void setMenuPageMask(s32 pageMask) {
    menuDrawContext->pageMask = pageMask;
}

void setMenuTransition(s32 idx, s32 a1, s32 a2, s32 a3)
{
    if ((u32)idx < 0x10) {
        menuDrawContext->transitionPhases[idx] = a1;
        if (a3 >= 0) {
            menuDrawContext->transitionLimits[idx] = a3;
        }
        if (a2 >= 0) {
            menuDrawContext->transitionTicks[idx] = a2;
        }
    }
}

s32 getMenuTransitionPhase(int idx)
{
    return menuDrawContext->transitionPhases[idx];
}

int getMenuTransitionTick(int i)
{
    return menuDrawContext->transitionTicks[i];
}

void stepMenuTransitions(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (menuDrawContext->transitionPhases[i] == 1) {
            if (menuDrawContext->transitionTicks[i] < menuDrawContext->transitionLimits[i])
                menuDrawContext->transitionTicks[i]++;
            else
                menuDrawContext->transitionPhases[i] = 2;
        }
        if (menuDrawContext->transitionPhases[i] == 3) {
            if (menuDrawContext->transitionTicks[i] > 0)
                menuDrawContext->transitionTicks[i]--;
            else
                menuDrawContext->transitionPhases[i] = 0;
        }
    }
}

void setMenuScriptCondition(s32 index, s32 value)
{
    if ((u32)index < 0x40)
    {
        menuDrawContext->scriptConditions[index] = value;
    }
}

int allowMenuDraw(void)
{
    return 1;
}

s32 expandMenuRectInTwoStages(void)
{
    RECT r; /* x, y and w are three points of a range; h is never read */
    s32 t;
    RECT *d;
    s32 mode;

    t = menuDrawContext->transitionTicks[menuDrawContext->drawState->transitionIndex];
    ((RectWords *)&r)->xy = menuDrawContext->drawState->horizontalStartTick | (menuDrawContext->drawState->horizontalEndTick << 16);
    ((RectWords *)&r)->wh = menuDrawContext->drawState->verticalEndTick;
    d = menuScratchRect;
    mode = menuDrawContext->transitionPhases[menuDrawContext->drawState->transitionIndex];
    if (mode == 0) {
        return 0;
    }
    if (mode == 2) {
        return 1;
    }
    if (t < r.x) {
        return 0;
    }
    if (t < r.y) {
        d->x = menuDrawContext->drawState->originX + (d->x - menuDrawContext->drawState->originX) * (t - r.x) / (r.y - r.x);
        d->y = menuDrawContext->drawState->originY + (d->y - menuDrawContext->drawState->originY) / abs(d->y - menuDrawContext->drawState->originY);
        d->w = d->w * (t - r.x) / (r.y - r.x);
        d->h = 2;
        return 1;
    }
    if (t >= r.w) {
        return 1;
    }
    d->y = menuDrawContext->drawState->originY + (d->y - menuDrawContext->drawState->originY) * (t - r.y) / (r.w - r.y);
    d->h = d->h * (t - r.y) / (r.w - r.y);
    return 1;
}

int isMenuTransitionFullyOpen(void)
{
    return menuDrawContext->transitionPhases[menuDrawContext->drawState->transitionIndex] == 2;
}

s32 expandMenuRectHorizontally(void)
{
    RECT r; /* x and y are the ends of a range; w is never read */
    s32 t;
    RECT *d;
    s32 mode;

    t = menuDrawContext->transitionTicks[menuDrawContext->drawState->transitionIndex];
    ((RectWords *)&r)->xy = menuDrawContext->drawState->horizontalStartTick | (menuDrawContext->drawState->horizontalEndTick << 16);
    ((RectWords *)&r)->wh = menuDrawContext->drawState->verticalEndTick;
    d = menuScratchRect;
    mode = menuDrawContext->transitionPhases[menuDrawContext->drawState->transitionIndex];
    if (mode == 0) {
        return 0;
    }
    if (mode == 2) {
        return 1;
    }
    if (t < r.x) {
        return 0;
    }
    if (t >= r.y) {
        return 1;
    }
    d->x = menuDrawContext->drawState->originX + (d->x - menuDrawContext->drawState->originX) * (t - r.x) / (r.y - r.x);
    d->w = d->w * (t - r.x) / (r.y - r.x);
    return 1;
}

void *appendMenuTile(void *command, u_long *ot, TitlePageSlot *o)
{
    MenuRectCommand *r = command;
    TILE *p;

    command = r + 1;
    if (r->conditionIndex != 0 && r->conditionValue != menuDrawContext->scriptConditions[r->conditionIndex]) {
        return command;
    }
    p = (TILE *)menuDrawContext->packetCursor;
    menuDrawContext->packetCursor = (DR_MODE *)(p + 1);
    ((RectWords *)menuScratchRect)->xy = (u16)r->rect.x | (r->rect.y << 16);
    ((RectWords *)menuScratchRect)->wh = (u16)r->rect.w | (r->rect.h << 16);
    if (menuDrawFilters[menuDrawContext->drawState->filterIndex]() == 0) {
        return command;
    }
    ((RectWords *)&p->x0)->xy = ((menuScratchRect->x + o->offsetX) & 0xFFFF) | ((menuScratchRect->y + o->offsetY) << 16);
    ((RectWords *)&p->x0)->wh = (u16)menuScratchRect->w | (menuScratchRect->h << 16);
    p->r0 = r->r;
    p->g0 = r->g;
    p->b0 = r->b;
    setTile(p);
    setSemiTrans(p, r->semi);
    p->tag = ot[menuDrawContext->drawState->orderingTableIndex] | 0x03000000;
    ot[menuDrawContext->drawState->orderingTableIndex] = (u32)p << 8 >> 8;
    return command;
}

void *appendMenuSprite(void *command, u_long *ot, TitlePageSlot *o)
{
    TitleSpriteCommand *r = command;
    SPRT *p;

    command = r + 1;
    if (r->conditionIndex != 0 && r->conditionValue != menuDrawContext->scriptConditions[r->conditionIndex]) {
        return command;
    }
    p = (SPRT *)menuDrawContext->packetCursor;
    menuDrawContext->packetCursor = (DR_MODE *)(p + 1);
    if (menuDrawFilters[menuDrawContext->drawState->filterIndex]() == 0) {
        return command;
    }
    ((RectWords *)&p->x0)->xy = ((r->x + o->offsetX) & 0xFFFF) | ((r->y + o->offsetY) << 16);
    *(s32 *)&p->w = ((r->w << 2) & 0xFFFF) | (r->h << 16);
    ((RectWords *)&p->x0)->wh = ((s16)(r->u % 64) << 2) | ((s16)(r->v % 256) << 8) | (getClut(r->cx, r->cy) << 16);
    p->r0 = r->r;
    p->g0 = r->g;
    p->b0 = r->b;
    setSprt(p);
    setSemiTrans(p, r->semi);
    p->tag = ot[menuDrawContext->drawState->orderingTableIndex] | 0x04000000;
    ot[menuDrawContext->drawState->orderingTableIndex] = (u32)p << 8 >> 8;
    return command;
}

void *appendMenuTexturePageMode(void *command, u_long *ot, TitlePageSlot *o)
{
    DR_MODE *p = menuDrawContext->packetCursor;
    TitleDrawModeCommand *r;

    menuDrawContext->packetCursor = p + 1;
    r = command;
    command = r + 1;
    SetDrawMode(p, 0, 0, getTPage(0, r->abr, r->x, r->y), 0);
    addPrim(&ot[menuDrawContext->drawState->orderingTableIndex], p);
    return command;
}

typedef struct {
    s16 x, y;
    u8 r, g, b, abr;
    u16 cx;
    s16 cy, u, v, w, h;
    s16 width, height, flag, value;
    u8 pad[2], depth, pad1F;
} MenuQuad;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MenuQuad) == 32, "menu quad stride");
_Static_assert(__builtin_offsetof(MenuQuad, depth) == 30, "menu quad depth");
#endif

void *appendMenuTexturedQuad(void *command, u_long *ot, TitlePageSlot *o)
{
    MenuQuad *r = command;
    POLY_FT4 *p;
    s16 abr;
    s16 semi;
    int scale;
    s16 u, v, w, h;

    command = r + 1;
    if (r->flag != 0 && r->value != menuDrawContext->scriptConditions[r->flag])
        return command;
    p = (POLY_FT4 *)menuDrawContext->packetCursor;
    menuDrawContext->packetCursor = (DR_MODE *)(p + 1);
    /* Retail tests the opaque sentinel separately for both fields. */
    abr = 0;
    semi = 0;
    if (r->abr != 0xFF)
        semi = 1;
    if (r->abr != 0xFF)
        abr = r->abr;
    ((RectWords *)menuScratchRect)->xy = (u16)r->x | ((u32)r->y << 16);
    ((RectWords *)menuScratchRect)->wh = (u16)r->width | ((u32)r->height << 16);
    if (menuDrawFilters[menuDrawContext->drawState->filterIndex]() == 0)
        return command;
    scale = r->depth == 0 ? 4 : 2;
    if (r->width < 0)
        u = (s16)(r->u % 64) * scale - 1;
    else
        u = (s16)(r->u % 64) * scale;
    if (r->height < 0)
        v = r->v % 256 - 1;
    else
        v = r->v % 256;
    if (r->width != r->w * scale)
        w = r->w * scale - 1;
    else
        w = r->w * scale;
    if (r->height == r->h)
        h = r->h;
    else
        h = r->h - 1;
    if (u + w == 256)
        w--;
    if (v + h == 256)
        h--;
    p->r0 = r->r;
    p->g0 = r->g;
    p->b0 = r->b;
    setPolyFT4(p);
    setSemiTrans(p, semi);
    *(s32 *)&p->u0 = u | ((u32)v << 8) | ((u32)getClut(r->cx, r->cy) << 16);
    *(s32 *)&p->u1 = (u + w) | ((u32)v << 8) | ((u32)getTPage(r->depth, abr, r->u, r->v) << 16);
    *(s32 *)&p->u2 = u | ((u32)(v + h) << 8);
    *(s32 *)&p->u3 = (u + w) | ((u32)(v + h) << 8);
    *(s32 *)&p->x0 = ((u32)(menuScratchRect->y + o->offsetY) << 16) | ((menuScratchRect->x + o->offsetX) & 0xFFFF);
    *(s32 *)&p->x1 = ((u32)(menuScratchRect->y + o->offsetY) << 16) | ((menuScratchRect->x + o->offsetX + menuScratchRect->w) & 0xFFFF);
    *(s32 *)&p->x2 = ((u32)(menuScratchRect->y + o->offsetY + menuScratchRect->h) << 16) | ((menuScratchRect->x + o->offsetX) & 0xFFFF);
    *(s32 *)&p->x3 = ((u32)(menuScratchRect->y + o->offsetY + menuScratchRect->h) << 16) | ((menuScratchRect->x + o->offsetX + menuScratchRect->w) & 0xFFFF);

    p->tag = ot[menuDrawContext->drawState->orderingTableIndex] | 0x09000000;
    ot[menuDrawContext->drawState->orderingTableIndex] = (u32)p << 8 >> 8;
    return command;
}

typedef struct {
    RECT rect;
    int f8;
    int depth;
} AreaCommand;

void *appendMenuDrawArea(void *command, u_long *ot, TitlePageSlot *o)
{
    RECT r;
    DR_AREA *p = (DR_AREA *)menuDrawContext->packetCursor;
    AreaCommand *a = (AreaCommand *)((char *)command + 4);
    menuDrawContext->packetCursor++;
    command = a + 1;
    r.x = a->rect.x;
    r.y = a->rect.y;
    r.w = a->rect.w;
    r.h = a->rect.h;
    SetDrawArea(p, &r);
    addPrim(&ot[a->depth], p);
    return command;
}

void *setMenuDrawState(void *command, u_long *ot, TitlePageSlot *o)
{
    menuDrawContext->drawState = command;
    return (char *)command + 0x10;
}

void *appendMenuLine(void *command, u_long *ot, TitlePageSlot *o)
{
    MenuRectCommand *r = command;
    LINE_F2 *p;

    command = r + 1;
    if (r->conditionIndex != 0 && r->conditionValue != menuDrawContext->scriptConditions[r->conditionIndex]) {
        return command;
    }
    p = (LINE_F2 *)menuDrawContext->packetCursor;
    menuDrawContext->packetCursor = (DR_MODE *)(p + 1);
    ((RectWords *)menuScratchRect)->xy = (u16)r->rect.x | (r->rect.y << 16);
    ((RectWords *)menuScratchRect)->wh = (u16)r->rect.w | (r->rect.h << 16);
    if (menuDrawFilters[menuDrawContext->drawState->filterIndex]() == 0) {
        return command;
    }
    p->x0 = menuScratchRect->x + o->offsetX;
    p->y0 = menuScratchRect->y + o->offsetY;
    p->x1 = menuScratchRect->w + o->offsetX;
    p->y1 = menuScratchRect->h + o->offsetY;
    p->r0 = r->r;
    p->g0 = r->g;
    p->b0 = r->b;
    setLineF2(p);
    setSemiTrans(p, r->semi);
    addPrim(&ot[menuDrawContext->drawState->orderingTableIndex], p);
    return command;
}

void drawScreenPositionGradients(void)
{
    MenuGradient gradient;

    gradient.quad.semi = 0;
    gradient.quad.x0 = 0x5A; gradient.quad.y0 = 0xD5;
    gradient.quad.x1 = 0x5F; gradient.quad.y1 = 0xD5;
    gradient.quad.x2 = 0x5A; gradient.quad.y2 = 0x17D;
    gradient.quad.x3 = 0x5F; gradient.quad.y3 = 0x17D;
    gradient.quad.r0 = 0; gradient.quad.g0 = 0; gradient.quad.b0 = 0;
    gradient.quad.r1 = 0; gradient.quad.g1 = 0; gradient.quad.b1 = 0;
    gradient.quad.r2 = 0xFF; gradient.quad.g2 = 0; gradient.quad.b2 = 0;
    gradient.quad.r3 = 0xFF; gradient.quad.g3 = 0; gradient.quad.b3 = 0;
    titleMenuState->packetCursor = emitTitleMenuGouraudQuad(&gradient.quad, titleMenuState->packetCursor, menuDrawContext->activeOrderingTable);
    gradient.quad.x0 = 0x66; gradient.quad.y0 = 0xD5;
    gradient.quad.x1 = 0x6B; gradient.quad.y1 = 0xD5;
    gradient.quad.x2 = 0x66; gradient.quad.y2 = 0x17D;
    gradient.quad.x3 = 0x6B; gradient.quad.y3 = 0x17D;
    gradient.quad.r2 = 0; gradient.quad.g2 = 0xFF; gradient.quad.b2 = 0;
    gradient.quad.r3 = 0; gradient.quad.g3 = 0xFF; gradient.quad.b3 = 0;
    titleMenuState->packetCursor = emitTitleMenuGouraudQuad(&gradient.quad, titleMenuState->packetCursor, menuDrawContext->activeOrderingTable);
    gradient.quad.x0 = 0x71; gradient.quad.y0 = 0xD5;
    gradient.quad.x1 = 0x76; gradient.quad.y1 = 0xD5;
    gradient.quad.x2 = 0x71; gradient.quad.y2 = 0x17D;
    gradient.quad.x3 = 0x76; gradient.quad.y3 = 0x17D;
    gradient.quad.r2 = 0; gradient.quad.g2 = 0; gradient.quad.b2 = 0xFF;
    gradient.quad.r3 = 0; gradient.quad.g3 = 0; gradient.quad.b3 = 0xFF;
    titleMenuState->packetCursor = emitTitleMenuGouraudQuad(&gradient.quad, titleMenuState->packetCursor, menuDrawContext->activeOrderingTable);
    gradient.quad.x0 = 0x81; gradient.quad.y0 = 0xD5;
    gradient.quad.x1 = 0x86; gradient.quad.y1 = 0xD5;
    gradient.quad.x2 = 0x81; gradient.quad.y2 = 0x17D;
    gradient.quad.x3 = 0x86; gradient.quad.y3 = 0x17D;
    gradient.quad.r2 = 0xFF; gradient.quad.g2 = 0xFF; gradient.quad.b2 = 0xFF;
    gradient.quad.r3 = 0xFF; gradient.quad.g3 = 0xFF; gradient.quad.b3 = 0xFF;
    titleMenuState->packetCursor = emitTitleMenuGouraudQuad(&gradient.quad, titleMenuState->packetCursor, menuDrawContext->activeOrderingTable);
}

void drawAccountName(s16 x, s16 y, s32 nameIndex)
{
    LineQ q;
    s16 sx;
    s16 sy;

    selectMenuFont(4);
    setMenuTextBlendMode(2);
    setMenuTextReveal(1, 0x1E, 0x28);
    setMenuTextRevealTick(getMenuTransitionTick(0xF));
    setMenuTextColor(0x80, 0x80, 0x80);
    setMenuTextOrigin(x, y);
    printMenuText(getAccountDisplayName(nameIndex));
    if (menuDrawContext->accountDrawFlags & 4) {
        q.semi = 0;
        q.r = 0x28;
        q.g = 0x28;
        q.b = 0x28;
        getMenuTextCursor(&sx, &sy);
        q.x0 = sx;
        q.y0 = sy;
        q.x1 = sx + 8;
        q.y1 = sy;
        titleMenuState->packetCursor = emitTitleMenuLinePair(&q, titleMenuState->packetCursor, menuDrawContext->activeOrderingTable);
        q.x0 = sx;
        q.y0 = sy + 9;
        q.x1 = sx + 8;
        q.y1 = sy + 9;
        titleMenuState->packetCursor = emitTitleMenuLinePair(&q, titleMenuState->packetCursor, menuDrawContext->activeOrderingTable);
        q.x0 = sx;
        q.y0 = sy + 0x12;
        q.x1 = sx + 8;
        q.y1 = sy + 0x12;
        titleMenuState->packetCursor = emitTitleMenuLinePair(&q, titleMenuState->packetCursor, menuDrawContext->activeOrderingTable);
        q.x0 = sx;
        q.y0 = sy;
        q.x1 = sx;
        q.y1 = sy + 0x12;
        titleMenuState->packetCursor = emitTitleMenuLinePair(&q, titleMenuState->packetCursor, menuDrawContext->activeOrderingTable);
        q.x0 = sx + 4;
        q.y0 = sy;
        q.x1 = sx + 4;
        q.y1 = sy + 0x12;
        titleMenuState->packetCursor = emitTitleMenuLinePair(&q, titleMenuState->packetCursor, menuDrawContext->activeOrderingTable);
        q.x0 = sx + 8;
        q.y0 = sy;
        q.x1 = sx + 8;
        q.y1 = sy + 0x12;
        titleMenuState->packetCursor = emitTitleMenuLinePair(&q, titleMenuState->packetCursor, menuDrawContext->activeOrderingTable);
    }
}

void setAccountNameDisplay(s32 a0, s32 a1, s32 a2, s32 a3)
{
    MenuDrawContext *p;

    p = menuDrawContext;
    p->accountNameX = a0;
    p->accountNameY = a1;
    if (a2 == 1) {
        p->accountDrawFlags |= 1;
    } else {
        p->accountDrawFlags &= ~1;
    }
    if (a3 == 1) {
        MenuDrawContext *q;
        q = menuDrawContext;
        q->accountDrawFlags |= 4;
    } else {
        MenuDrawContext *r;
        r = menuDrawContext;
        r->accountDrawFlags &= ~4;
    }
}

void drawWorkingAccountNameIfVisible(void)
{
    MenuDrawContext *d = menuDrawContext;
    if (d->accountDrawFlags & 1) {
        drawAccountName(d->accountNameX, d->accountNameY, 0);
    }
}

void setAccountListMode(s32 mode)
{
    if (mode == 2) {
        menuDrawContext->accountDrawFlags |= 0xA;
    } else if (mode == 1) {
        menuDrawContext->accountDrawFlags = (menuDrawContext->accountDrawFlags | 2) & -9;
    } else {
        menuDrawContext->accountDrawFlags &= -11;
    }
}

extern char emptyAccountLabel[];
extern char newAccountLabel[];
extern char downloadAccountLabel[];
extern char reopenAccountLabel[];

INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_transitions", emptyAccountLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_transitions", newAccountLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_transitions", downloadAccountLabel);
INCLUDE_RODATA("asm/jpn1/ovl1/nonmatchings/title_transitions", reopenAccountLabel);

/* Draw the three entries of the card list, greyed "empty" where the mask
 * has no bit. A hideSelected value of 1 masks the current slot. */
void drawAccountList(s32 layout, s32 hideSelected)
{
    s32 mask;

    mask = occupiedAccountMask();
    if (hideSelected == 1) {
        mask &= ~(1 << titleMenuState->accountSlot);
    }
    if (menuDrawContext->accountDrawFlags & 2) {
        if (layout == 0) {
            selectMenuFont(4);
            setMenuTextReveal(1, 1, 1);
            setMenuTextBlendMode(2);
            setMenuTextRevealTick(1);
            setMenuTextOrigin(0x6A, 0x96);
            if (mask & 1) {
                setMenuTextColor(0x80, 0x80, 0x80);
                printMenuText(getAccountDisplayName(1));
            } else {
                setMenuTextColor(0x40, 0x40, 0x40);
                printMenuText(emptyAccountLabel);
            }
            setMenuTextOrigin(0x6A, 0xCC);
            if ((mask >> 1) & 1) {
                setMenuTextColor(0x80, 0x80, 0x80);
                printMenuText(getAccountDisplayName(2));
            } else {
                setMenuTextColor(0x40, 0x40, 0x40);
                printMenuText(emptyAccountLabel);
            }
            setMenuTextOrigin(0x6A, 0x101);
            if ((mask >> 2) & 1) {
                setMenuTextColor(0x80, 0x80, 0x80);
                printMenuText(getAccountDisplayName(3));
            } else {
                setMenuTextColor(0x40, 0x40, 0x40);
                printMenuText(emptyAccountLabel);
            }
        }
        if (layout == 1) {
            selectMenuFont(4);
            setMenuTextBlendMode(2);
            setMenuTextReveal(1, 1, 1);
            setMenuTextRevealTick(1);
            if (menuDrawContext->accountDrawFlags & 8) {
                setMenuTextOrigin(0x51, 0xBD);
            } else {
                setMenuTextOrigin(0x6A, 0xBD);
            }
            /* The layout argument now holds each slot's occupancy bit. */
            layout = mask & 1;
            if (layout) {
                setMenuTextColor(0x80, 0x80, 0x80);
                setMenuScriptCondition(2, 0);
                printMenuText(getAccountDisplayName(1));
            } else {
                setMenuTextColor(0x40, 0x40, 0x40);
                setMenuScriptCondition(2, 1);
                printMenuText(emptyAccountLabel);
            }
            if (menuDrawContext->accountDrawFlags & 8) {
                setMenuTextOrigin(0x51, 0xF2);
            } else {
                setMenuTextOrigin(0x6A, 0xF2);
            }
            layout = (mask >> 1) & 1;
            if (layout) {
                setMenuTextColor(0x80, 0x80, 0x80);
                printMenuText(getAccountDisplayName(2));
            } else {
                setMenuTextColor(0x40, 0x40, 0x40);
                printMenuText(emptyAccountLabel);
            }
            if (menuDrawContext->accountDrawFlags & 8) {
                setMenuTextOrigin(0x51, 0x125);
            } else {
                setMenuTextOrigin(0x6A, 0x125);
            }
            layout = (mask >> 2) & 1;
            if (layout) {
                setMenuTextColor(0x80, 0x80, 0x80);
                setMenuScriptCondition(4, 0);
                printMenuText(getAccountDisplayName(3));
            } else {
                setMenuTextColor(0x40, 0x40, 0x40);
                setMenuScriptCondition(4, 1);
                printMenuText(emptyAccountLabel);
            }
        }
    }
}

void func_800DC424(void) {
}

void menuPageNoOp(void) {
}

void drawIntroMenuOptions(void)
{
    s32 b;
    s32 a;

    a = 1;
    if (getCardPortStatus(0) == 5) {
        goto set; /* FAKE(goto): keeps the 5 in a register and the two tests as branches, not a setcc */
    }
    if (getCardPortStatus(1) != 5) {
        a = 0;
        goto done;
    }
set:
    a = 1;
done:
    b = gameDisplayState->menuRecordBlock.reopenFlags & 1;
    selectMenuFont(4);
    setMenuTextBlendMode(2);
    setMenuTextReveal(1, 0x1E, 0x28);
    setMenuTextRevealTick(getMenuTransitionTick(3));
    setMenuTextColor(0x80, 0x80, 0x80);
    setMenuTextOrigin(0x6A, 0x96);
    printMenuText(newAccountLabel);
    setMenuTextOrigin(0x6A, 0xCC);
    if (a) {
        printMenuText(downloadAccountLabel);
    } else {
        setMenuTextBlendMode(1);
        setMenuTextColor(8, 0x30, 0x28);
        printMenuText(downloadAccountLabel);
        setMenuTextBlendMode(2);
        setMenuTextColor(0x80, 0x80, 0x80);
    }
    setMenuTextOrigin(0x6A, 0x101);
    if (b) {
        printMenuText(reopenAccountLabel);
    } else {
        setMenuTextBlendMode(1);
        setMenuTextColor(8, 0x30, 0x28);
        printMenuText(reopenAccountLabel);
        setMenuTextBlendMode(2);
        setMenuTextColor(0x80, 0x80, 0x80);
    }
    setMenuTextReveal(1, 0x1E, 0x28);
    setMenuTextRevealTick(getMenuTransitionTick(4));
    setMenuTextColor(0x80, 0x80, 0x80);
}

void menuPage10NoOp(void) {
}

void drawKeyboardPage(void)
{
    MenuKey *key = titleMenuState->pages[titleMenuState->keyboardPage];
    int i;

    selectMenuFont(3);
    setMenuTextBlendMode(2);
    setMenuTextReveal(1, 0x1E, 0x28);
    setMenuTextRevealTick(getMenuTransitionTick(0xF));
    setMenuTextColor(0x80, 0x80, 0x80);
    for (i = 0; i < 50; i++) {
        setMenuTextOrigin(key[i].x, key[i].y);
        printMenuText(key[i].label);
    }
}

void menuPage12NoOp(void) {
}

void menuPage13NoOp(void) {
}

void menuPage14NoOp(void) {
}

void menuPage17NoOp(void) {
}

void menuPage18NoOp(void) {
}

void menuPage19NoOp(void) {
}

void drawMenuPage(int idx)
{
    s32 *p;
    u_long *s2;

    p = menuDrawContext->pageScripts[idx];
    s2 = menuDrawContext->activeOrderingTable;
    while (*p != -1) {
        if ((u32)*p < 7) {
            p = menuCommandHandlers[*p](p + 1, s2, &menuDrawContext->pageSlots[idx]);
        }
    }
    menuPageCallbacks[idx]();
}

void drawActiveMenuPages(void)
{
    unsigned int bits;
    int i;

    bits = menuDrawContext->pageMask;
    for (i = 0; i < 0x20; i++) {
        if (bits == 0)
            break;
        /* FAKE(asm): keep the bit test out of the empty-mask branch delay slot. */
        __asm__ volatile("" : : : "memory");
        if (bits & 1)
            drawMenuPage(i);
        bits >>= 1;
    }
}

void initMenuDrawContext(void)
{
    s32 i;

    menuDrawContext = (MenuDrawContext *)allocResidentBytes(sizeof(MenuDrawContext));
    menuDrawContext->pageSlots = (TitlePageSlot *)allocResidentBytes(0x20 * sizeof(TitlePageSlot));
    menuDrawContext->pageScripts = allocResidentBytes(0x80);
    for (i = 0; i < 0x20; i++) {
        menuDrawContext->pageSlots[i].f0 = 0;
        menuDrawContext->pageSlots[i].f2 = 0;
    }
    for (i = 0; i < 2; i++) {
        menuDrawContext->orderingTables[i] = (void *)allocResidentBytes(0x40);
        menuDrawContext->packetBuffers[i] = (void *)allocResidentBytes(0x8000);
    }
    menuDrawContext->initialDrawState.originX = 0;
    menuDrawContext->initialDrawState.originY = 0;
    menuDrawContext->initialDrawState.horizontalStartTick = 0;
    menuDrawContext->initialDrawState.horizontalEndTick = 0;
    menuDrawContext->initialDrawState.verticalEndTick = 0;
    menuDrawContext->initialDrawState.filterIndex = 0;
    menuDrawContext->initialDrawState.transitionIndex = 0;
    menuDrawContext->initialDrawState.orderingTableIndex = 1;
    menuDrawContext->drawState = &menuDrawContext->initialDrawState;
    menuDrawContext->transitionTicks = (s16 *)allocResidentBytes(0x20);
    menuDrawContext->transitionPhases = (s16 *)allocResidentBytes(0x20);
    menuDrawContext->transitionLimits = (s16 *)allocResidentBytes(0x20);
    for (i = 0; i < 0x10; i++) {
        menuDrawContext->transitionTicks[i] = 0;
        menuDrawContext->transitionPhases[i] = 0;
        menuDrawContext->transitionLimits[i] = 0;
    }
    menuDrawContext->scriptConditions = (u8 *)allocResidentBytes(0x40);
    for (i = 0; i < 0x40; i++) {
        menuDrawContext->scriptConditions[i] = 0;
    }
    menuDrawContext->pageMask = 0;
    menuDrawContext->accountDrawFlags = 0;
    for (i = 0; i < 0x20; i++) {
        resetMenuSlot(i);
    }
}

void beginMenuOrderingTable(u_long *ot)
{
    menuDrawContext->activeOrderingTable = menuDrawContext->orderingTables[gameDisplayState->displayBufferIndex];
    menuDrawContext->packetCursor = menuDrawContext->packetBuffers[gameDisplayState->displayBufferIndex];
    ClearOTagR(menuDrawContext->activeOrderingTable, 16);
    addPrims(ot, &menuDrawContext->activeOrderingTable[15], menuDrawContext->activeOrderingTable);
}

void drawMenuPagesAndStepTransitions(void)
{
    VSync((menuScratchRect = (RECT *)0x1F800000, 1));
    menuDrawContext->packetCursor = menuDrawContext->packetBuffers[gameDisplayState->displayBufferIndex];
    drawActiveMenuPages();
    stepMenuTransitions();
}

Ovl1Handler menuGroup6Steps[] = {beginMenuExit, waitForMenuCardIdle};
