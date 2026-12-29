#include "ace3/scene_flow.h"

FadeState *stageFadePtr;
DisplayScene *displayScene;
DisplayControl *displayControl;

s32 unpackStageBlock(void)
{
    DisplayScene *sys = displayScene;
    s32 **st;
    s32 **h;
    s32 **dst;
    s32 *p;
    s32 n;
    s32 wordDelta;
    s32 i;

    h = relocateOffsetList((void *)sys->streamReadSlot);
    loadSampleBank(h[16]);
    unpackAndUploadTimList((s32)h[15], h[16]);
    DrawSync(0);
    unpackAndUploadTimList((s32)h[14], h[15]);
    DrawSync(0);
    unpackAndUploadTimList((s32)h[13], h[14]);
    DrawSync(0);
    unpackAndUploadTimList((s32)h[12], h[13]);
    DrawSync(0);
    unpackAndUploadTimList((s32)h[11], h[12]);
    DrawSync(0);
    /* Move the packed prefix out of the way before expanding it in place. */
    n = (s32)((u32)h[11] - (u32)h) >> 2;
    dst = (s32 **)((u32)0x801FB700 - ((u32)n << 2));
    wordDelta = (s32)((u32)dst - (u32)h);
    wordDelta >>= 2;
    copyWordsForward((int *)dst, (int *)h, n);
    /* Only the eleven packed table pointers move with the prefix. */
    dst[0] += wordDelta;
    dst[1] += wordDelta;
    dst[2] += wordDelta;
    dst[3] += wordDelta;
    dst[4] += wordDelta;
    dst[5] += wordDelta;
    dst[6] += wordDelta;
    dst[7] += wordDelta;
    dst[8] += wordDelta;
    dst[9] += wordDelta;
    dst[10] += wordDelta;
    p = (s32 *)(h + 17);
    h[0] = p;
    p = (s32 *)func_800AFD08((s32)dst[0], p);
    h[1] = p;
    p = (s32 *)func_800AFD08((s32)dst[1], p);
    h[2] = p;
    p = (s32 *)func_800AFD08((s32)dst[2], p);
    h[3] = p;
    p = (s32 *)func_800AFD08((s32)dst[3], p);
    h[4] = p;
    p = (s32 *)func_800AFD08((s32)dst[4], p);
    h[5] = p;
    p = (s32 *)func_800AFD08((s32)dst[5], p);
    h[6] = p;
    p = (s32 *)func_800AFD08((s32)dst[6], p);
    h[7] = p;
    p = (s32 *)func_800AFD08((s32)dst[7], p);
    h[8] = p;
    p = (s32 *)func_800AFD08((s32)dst[8], p);
    h[9] = p;
    p = (s32 *)func_800AFD08((s32)dst[9], p);
    h[10] = p;
    h[11] = (s32 *)func_800AFD08((s32)dst[10], p);
    sys->stageTables[0] = h[0];
    gameDisplayState->stageCountA = *h[3];
    gameDisplayState->stageCountB = *h[5];
    st = sys->stageTables;
    st[1] = h[1];
    st[8] = h[8];
    st[6] = h[6];
    st[7] = h[7];
    /* Table 2 keeps the count word and is indexed from one. */
    st[2] = (s32 *)(relocateOffsetList(h[2]) - 1);
    st[3] = (s32 *)relocateOffsetList(h[3]);
    st[4] = (s32 *)relocateOffsetList(h[4]);
    st[5] = (s32 *)relocateOffsetList(h[5]);
    st[9] = (s32 *)relocateOffsetList(h[9]);
    st[10] = (s32 *)relocateOffsetList(h[10]);
    for (i = 1; i <= *h[2]; i++) {
        relocateOffsets(st[2][i], (int *)(st[2][i] + 4), 4);
    }
    for (i = 0; i < *h[3]; i++) {
        relocateOffsets(st[3][i], (int *)(st[3][i] + 4), 6);
    }
    for (i = 0; i < *h[4]; i++) {
        relocateOffsets(st[4][i], (int *)(st[4][i] + 4), 6);
    }
    for (i = 0; i < *h[5]; i++) {
        relocateOffsets(st[5][i], (int *)(st[5][i] + 4), 4);
    }
    for (i = 0; i < *h[4]; i++) {
        st[3][i + 0x60] = st[4][i];
    }
    initStageDepthPalettes((s32)st[0] + 8, (short *)((s32)st[0] + 0x78), st[0][0x1D]);
    setResidentArenaCursor((u32)h[11]);
    stepStageLoading();
    return 0x4000000;
}

int loadSecondStageFile(void)
{
    void *t;

    displayScene->streamReadSlot = secondStageFiles[gameDisplayState->stageEntryId];
    t = allocResidentBytes(streamReadListSize(&displayScene->streamReadSlot, 1));
    stageFadePtr->readPending = 1;
    enqueueStreamReadList(&displayScene->streamReadSlot, 1, (int)t, clearStageReadPending);
    stepStageLoading();
    return 0x4000000;
}

int unpackSecondaryStageBlock(void)
{
    DisplayScene *state = displayScene;
    s32 **block;
    s32 **copy;
    s32 *end;
    int delta;
    int words;
    int i;
    SecondaryStageTables *tables;
    s32 **list;

    block = relocateOffsetList((void *)state->streamReadSlot);
    loadSampleBank(block[3]);
    unpackAndUploadTimList((int)block[2], block[3]);
    DrawSync(0);
    words = (s32)((u32)block[2] - (u32)block) >> 2;
    copy = (s32 **)((u32)0x801FB700 - ((u32)words << 2));
    delta = (s32)((u32)copy - (u32)block);
    delta >>= 2;
    copyWordsForward((s32 *)copy, (s32 *)block, words);
    copy[0] += delta;
    copy[1] += delta;
    end = (s32 *)(block + 4);
    block[0] = end;
    end = (s32 *)func_800AFD08((int)copy[0], end);
    block[1] = end;
    block[2] = (s32 *)func_800AFD08((int)copy[1], end);
    tables = &state->secondary;
    tables->records = relocateOffsetList(block[0]);
    for (i = 0; i < *block[0]; i++) {
        list = tables->records;
        relocateOffsets((int)list[i], list[i] + 1, 6);
    }
    gameDisplayState->secondaryRecordCount = *block[0];
    tables->effects = (WeaponMountOffsets *)block[1];
    setResidentArenaCursor((u32)block[2]);
    displayScene->secondaryEnd = peekResidentArena(0);
    stepStageLoading();
    displayControl->displayMode = 0;
    displayControl->vsyncMode = 0;
    displayControl->requestFlags |= 5;
    return 0x4000000;
}

extern StageEntry stageEntries[];

void advanceStageEntry(void)
{
    int i;

#ifdef REGION_INTERNATIONAL
    if (gameDisplayState->stageCycleIndex >= 16)
        gameDisplayState->stageCycleIndex = 1;
#else
    gameDisplayState->stageCycleIndex++;
    gameDisplayState->stageCycleIndex %= 37U;
#endif
    i = gameDisplayState->stageCycleIndex;
    gameDisplayState->missionSlot = stageEntries[i].first;
    gameDisplayState->stageEntryId = stageEntries[i].second;
}

int loadStageEntry(void)
{
    void *t;

    displayScene->streamReadSlot = stageEntries[gameDisplayState->stageCycleIndex].file;
    t = allocResidentBytes(streamReadListSize(&displayScene->streamReadSlot, 1));
    stageFadePtr->readPending = 1;
    enqueueStreamReadList(&displayScene->streamReadSlot, 1, (int)t, clearStageReadPending);
    stepStageLoading();
    return 0x4000000;
}

void bindReplayRing(s32 **);

int startStageEntryReplay(void)
{
    stepStageLoading();
    bindReplayRing(relocateOffsetList(*relocateOffsetList((void *)displayScene->streamReadSlot)));
    stageScene->sceneState = 0x80;
    stageScene->sceneArgument = 0;
    return handleMissionSceneChange(0, 0);
}

u_long *queueFadeTile(u_long *ot, u_long *buf, int v)
{
    DR_TPAGE *page = (DR_TPAGE *)(buf + 3);
    TILE *tile = (TILE *)(buf + 5);
    u_long *restore;

    buf[0] = ((u32)page << 8 >> 8) | 0x02000000;
    buf[1] = 0xE6000001;
    buf[2] = 0;
    if (v < 0) {
        v = -(u32)v;
        page->tag = ((u32)tile << 8 >> 8) | 0x01000000;
        page->code[0] = 0xE1000240;
    } else {
        page->tag = ((u32)tile << 8 >> 8) | 0x01000000;
        page->code[0] = 0xE1000220;
    }
    tile->tag = 0x03000000;
    ((u_long *)tile)[1] = (v | ((u32)v << 8) | ((u32)v << 16)) | 0x62000000;
    tile->w = 0x140;
    tile->h = RENDER_HEIGHT;
    restore = (u_long *)(tile + 1);
    restore[0] = 0x02000000;
    tile->x0 = 0;
    tile->y0 = 0;
    restore[1] = 0xE6000000;
    restore[2] = 0;
    addPrim(ot, restore);
    addPrims_lu(ot, buf, tile);
    return restore + 3;
}

u_long *queueVramCopy(u_long *ot, u_long *buf, int sx, int sy, int dx, int dy, int width, int height)
{
    DR_MOVE *p = (DR_MOVE *)buf;
    p->tag = 0x05000000;
    p->code[0] = 0x01000000;
    p->code[1] = 0x80000000;
    p->code[2] = (sx & 0xFFFF) | ((u32)sy << 16);
    p->code[3] = (dx & 0xFFFF) | ((u32)dy << 16);
    p->code[4] = (width & 0xFFFF) | ((u32)height << 16);
    p->tag = (p->tag & 0xFF000000) | (ot[0] & 0xFFFFFF);
    ot[0] = (ot[0] & 0xFF000000) | ((u_long)buf & 0xFFFFFF);
    return buf + 6;
}

u_long *copyDisplayBuffer(u_long *ot, u_long *buf)
{
    int height = RENDER_HEIGHT;
    displayControl->requestFlags |= 4;
    if (!gameDisplayState->displayBufferIndex)
        return queueVramCopy(ot, buf, 0, 0, 0, 256, 320, height);
    return queueVramCopy(ot, buf, 0, 256, 0, 0, 320, height);
}

u_long *drawStageLoadDotField(u_long *ot, u_long *cursor)
{
    SVECTOR rotation;
    MATRIX matrix;
    u32 tick;
    s16 angle;
    s32 distance;

    tick = gameDisplayState->vsyncTick;
    angle = angleSinTable[(tick << 1) & 0x3FFF];
    rotation.vx = angle;
    rotation.vy = angle;
    rotation.vz = angle;
    buildYxzRotationQ12(&rotation, &matrix);
    gte_SetRotMatrix(&matrix);

    rotation.vx = angleSinTable[(tick << 3) & 0x3FFF] >> 1;
    rotation.vy = angle >> 1;
    rotation.vz = angleSinTable[(tick << 4) & 0x3FFF] >> 1;
    gte_ctc2(rotation.vx, 5);
    gte_ctc2(rotation.vy, 6);
    gte_ctc2(rotation.vz, 7);
    distance = (rcos(tick << 4) >> 6) + 300;
    gte_ctc2(distance, 26);
    SetGeomOffset(160, RENDER_CENTER_Y);
    /* FAKE(asm): keep cursor in s4 and ot in s5 across the setup calls. */
    __asm__ volatile("" : : "r"(cursor));
    return drawProjectedDotField(ot, cursor);
}

/* Four gradient quads that close in from the screen edges: n = 0 covers
 * nothing, n = 0x1000 meets in the centre. */
u_long *emitStageEdgeGradients(u_long *ot, u_long *prim, s32 n, u32 inner, u32 outer)
{
    s32 x = (n * 160) / 4096;
    s32 rx = 320 - x;
    s32 y = (n * RENDER_CENTER_Y) / 4096;
    s32 ry = RENDER_HEIGHT - y;
    POLY_G4 *q = (POLY_G4 *)prim;

    setPolyG4(q);
    *(u_long *)&q->r0 = inner | 0x38000000;
    *(u_long *)&q->r1 = inner;
    *(u_long *)&q->r2 = outer;
    *(u_long *)&q->r3 = outer;
    q->x0 = 0;
    q->y0 = 0;
    q->x1 = 320;
    q->y1 = 0;
    q->x2 = x;
    q->y2 = y;
    q->x3 = rx;
    q->y3 = y;
    addPrim(ot, q);
    q++;
    setPolyG4(q);
    *(u_long *)&q->r0 = inner | 0x38000000;
    *(u_long *)&q->r1 = inner;
    *(u_long *)&q->r2 = outer;
    *(u_long *)&q->r3 = outer;
    q->x0 = 320;
    q->y0 = RENDER_HEIGHT;
    q->x1 = 0;
    q->y1 = RENDER_HEIGHT;
    q->x2 = rx;
    q->y2 = ry;
    q->x3 = x;
    q->y3 = ry;
    addPrim(ot, q);
    q++;
    setPolyG4(q);
    *(u_long *)&q->r0 = inner | 0x38000000;
    *(u_long *)&q->r1 = inner;
    *(u_long *)&q->r2 = outer;
    *(u_long *)&q->r3 = outer;
    q->x0 = 0;
    q->y0 = RENDER_HEIGHT;
    q->x1 = 0;
    q->y1 = 0;
    q->x2 = x;
    q->y2 = ry;
    q->x3 = x;
    q->y3 = y;
    addPrim(ot, q);
    q++;
    setPolyG4(q);
    *(u_long *)&q->r0 = inner | 0x38000000;
    *(u_long *)&q->r1 = inner;
    *(u_long *)&q->r2 = outer;
    *(u_long *)&q->r3 = outer;
    q->x0 = 320;
    q->y0 = 0;
    q->x1 = 320;
    q->y1 = RENDER_HEIGHT;
    q->x2 = rx;
    q->y2 = y;
    q->x3 = rx;
    q->y3 = ry;
    addPrim(ot, q);
    q++;
    return (u_long *)q;
}

extern const char *levelTitles[];
extern const char *stageTitles[];
extern char stageTitleMarker[];

u_long *drawStageTitle(u_long *ot, u_long *prim)
{
    int len;
    int x;
    u16 shade;
    int color;
    char *str;
    char *p;
    unsigned char phase;

#ifdef REGION_INTERNATIONAL
    if (stageFadePtr->loadTicks < 40 && !gameDisplayState->replayCycleMode)
        prim = drawLocalizedLabelPair(ot, prim, 170, 18, gameDisplayState->difficulty & 3);
#else
    if (stageFadePtr->loadTicks < 40) {
        int difficulty = gameDisplayState->difficulty & 3;
        prim = drawPromptText(ot, prim, 0xBE, 0x12, 0x4000,
                           (char *)levelTitles[difficulty]);
    }
#endif
    phase = stageFadePtr->readPhase;
    if ((phase == 1 && stageFadePtr->readProgress > 0) || phase == 2) {
        str = (char *)stageTitles[gameDisplayState->missionSlot];
        len = 0;
        p = str + 1;
        if (*str) {
            do {
                len++;
            } while (*p++);
        }
        x = (0x140 - len * 8) >> 1;
        if (stageFadePtr->readPhase == 1) {
            shade = (stageFadePtr->readProgress / 32) & 255;
        } else {
            shade = ((0x1000 - stageFadePtr->readProgress) / 32) & 255;
        }
        color = shade << 8;
        prim = drawPromptText(ot, prim, x, 0x76, color, str);
        if (gameDisplayState->vsyncTick & 0x10) {
            prim = drawPromptText(ot, prim, x - 12, 0x76, color, stageTitleMarker);
        }
    }
    return prim;
}

void initStageFade(void)
{
    FadeState *p;
    displayControl->requestFlags |= 8;
    displayControl->clearR = 0;
    displayControl->clearG = 12;
    displayControl->clearB = 0;

    p = stageFadePtr;
    p->drawFrames = 0;
    p->hudFlags = 0;
    p->hudAltitude = 0xF8000000;
    p->hudSpeed = 0xA00000;
    p->hudDamageGauge = 0;
    p->hudAmmoCount = 0xC7;
    p->hudAmmoMarks = 4;
    p->hudDimMarks = 0;
    p->hudLineRed = 0;
    p->hudTimerFrames = 0x2C3B2;
    p->hudTimerMode = 0;
    stageFadePtr->hudLineGreen = 255;
    stageFadePtr->hudLineBlue = 0;
    stageFadePtr->hudSpriteRed = 0;
    stageFadePtr->hudSpriteGreen = 131;
    stageFadePtr->hudSpriteBlue = 0;
    stageFadePtr->hudDigitColor = 0;
}

u_long *drawStageHudFade(u_long *ot, u_long *prim)
{
    RECT rect;
    s32 s;
    s32 inv;
    /* FAKE(var): t holds the angle, then its sine; k is the fourth argument
     * of both calls. Separate variables change the sign extensions and the
     * registers. */
    s32 t;
    s32 u;
    s32 k;

    if (stageFadePtr->readPhase == 1) {
        s = stageFadePtr->readProgress;
    } else {
        s = (stageFadePtr->readPhase == 2) << 12;
    }
    prim = drawStageTitle(ot, prim);
    if (s > 0x1000) {
        s = 0x1000;
    }
    inv = 0x1000 - s;
    stageFadePtr->hudLineGreen = (s * 255) / 4096;
    stageFadePtr->hudSpriteGreen = (s * 131) / 4096;
    if (stageFadePtr->drawFrames < 0xA00) {
        stageFadePtr->hudFlags = 0;
    }
    if (s > 0x400) {
        stageFadePtr->hudFlags |= 0x80;
    }
    if (s > 0x500) {
        stageFadePtr->hudSpeed = inv * 0xA00;
        stageFadePtr->hudFlags |= 1;
    }
    if (s > 0x600) {
        s32 d = -(inv << 15);

        stageFadePtr->hudAltitude = d;
        stageFadePtr->hudFlags |= 2;
        if (d > 0) {
            stageFadePtr->hudAltitude = 0;
        }
    }
    if (s > 0x700) {
        stageFadePtr->hudFlags |= 4;
        stageFadePtr->hudTimerFrames = (inv * 0x2C3B2) / 4096;
    }
    if (s > 0x800) {
        stageFadePtr->hudFlags |= 0x40;
    }
    if (s > 0x900) {
        stageFadePtr->hudDamageGauge = s;
        stageFadePtr->hudFlags |= 0x18;
        stageFadePtr->hudAmmoCount = (inv * 199) / 4096;
        stageFadePtr->hudAmmoMarks = inv / 1024;
        stageFadePtr->hudDimMarks = s % 5;
        if (stageFadePtr->hudAmmoMarks < stageFadePtr->hudDimMarks) {
            stageFadePtr->hudDimMarks = stageFadePtr->hudAmmoMarks;
        }
    }
    if (gameDisplayState->hideHud == 0) {
        prim = appendHudInstruments(&stageFadePtr->hudFlags, ot, prim);
    }
    t = (s << 12) / 768;
    if (t > 0x1000) {
        t = 0x1000;
    }
    t = angleSinTable[t & 0x3FFF] >> 2;
    {
        s32 x = t << 2;

        rect.w = (x * 0x140) / 4096;
    }
    if (rect.w > 0x140) {
        rect.w = 0x140;
    }
    rect.h = (t * RENDER_HEIGHT) / 4096;
    rect.y = (RENDER_HEIGHT - rect.h) >> 1;
    rect.x = (0x140 - rect.w) >> 1;
    k = inv << 1;
    prim = drawStageNoiseRect(ot, prim, &rect, k);
    u = stageFadePtr->loadTicks << 6;
    if (u > 0x1000) {
        u = 0x1000;
    }
    k = (u32)((0x1000 - u) * 131) >> 4;
    k &= 0xFF00;
    prim = emitStageEdgeGradients(ot, prim, u, k, (k >> 1) & 0xFF00);
    stageFadePtr->drawFrames++;
    return prim;
}

/* Display strings in link order. Several stage IDs share a title. */
#ifndef REGION_INTERNATIONAL

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel55);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel53);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel51);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel50);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel49);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel48);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel46);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel45);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel44);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel43);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel42);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel41);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel40);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel39);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel38);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel37);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel36);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel35);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel34);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel33);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel32);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel31);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel30);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel28);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel27);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel26);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel25);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel24);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel23);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel22);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel21);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel20);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel19);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel18);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel16);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel15);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel14);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel13);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel12);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel11);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel10);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel9);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel8);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel7);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel6);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel5);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel4);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel3);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel1);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", stageLabel0);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", levelLabel3);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", levelLabel2);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", levelLabel1);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/stage_loading", levelLabel0);

#endif
typedef struct {
    DVECTOR steps[17];
} StageZoom;

static const StageZoom stageZoom = {{
    {0x2000, 0x0028}, {0x1DEB, 0x0028}, {0x1C00, 0x0051},
    {0x19EB, 0x0051}, {0x1800, 0x007A}, {0x15EB, 0x007A},
    {0x1400, 0x007A}, {0x11EB, 0x00A3}, {0x1000, 0x00A3},
    {0x0E66, 0x0547}, {0x0CCC, 0x09EB}, {0x0B33, 0x0E8F},
    {0x0999, 0x1333}, {0x0B33, 0x1266}, {0x0CCC, 0x1199},
    {0x0E66, 0x10CC}, {0x1000, 0x1000}
}};

u_long *drawStageZoom(u_long *ot, u_long *prim)
{
    RECT rect;
    StageZoom zoom;
    int fade, remaining, idx;
    int w, h;
    DVECTOR *scale;

    zoom = stageZoom;
    if (stageFadePtr->readPhase == 1)
        fade = stageFadePtr->readProgress;
    else
        fade = (stageFadePtr->readPhase == 2) << 12;
    if (fade > 0x1000)
        fade = 0x1000;
    remaining = 0x1000 - fade;
    prim = drawStageTitle(ot, prim);
    idx = stageFadePtr->drawFrames;
    if (idx < 0)
        idx = 0;
    if (idx > 16)
        idx = 16;
    scale = &zoom.steps[idx];
    w = scale->vx * 320 / 4096;
    rect.w = w;
    h = scale->vy * RENDER_HEIGHT / 4096;
    rect.h = h;
    rect.x = (320 - w) >> 1;
    rect.y = (RENDER_HEIGHT - h) >> 1;
    prim = drawStageNoiseRect(ot, prim, &rect, remaining * 2);
    stageFadePtr->drawFrames = stageFadePtr->drawFrames + 1;
    return prim;
}

void initStageLoadDisplay(void)
{
    int c;

    stageFadePtr->f5 = 0;
    c = stageFadePtr->loadDisplayMode;
    switch (c) {
    case 0:
        initStageFade();
        break;
    case 1:
        initStageFade();
        break;
    case 2:
        gameDisplayState->framePacketCursor =
            copyDisplayBuffer(gameDisplayState->frameOrderingTable,
                          gameDisplayState->framePacketCursor);
        break;
    }
}

void drawStageLoadDisplay(void)
{
    switch (stageFadePtr->loadDisplayMode) {
    case 0:
        gameDisplayState->framePacketCursor = drawStageHudFade(
            gameDisplayState->sceneOrderingTableSlot,
            gameDisplayState->framePacketCursor);
        break;
    case 1:
        gameDisplayState->framePacketCursor = drawStageZoom(
            gameDisplayState->sceneOrderingTableSlot,
            gameDisplayState->framePacketCursor);
        break;
    case 2:
        gameDisplayState->framePacketCursor = drawStageLoadDotField(
            gameDisplayState->sceneOrderingTableSlot,
            gameDisplayState->framePacketCursor);
        break;
    }
}

static s32 missionExitTick;
static s32 missionBlendTick;
static s32 displayMessageFrame;
u8 missionBlendStarted;
u8 transitionBlendStep;
void updateMissionEvents(void);
void setZeroGravityFlightControl(void);
void setZeroGravityTransitionControl(void);
void setNeutralOrLevelFlightControl(int arg);
int resetTrackedSounds(void);
void resetPanelSelection(void);
void flushPendingObjectRemovals(void);
void queueRadioCue(s32 arg0, s32 arg1);

#ifdef REGION_EUR
void queueSinglePlayTrack(void);
#endif

s32 updateMissionScene(void)
{
    SceneObject *o = sceneObjectSlots[0];
    s32 ret = 0;
    s32 mode;
    s32 n;
    ObjectPose pose;

    updateMissionEvents();
    mode = stageScene->sceneState;
    if (mode & 2) {
        gameDisplayState->flags |= 0x10000000;
        if (missionPhaseState->dispatchCount == 1 && stageScene->sceneArgument == 0 && stageScene->sceneTicks < 0x10) {
            stageScene->packetCursor = drawScreenNoiseFade(stageScene->activeOrderingTable + 1, stageScene->packetCursor, 0x1000 - (stageScene->sceneTicks << 8));
        }
        if (stageScene->sceneTicks == 0) {
            if (CURRENT_MISSION == 0x2A) {
                setZeroGravityTransitionControl();
            } else if (stageScene->sceneArgument == 0 && (CURRENT_MISSION == 6 || CURRENT_MISSION == 0xE || CURRENT_MISSION == 0x2C)) {
                setNeutralOrLevelFlightControl(0);
            } else {
                enterWeaponInhibitedFlight();
            }
            restorePlayerCameraMode();
        }
        if (getPlayerControlFlags() & 0x7000) {
            missionPhaseState->route = 9;
            missionPhaseState->pendingFlags = 5;
            requestSceneChange(8, 1);
            gameDisplayState->flags |= 0x10000000;
            cancelRadioCues();
            requestStreamFadeOut(0);
        } else if (stageScene->sceneTicks > 0x3C && getRadioCueState() == 0) {
            if (CURRENT_MISSION == 0x2A) {
                setZeroGravityFlightControl();
            } else {
                enterArmedFlight();
            }
            setPlayerCameraMode(gameDisplayState->playerCameraChoice);
            requestSceneChange(4, stageScene->sceneArgument);
            gameDisplayState->flags &= ~0x10000000;
            selectDisplayMessage(missionParameters->phaseMessageIds[stageScene->sceneArgument]);
        }
    } else if (mode & 4) {
        if (getPlayerControlFlags() & 0x7000) {
            missionPhaseState->pendingFlags = 5;
            missionPhaseState->route = 9;
            requestSceneChange(8, 1);
            gameDisplayState->flags |= 0x10000000;
            cancelRadioCues();
            requestStreamFadeOut(0);
        } else if (missionPhaseState->phaseFrame == missionParameters->phaseFrameLimits[stageScene->sceneArgument]) {
            missionPhaseState->pendingFlags = 5;
            missionPhaseState->route = 9;
            requestSceneChange(8, 4);
            gameDisplayState->flags |= 0x10000000;
            cancelRadioCues();
            requestStreamFadeOut(0);
        } else if (o->position.vx < missionParameters->minX || missionParameters->maxX < o->position.vx || o->position.vz < missionParameters->minZ || missionParameters->maxZ < o->position.vz
                   || (CURRENT_MISSION == 0x3A && o->position.vy > -0x300000)
                   || (CURRENT_MISSION == 0x2A && (o->position.vy < -0xEA60000 || o->position.vy > 0x3A98000))) {
            if (CURRENT_MISSION != 0x20 && CURRENT_MISSION != 0x2F && CURRENT_MISSION != 0x35) {
                missionPhaseState->pendingFlags = 5;
                missionPhaseState->route = 9;
                requestSceneChange(8, 8);
                gameDisplayState->flags |= 0x10000000;
                cancelRadioCues();
                requestStreamFadeOut(0);
            }
        } else if (missionPhaseState->route == 9) {
            requestSceneChange(8, missionPhaseState->interludeArg);
            gameDisplayState->flags |= 0x10000000;
            if (CURRENT_MISSION == 6) {
                cancelRadioCues();
            }
            requestStreamFadeOut(0);
        }
        n = missionParameters->phaseFrameLimits[stageScene->sceneArgument] - missionPhaseState->phaseFrame;
        if (n == 0x708) {
            selectDisplayMessage(0xA);
            missionPhaseState->timerMode = 1;
            missionPhaseState->timerFrames = n;
        }
        if (n >= 0x708) {
            if (missionPhaseState->timerMode == 1 && missionPhaseState->timerFrames < 0x708) {
                n = missionPhaseState->timerFrames;
            }
            if (n >= 0x708) {
                return ret;
            }
        }
        if (n % 30 == 0) {
            if (n > 300) {
                playGameSample(0x38);
            } else {
                playGameSample(0x39);
            }
        }
    } else if (mode & 8) {
        gameDisplayState->flags |= 0x10000000;
        if ((stageScene->sceneArgument & 0x62) || stageScene->sceneArgument == 0) {
            if (getPlayerControlFlags() & 0x7000) {
                missionPhaseState->route = 9;
                requestSceneChange(8, 1);
                gameDisplayState->flags |= 0x10000000;
#if defined(REGION_JPN) || defined(REGION_INTERNATIONAL)
                requestStreamFadeOut(0);
#endif
                missionPhaseState->blendActive = 0;
                cancelRadioCues();
                missionPhaseState->pendingFlags = 5;
                return 0;
            }
        }
        if (stageScene->sceneArgument != 0) {
            if (stageScene->sceneArgument & 2) {
                n = 0;
            } else if (stageScene->sceneArgument & 0x20) {
                n = 1;
            } else if (stageScene->sceneArgument & 0x40) {
                n = 0x32;
            } else {
                n = 2;
            }
            if (stageScene->sceneTicks == 0) {
                if (CURRENT_MISSION == 0x3A && (stageScene->sceneArgument & 8)) {
                    setNeutralOrLevelFlightControl(0);
                } else if (~stageScene->sceneArgument & 1) {
                    if (CURRENT_MISSION == 0x2A) {
                        setZeroGravityTransitionControl();
                    } else {
                        enterWeaponInhibitedFlight();
                    }
                }
                missionBlendStarted = 0;
            }
            if (CURRENT_MISSION == 6) {
                missionBlendTick = 0x3C;
                displayMessageFrame = 0;
                missionExitTick = 0x5A;
#ifdef REGION_EUR
            } else if (CURRENT_MISSION == 55) {
                displayMessageFrame = 60;
                missionBlendTick = 180;
                missionExitTick = 210;
            } else {
                displayMessageFrame = 50;
                missionBlendTick = 280;
                missionExitTick = 310;
            }
            if (stageScene->sceneTicks == displayMessageFrame / 2 && (stageScene->sceneArgument & 0x22))
                queueSinglePlayTrack();
#else
            } else {
                displayMessageFrame = 0x3C;
                missionBlendTick = 0xB4;
                missionExitTick = 0xD2;
            }
#endif
            if (stageScene->sceneTicks == displayMessageFrame) {
                selectDisplayMessage(n);
            }
            if (stageScene->sceneTicks >= missionBlendTick && missionBlendStarted == 0 && getRadioCueState() == 0) {
                missionPhaseState->blendMode = 2;
                missionPhaseState->blendActive = 1;
                missionBlendStarted = 1;
                missionPhaseState->blendDuration = 0x1E;
                missionPhaseState->blendFrame = 0;
            }
            if (stageScene->sceneTicks >= missionExitTick && missionBlendStarted == 1 && getRadioCueState() == 0 && missionPhaseState->blendActive == 0) {
                if (missionPhaseState->route == 0) {
                    resetTrackedSounds();
                } else {
                    resetFlightSounds();
                }
                cancelRadioCues();
                resetPanelSelection();
                dispatchNextMissionScene();
            }
        } else {
            if (stageScene->sceneTicks == 0) {
                if (missionPhaseState->route != 0) {
                    n = CURRENT_MISSION;
                    enterWeaponInhibitedFlight();
                    if (n == 6 && (missionPhaseState->pendingFlags & 2)) {
                        missionBlendTick = 0;
                        missionExitTick = 0x1E;
                    } else if (n == 0x17) {
                        missionBlendTick = 0x78;
                        missionExitTick = 0x96;
                    } else {
                        missionBlendTick = 0x3C;
                        missionExitTick = 0x5A;
                    }
                } else {
                    missionBlendTick = -1;
                    missionExitTick = 0x5A;
                }
            }
            if (stageScene->sceneTicks == missionBlendTick) {
                missionPhaseState->blendMode = 2;
                missionPhaseState->blendActive = 1;
                missionPhaseState->blendDuration = 0x1E;
                missionPhaseState->blendFrame = 0;
            }
            if (stageScene->sceneTicks >= missionExitTick && getRadioCueState() == 0 && missionPhaseState->blendActive == 0) {
                if (missionPhaseState->route == 0) {
                    resetTrackedSounds();
                } else {
                    resetFlightSounds();
                    resetEffectPools();
                    flushPendingObjectRemovals();
                }
                resetPanelSelection();
                cancelRadioCues();
                dispatchNextMissionScene();
            }
        }
    } else if (mode & 0x10) {
        if (stageScene->sceneTicks == 0 && CURRENT_MISSION == 0x2E && stageScene->sceneArgument == 2) {
            applyTerrainTileChanges(0);
        }
    } else if (mode & 0x20) {
    } else if (mode & 0x40) {
    } else if (mode & 0x400) {
    } else if (mode & 0x800) {
    } else if (mode & 0x2000) {
    } else if (mode & 0x1000) {
    } else if (mode & 0x80) {
    } else if (mode & 0x100) {
    } else if (mode & 0x200) {
    } else if (mode & 0x4000) {
    } else if (mode & 0x8000) {
    } else if (mode & 0x10000) {
    } else if (mode & 0x200000) {
    } else if (mode & 0x100000) {
        if (stageScene->sceneTicks == 0) {
            transitionBlendStep = 0;
            if (CURRENT_MISSION == 6) {
                pose.position.vx = 0xC7C00000;
                pose.position.vy = 0xFF448000;
                pose.position.vz = 0xD7C00000;
                pose.rotation.vx = 0;
                pose.rotation.vy = -0x2000;
                pose.rotation.vz = 0;
                resetPlayerFlightAtPose(&pose);
            } else if (CURRENT_MISSION == 9) {
                pose.position.vx = 0;
                pose.position.vy = 0xFE2B4000;
                pose.position.vz = 0;
                pose.rotation.vx = 0;
                pose.rotation.vy = 0;
                pose.rotation.vz = 0;
                resetPlayerFlightAtPose(&pose);
            }
            setNeutralOrLevelFlightControl(0);
            setPlayerCameraMode(gameDisplayState->playerCameraChoice);
            initFlightSounds();
        }
        if (stageScene->sceneTicks == 0x1E) {
            queueRadioCue(missionPhaseState->transitionCue, 0);
        }
        if (transitionBlendStep == 0 && stageScene->sceneTicks > 0x96 && getRadioCueState() == 0) {
            transitionBlendStep = 1;
        }
        if (transitionBlendStep == 1) {
            missionPhaseState->blendMode = 2;
            missionPhaseState->blendActive = 1;
            transitionBlendStep = 2;
            missionPhaseState->blendDuration = 0x1E;
            missionPhaseState->blendFrame = 0;
        }
        if (transitionBlendStep == 2 && missionPhaseState->blendActive == 0) {
            dispatchNextMissionScene();
            resetFlightSounds();
        }
    }
    return ret;
}
