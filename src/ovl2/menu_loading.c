#include "ovl2/results_menu.h"

int drawGroundLoadProgress(int arg)
{
    Ovl2PolySrcG4 s;
    Ovl2PolySrcG4 *p;
    s32 w;
    int i;

    p = &s;
    p->r0 = 0xE5;
    p->g0 = 0xE5;
    p->abe = 0;
    p->b0 = 0xD5;
    p->r1 = 0xE5;
    p->g1 = 0xE5;
    p->b1 = 0xD5;
    p->r2 = 0xE5;
    p->g2 = 0xE5;
    p->b2 = 0xD5;
    p->r3 = 0xE5;
    p->g3 = 0xE5;
    p->b3 = 0xD5;

    w = OVL2_GS->loadCompletedBytes * 115 / OVL2_GS->loadTotalBytes;
#ifdef REGION_JPN
    if (w >= 0x74)
        w = 0x73;
#else
    if (w >= 0x73)
        w = 0x72;
#endif
    else if (w < 0)
        w = 0;

    p->x0 = 0xC0;
    p->y0 = 0x1A4;
    p->x1 = w + 0xC0;
    p->y1 = 0x1A4;
    p->x2 = 0xC0;
    p->y2 = 0x1AA;
    p->x3 = w + 0xC0;
    p->y3 = 0x1AA;
    arg = (int)emitMenuGouraudQuad(p, (POLY_G4 *)arg, OVL2_GS->activeOrderingTable);

    for (i = 0; i < 6; i++) {
        if (i < OVL2_GS->loadCompletedBytes * 7 / OVL2_GS->loadTotalBytes)
            setDrawSelectionByte(i + 1, 1);
        else
            setDrawSelectionByte(i + 1, 0);
    }
    return arg;
}

int queueGroundLoadingScreenRead(void)
{
    int r;
    int one; /* FAKE(var): the constant 1 is a variable kept in a saved register across the call */

    displayScene->streamReadSlot = 0x71;
    r = streamReadListSize(&displayScene->streamReadSlot, 1);
    r = (int)allocResidentBytes(r);
    one = 1;
    OVL2_CX->assetReadPending = one;
    enqueueStreamReadList(&displayScene->streamReadSlot, 1, r, clearAssetReadPending);
    OVL2_GS->loadTotalBytes = one;
    OVL2_GS->loadCompletedBytes = 0;
    return 1;
}

int waitForGroundLoadingScreenRead(void) {
    return OVL2_CX->assetReadPending == 0;
}

int initGroundLoadingScreen(void)
{
    int *p;

    p = (int *)relocateOffsetList((void *)displayScene->streamReadSlot);
    uploadMenuTimBundle(p[0]);
    if (OVL2_GS->stageGroup == 0)
        uploadMenuTimBundle(p[2]);
    if (OVL2_GS->stageGroup == 1)
        uploadMenuTimBundle(p[3]);
    if (OVL2_GS->stageGroup == 2)
        uploadMenuTimBundle(p[4]);
    if (OVL2_GS->stageGroup == 3)
        uploadMenuTimBundle(p[5]);
    loadSampleBank((void *)p[1]);
    setResidentArenaCursor(p[1]);
    if (OVL2_GS->loadStep == 0)
        setActiveDrawSlotMask(2, (1 << (OVL2_GS->stageGroup + 2)) | 2);
    OVL2_GS->menuVoiceIndices[0] = playGameSample(groundCueIds[OVL2_GS->stageGroup]);
    return 1;
}

int queueGroundBundleRead(void)
{
    int r, size;

    displayScene->streamReadSlot = groundBundleIds[OVL2_CX->missionSlot];
    size = streamReadListSize(&displayScene->streamReadSlot, 1);
    OVL2_GS->loadTotalBytes += size;
    r = (int)allocResidentBytes(size);
    OVL2_GS->lastReadCursor = r;
    OVL2_GS->loadCompletedBytes = 0;
    OVL2_CX->assetReadPending = 1;
    enqueueStreamReadList(&displayScene->streamReadSlot, 1, r, clearAssetReadPending);
    return 1;
}

int pollGroundBundleRead(void) {
    u32 local;
    Ovl2Gs *gs;
    int cur;
    int old;

    getStreamReadProgress(&local);
    gs = OVL2_GS;
    cur = local;
    old = gs->lastReadCursor;
    gs->lastReadCursor = cur;
    cur = cur - old;
    gs->loadCompletedBytes = gs->loadCompletedBytes + cur;
    return OVL2_CX->assetReadPending == 0;
}

extern u8 *groundShadeMap;

int installGroundBundle(void)
{
    int *v;
    int t;
    int *q;

    v = (int *)relocateOffsetList((void *)displayScene->streamReadSlot);
    OVL2_GS->groundBundle = v;
    OVL2_GS->viewCommands = (GroundCommand *)v[2];
    q = OVL2_GS->groundBundle;
    groundShadeMap = (u8 *)q[0];
    uploadMenuTimBundle(OVL2_GS->groundBundle[7]);
    uploadMenuTimBundle(OVL2_GS->groundBundle[8]);
    t = menuStreamChoices[OVL2_CX->missionSlot * 4 + OVL2_CX->debriefMediaVariant][1];
    if (t == 0) {
        uploadMenuTim(*(int *)relocateOffsetList((void *)OVL2_GS->groundBundle[4]));
    } else if (t == 1) {
        uploadMenuTim(*(int *)relocateOffsetList((void *)OVL2_GS->groundBundle[5]));
    }
    setResidentArenaCursor(OVL2_GS->groundBundle[7]);
    OVL2_GS->f120 = (int *)relocateOffsetList((void *)OVL2_GS->groundBundle[1]);
    return 1;
}

int queueSharedMenuBundleRead(void)
{
    int r;

    displayScene->streamReadSlot = 0x72;
    r = streamReadListSize(&displayScene->streamReadSlot, 1);
    r = (int)allocResidentBytes(r);
    OVL2_GS->lastReadCursor = r;
    OVL2_CX->assetReadPending = 1;
    enqueueStreamReadList(&displayScene->streamReadSlot, 1, r, clearAssetReadPending);
    return 1;
}

int pollSharedMenuBundleRead(void)
{
    u32 t;
    int old;
    Ovl2Gs *p;

    getStreamReadProgress(&t);
    p = OVL2_GS;
    old = p->lastReadCursor;
    p->lastReadCursor = t;
    p->loadCompletedBytes += (int)t - old;
    if (OVL2_CX->assetReadPending == 0)
    {
        requestGameVoiceKeyOff(p->menuVoiceIndices[0]);
        return 1;
    }
    return 0;
}

int installSharedMenuBundle(void)
{
    s32 **v;
    int a;
    s32 **scripts;

    v = relocateOffsetList((void *)displayScene->streamReadSlot);
    menuGraphics[6] = (int)v;
    loadSampleBank(v[8]);
    uploadMenuTimBundle(*(int *)(menuGraphics[6] + 0x1C));
    setResidentArenaCursor(*(int *)(menuGraphics[6] + 0x1C));
    menuGraphics[0x2B] = *(int *)(menuGraphics[6] + 0x14);
    menuGraphics[0x55] = (int)allocResidentBytes(0x80);
    a = (int)allocResidentBytes(0x10);
    menuGraphics[0x6F] = a;
    copyOffsetListPointers((int **)(menuGraphics[6] + 0x10), (int **)a);
    menuGraphics[0x56] = (int)relocateOffsetList(((s32 **)menuGraphics[6])[3]);
    scripts = relocateOffsetList(((s32 **)menuGraphics[6])[2]);
    menuGraphics[0x57] = (int)scripts;
    setDrawScriptBank(scripts, 0x1B, 0);
    buildCardHeader((s32 **)menuGraphics[6], *(s32 **)(menuGraphics[6] + 4));
    initMenuEffects();
    return 1;
}

int dismissGroundLoadingScreen(void)
{
    if (getMenuRampState(1) != 2)
    {
        char *p = gameDisplayState;
        if (!(((Ovl2Ctx *)p)->pressed & 0x10))
            return 0;
        if (((Ovl2Ctx *)p)->held & 0x2F)
            return 0;
    }
    setActiveDrawSlotMask(2, 0);
    return 2;
}

int startGroundLoadRamp(void)
{
    setMenuRamp(1, 1, 0, 10);
    return 2;
}

int waitForGroundLoadRamp(void)
{
    if (getMenuRampState(1) == 2)
        return 3;
    return 0;
}

int func_800FBC40(void) { return 0; }

int initGroundLoadNotices(void)
{
    GameDisplayState *p;

    ((char *)menuGraphics)[0x7C] = 0;
    ((char *)menuGraphics)[0x7D] = 0;
    OVL2_GS->packetCursor = OVL2_GS->packetBuffers[OVL2_CX->displayBufferIndex];
    setDrawScriptBank(relocateOffsetList(drawBundleB), 8, 2);
    setActiveDrawSlotMask(2, 0);
    setMenuRamp(1, 1, 0, 0x78);
    if (OVL2_CX->transitionFlag == 1) {
        setActiveDrawSlotMask(2, 0x40);
        menuGraphics[0x14] = 0x78;
        p = (GameDisplayState *)gameDisplayState;
        p->menuRecordBlock.missionCrashes[p->missionSlot] += (s16)p->stageCrashCount;
        p->menuRecordBlock.totalCrashes += (s16)p->stageCrashCount;
    }
    if (OVL2_CX->menuModeFlags & 1) {
        setActiveDrawSlotMask(2, 0x80);
        menuGraphics[0x14] = 0x78;
    }
    return 0x4000000;
}

int showGroundLoadNotices(void)
{
    if (OVL2_CX->menuModeFlags & 8)
        return 0x4000000;
    if (OVL2_CX->transitionFlag == 0 && !(OVL2_CX->menuModeFlags & 1))
        return 0x4000000;
    OVL2_GS->activeOrderingTable = OVL2_GS->ot[OVL2_CX->displayBufferIndex];
    ClearOTagR(OVL2_GS->activeOrderingTable, 0x10);
    setaddr(OVL2_GS->activeOrderingTable, getaddr(OVL2_CX->sceneOrderingTableSlot)),
    setaddr(OVL2_CX->sceneOrderingTableSlot, OVL2_GS->activeOrderingTable + 15);
    OVL2_GS->packetCursor = OVL2_GS->packetBuffers[OVL2_CX->displayBufferIndex];
    beginOverlayTextFrame(OVL2_GS->activeOrderingTable);
    selectOverlayFont(7);
    setOverlayTextBlend(-1);
    configureOverlayTextTween(1, 1, 1);
    setOverlayTextTweenTime(1);
    setOverlayTextColor(0x18, 0xB8, 0xD0);
    if (OVL2_CX->transitionFlag == 1) {
        setOverlayTextPosition(0xCA, 0x9B);
        printOverlayQuadText(linkLostLabel);
    }
    if (OVL2_CX->menuModeFlags & 1) {
        setOverlayTextPosition(0xE9, 0x91);
        printOverlayQuadText(rebootLabel);
    }
    if (OVL2_CX->pressed & 0x10) {
        if ((OVL2_CX->held & 0x2F) == 0)
            return 0x4000000;
    }
    if (OVL2_GS->animationTick > 0) {
        OVL2_GS->animationTick--;
        OVL2_GS->packetCursor = emitMenuDrawScripts(OVL2_GS->packetCursor);
        return 0;
    }
    return 0x4000000;
}

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/menu_loading", linkLostLabel);
INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/menu_loading", rebootLabel);

int stepGroundLoadingScreen(void)
{
    int r;
    int f;

    OVL2_GS->packetCursor = OVL2_GS->packetBuffers[OVL2_CX->displayBufferIndex];
    OVL2_CX->transitionFlag = 0;
    f = OVL2_CX->menuModeFlags;
    OVL2_CX->menuModeFlags = f & ~1;
    if (OVL2_GS->loadStep != 0) {
        OVL2_GS->f88 = 0;
        OVL2_GS->sceneEntryStep = 0;
        return 0x4000000;
    }
    if (f & 8) return 0x4000000;
    if (OVL2_CX->recordConfirmed == 1) return 0x4000000;
    if (OVL2_CX->pictureListIndex != 0) return 0x4000000;
    if (OVL2_CX->missionSlot == 0x3B) return 0x4000000;
    r = groundLoadingScreenSteps[OVL2_GS->menuPhase]();
    OVL2_GS->activeOrderingTable = OVL2_GS->ot[OVL2_CX->displayBufferIndex];
    ClearOTagR(OVL2_GS->activeOrderingTable, 0x10);
    setaddr(OVL2_GS->activeOrderingTable, getaddr(OVL2_CX->sceneOrderingTableSlot)),
    setaddr(OVL2_CX->sceneOrderingTableSlot, OVL2_GS->activeOrderingTable + 15);
    OVL2_GS->packetCursor = drawGroundLoadProgress(OVL2_GS->packetCursor);
    OVL2_GS->packetCursor = emitMenuDrawScripts(OVL2_GS->packetCursor);
    if (r == 0) return 0;
    if (r == 1) {
        OVL2_GS->menuPhase++;
        return 0;
    }
    if (r == 2) {
        OVL2_GS->f88 = 0;
        OVL2_GS->sceneEntryStep = 0;
        OVL2_GS->loadStep = 1;
        return 0x4000000;
    }
    return 0;
}

void allocateOverlaySceneBuffers(void)
{
    int i;

#ifndef REGION_JPN
    allocateMenuPalettes();
#endif
    for (i = 0; i < 2; i++) {
        stageScene->orderingTables[i] = (int)allocResidentBytes(0x100);
        stageScene->packetBuffers[i] = (int)allocResidentBytes(0x4800);
    }
    stageScene->activeOrderingTable = stageScene->orderingTables[OVL2_CX->displayBufferIndex];
    stageScene->packetCursor = stageScene->packetBuffers[OVL2_CX->displayBufferIndex];
    sceneObjectSlots = (Ovl2Obj **)allocResidentBytes(0x100);
    extendedSceneObjects = sceneObjectSlots + 32;
    for (i = 0; i < 2; i++) {
        (sceneObjectSlots[i] = (Ovl2Obj *)allocResidentBytes(0x58))->flags = 0;
    }
    for (i = 2; i < 0x20; i++) {
        (sceneObjectSlots[i] = (Ovl2Obj *)allocResidentBytes(0x5C))->flags = 0;
    }
    for (i = 0; i < 0x20; i++) {
        sceneObjectSlots[i]->modelFlags = 0;
        sceneObjectSlots[i]->modelFrameQ12 = 0;
    }
    for (i = 0; i < 0x20; i++) {
        (extendedSceneObjects[i] = (Ovl2Obj *)allocResidentBytes(0x94))->flags = 0;
    }
    /* Retail requests one word. The other 63 entries overlap the next nine allocations. */
    stageScene->nearModels = (int *)allocResidentBytes(4);
    for (i = 0; i < 0x40; i++)
        stageScene->nearModels[i] = (int)allocResidentBytes(0x1C);
}

void initOverlaySceneLighting(void)
{
    SVECTOR v;
    SVECTOR r;
    MATRIX m;
    short *a;
    short *b;
    int *c;
    char *p;

    v.vz = 0x1000;
    p = (char *)stageScene;
    v.vx = 0;
    v.vy = 0;
    a = (short *)(p + 0x8C);
    b = (short *)(p + 0x6C);
    a[0] = 0x800;
    a[3] = 0x800;
    a[6] = 0x800;
    a[1] = 0;
    a[4] = 0;
    a[7] = 0;
    a[2] = 0;
    a[5] = 0;
    a[8] = 0;
    c = (int *)(p + 0xAC);
    b[0] = 0;
    b[1] = 0;
    b[2] = 0;
    b[3] = 0;
    b[4] = 0;
    b[5] = 0;
    b[6] = 0;
    b[7] = 0;
    b[8] = 0;
    c[0] = 0x54;
    c[1] = 0x54;
    c[2] = 0x54;
    r.vx = 0;
    r.vy = 0;
    r.vz = 0;
    RotMatrixYXZ(&r, &m);
    ApplyMatrixSV(&m, &v, (SVECTOR *)b);
    r.vx = 0;
    r.vy = 0;
    r.vz = 0;
    RotMatrixYXZ(&r, &m);
    ApplyMatrixSV(&m, &v, (SVECTOR *)(p + 0x72));
}

void initOverlaySceneCamera(void)
{
    SVECTOR buf;
    Ovl2Cam *p;

    memset(&buf, 0, sizeof(buf));
    stageScene->activeCamera = &stageScene->camera;
    initCamera(stageScene->activeCamera, 200, 8000, 0x6D60, &buf);
    initOverlaySceneLighting();
    p = stageScene;
    p->activeCamera->positionX = 0;
    p->activeCamera->positionY = 0xFFE00000;
    p->activeCamera->positionZ = 0;
    p->activeCamera->angleX = -0x1000;
    p->activeCamera->angleY = 0;
    p->activeCamera->angleZ = 0;
    p->cameraMatrix.t[2] = 0;
    p->cameraMatrix.t[1] = 0;
    p->cameraMatrix.t[0] = 0;
    p->viewMatrix.t[2] = 0;
    p->viewMatrix.t[1] = 0;
    p->viewMatrix.t[0] = 0;
    buildYxzRotationQ12((SVECTOR *)&p->activeCamera->angleX, &p->cameraMatrix);
    TransposeMatrix(&stageScene->cameraMatrix, &stageScene->viewMatrix);
    halveGroundMatrixRowsXZ(&stageScene->viewMatrix);
    SetGeomOffset(0, 0);
    SetGeomScreen(stageScene->activeCamera->projectionScale);
}

void resetPictureMovieDecoder(void) {
    DecDCTReset(0);
    DecDCToutCallback(uploadPictureMovieSlice);
    DecDCTvlcBuild(menuMovieDecoder->vlcTable);
    menuMovieDecoder->stopRequested = 0;
    menuMovieDecoder->outputDone = 1;
}

void configurePictureMovieBuffers(MovieDecoderInit *a)
{
    MenuMovieDecoder *p, *q;
    int i;
    char *dst;
    u16 t;

    p = menuMovieDecoder;
    p->streamId = a->stream;
    p->streamRingBytes = a->size;
    p->streamRingAddress = (int)a->buffer;
    p->input[0] = (u_int *)a->input[0];
    p->input[1] = (u_int *)a->input[1];
    /* FAKE(expr): advance the decoder base and keep output at offset 0x10. */
    dst = (char *)p;
    for (i = 0; i < 10; i++) {
        *(u_int **)(dst + 0x10) = (u_int *)a->output[i];
        dst += sizeof(p->output[0]);
    }
    menuMovieDecoder->rgb24 = a->mode;
    menuMovieDecoder->pageRects[0].a = a->phase[0].x;
    menuMovieDecoder->pageRects[0].b = a->phase[0].y;
    menuMovieDecoder->pageRects[1].a = a->phase[1].x;
    t = a->phase[1].y;
    menuMovieDecoder->pageRects[0].c = 0;
    menuMovieDecoder->pageRects[0].d = 0;
    menuMovieDecoder->pageRects[1].c = 0;
    menuMovieDecoder->pageRects[1].d = 0;
    menuMovieDecoder->pageRects[1].b = t;
    menuMovieDecoder->sliceX = a->phase[0].x;
    menuMovieDecoder->sliceY = a->phase[0].y;
    if (a->mode == 0)
        menuMovieDecoder->sliceWidth = 0x10;
    else
        menuMovieDecoder->sliceWidth = 0x18;
    q = menuMovieDecoder; /* FAKE(var): separate reset pointer keeps the reload before the f4E store. */
    q->outputIndex = 0;
    q->inputIndex = 0;
    q->sliceHeight = 0;
    menuMovieDecoder->frameHeight = 0;
    menuMovieDecoder->frameWidth = 0;
    menuMovieDecoder->sliceWords = 0;
    menuMovieDecoder->writePage = 0;
    menuMovieDecoder->outputDone = 0;
    menuMovieDecoder->stopRequested = 0;
    menuMovieDecoder->decodeStopLatched = 0;
    menuMovieDecoder->timeout = 0x12C;
}

void markPictureMovieStreamEnded(s32 result)
{
    menuMovieDecoder->stopRequested = 1;
}

char *initPictureMovieDecoderArena(int streamId, int rgb24, char *buf, unsigned ringBytes, unsigned inputSize,
                                   unsigned outputSize, int page0X, int page0Y, int page1X, int page1Y)
{
    MovieDecoderInit s;
    int i;

    menuMovieDecoder = (MenuMovieDecoder *)buf;
    buf += sizeof(*menuMovieDecoder);
    ringBytes = ((ringBytes + 3) >> 2) << 2;
    s.buffer = buf;
    buf = buf + ringBytes;
    s.stream = streamId;
    s.size = ringBytes;
    s.input[0] = buf;
    inputSize = (inputSize + 3) >> 2;
    outputSize = (outputSize + 3) >> 2;
    buf = buf + inputSize * 4;
    s.input[1] = buf;
    buf = buf + inputSize * 4;
    for (i = 0; i < 10; i++) {
        s.output[i] = buf;
        buf = buf + outputSize * 4;
    }
    s.phase[0].x = page0X;
    s.phase[0].y = page0Y;
    s.phase[1].x = page1X;
    s.phase[1].y = page1Y;
    s.mode = rgb24;
    configurePictureMovieBuffers(&s);
    resetPictureMovieDecoder();
    requestStreamReset(0, 0);
    return buf;
}

void queuePictureMoviePlayback(void)
{
    enqueueStreamPlayback(menuMovieDecoder->streamId, menuMovieDecoder->streamRingAddress,
                  menuMovieDecoder->streamRingBytes, 0x1000, markPictureMovieStreamEnded);
}

int primePictureMovieFrame(int nonblocking)
{
    volatile int cnt;

    if (nonblocking != 0) {
        if (expandPictureMovieFrameVlc(menuMovieDecoder))
            return 1;
        if (--menuMovieDecoder->timeout < 0)
            menuMovieDecoder->stopRequested = 1;
        return 0;
    }
    cnt = 120;
    while (!expandPictureMovieFrameVlc(menuMovieDecoder)) {
        pumpStreamQueue();
        VSync(0);
        if (--cnt < 0) {
            menuMovieDecoder->stopRequested = 1;
            break;
        }
    }
    return 1;
}

int decodeAvailablePictureMovieFrame(int nonblocking)
{
    if (menuMovieDecoder->stopRequested)
        return 1;
    if (expandPictureMovieFrameVlc(menuMovieDecoder)) {
        menuMovieDecoder->outputDone = 0;
        DecDCTin(menuMovieDecoder->input[menuMovieDecoder->inputIndex], menuMovieDecoder->rgb24 | 2);
        DecDCTout(menuMovieDecoder->output[menuMovieDecoder->outputIndex], menuMovieDecoder->sliceWords);
        syncPictureMovieFrameOutput(menuMovieDecoder, nonblocking);
        menuMovieDecoder->timeout = 300;
    } else if (menuMovieDecoder->timeout > 0) {
        menuMovieDecoder->timeout--;
    } else {
        menuMovieDecoder->stopRequested = 1;
    }
    return 0;
}

int syncPictureMovieFrameOutput(MenuMovieDecoder *a0, int a1)
{
    volatile int cnt;
    volatile int t;
    int r;

    cnt = 0x40000;
    if (a1 != 0) {
        r = a0->outputDone;
    } else {
        while ((r = a0->outputDone) == 0) {
            t = menuMovieDecoder->stopRequested;
            cnt = cnt - 1;
            if (cnt <= 0 || t != 0) {
                a0->outputDone = 1;
                a0->writePage = (a0->writePage == 0);
                a0->sliceX = a0->pageRects[a0->writePage].a;
                a0->sliceY = a0->pageRects[a0->writePage].b;
            }
        }
    }
    return r;
}

void uploadPictureMovieSlice(void)
{
    LoadImage((RECT *)&menuMovieDecoder->sliceX, (u_long *)menuMovieDecoder->output[menuMovieDecoder->outputIndex]);
    if (menuMovieDecoder->outputIndex < 9)
        menuMovieDecoder->outputIndex = menuMovieDecoder->outputIndex + 1;
    else
        menuMovieDecoder->outputIndex = 0;
    menuMovieDecoder->sliceX = menuMovieDecoder->sliceX + menuMovieDecoder->sliceWidth;
    if ((short)menuMovieDecoder->sliceX <
        menuMovieDecoder->pageRects[menuMovieDecoder->writePage].a + menuMovieDecoder->pageRects[menuMovieDecoder->writePage].c) {
        DecDCTout(menuMovieDecoder->output[menuMovieDecoder->outputIndex], menuMovieDecoder->sliceWords);
    } else {
        menuMovieDecoder->outputDone = 1;
        menuMovieDecoder->writePage = menuMovieDecoder->writePage ^ 1;
        menuMovieDecoder->sliceX = menuMovieDecoder->pageRects[menuMovieDecoder->writePage].a;
        menuMovieDecoder->sliceY = menuMovieDecoder->pageRects[menuMovieDecoder->writePage].b;
    }
}

int expandPictureMovieFrameVlc(MenuMovieDecoder *p)
{
    u_int *t;
    int v;
    int a;

    if (OVL2_GS->needsMovieChunk == 1) {
        if (acquireStreamChunk(&t, &menuStreamHeader) != 0)
            return 0;
        OVL2_GS->needsMovieChunk = 0;
        if (menuStreamHeader->chunkKey == 0)
            p->stopRequested = 1;
        p->chunkKey = menuStreamHeader->chunkKey;
        a = menuStreamHeader->frameHeight;
        if (p->frameHeight != a) {
            p->frameHeight = a;
            p->sliceWords = (a * p->sliceWidth) >> 1;
            p->sliceHeight = a;
            p->pageRects[1].d = a;
            p->pageRects[0].d = a;
        }
        if (p->frameWidth != menuStreamHeader->widthOrFrameCount) {
            v = menuStreamHeader->widthOrFrameCount;
            p->frameWidth = v;
            if (p->rgb24)
                v = v * 3 >> 1;
            p->pageRects[1].c = v;
            p->pageRects[0].c = v;
        }
        p->inputIndex ^= 1;
        DecDCTvlcSize2(DecDCTBufSize(t) / 4 + 1);
        if (DecDCTvlc2(t, p->input[p->inputIndex], p->vlcTable) == 1)
            return 0;
        OVL2_GS->needsMovieChunk = 1;
        releaseStreamChunk(menuStreamHeader);
        return 1;
    }
    if (OVL2_GS->needsMovieChunk != 0)
        return 1;
    if (DecDCTvlc2(0, 0, p->vlcTable) != 1) {
        OVL2_GS->needsMovieChunk = 1;
        releaseStreamChunk(menuStreamHeader);
        return 1;
    }
    return 0;
}

void beginPictureMovie(void)
{
    RECT s;
    int a, b, c, d;
    int v;
    int *f = (int *)gameDisplayState;
    int m = 0x10000000;
    DisplayControl *p = displayControl;
    *f |= m;
    p->vsyncMode = 0;

    movieRequest = (MovieRequest *)allocResidentBytes(sizeof(MovieRequest));
    movieRequest->packets[0] = (u_long *)allocResidentBytes(0x400);
    movieRequest->packets[1] = (u_long *)allocResidentBytes(0x400);
    a = 0x340;
    b = 0x100;
    c = 0x180;
    d = 0xC0;
    movieRequest->state = 0;
    movieRequest->pos[0].x = a;
    movieRequest->pos[0].y = b;
    movieRequest->pos[1].x = a;
    movieRequest->pos[1].y = c;
    movieRequest->width = d;
    movieRequest->height = 0x80;
    movieRequest->offsetX = 0;
    movieRequest->offsetY = 0;
    v = OVL2_GS->pictureStreamId;
    if (v)
        movieRequest->streamId = v;
    movieRequest->rgb24 = 0;
    movieRequest->vramBackup = 0;
    movieRequest->timeout = 0x78;
    s.x = a;
    s.y = b;
    s.w = d;
    s.h = 0x80;
    ClearImage(&s, 0, 0, 0);
    s.x = a;
    s.y = c;
    ClearImage(&s, 0, 0, 0);
    OVL2_GS->pictureMovieState = 0x8000;
    menuGraphics[0x46] = 1;
}

void finishPictureMovie(void) {
    RECT s;
    int mask;

    mask = 0xEFFFFFFF;
    *(int *)gameDisplayState = *(int *)gameDisplayState & mask;
    s.x = 0x340;
    s.y = 0x100;
    s.w = 0xC0;
    s.h = 0x80;
    ClearImage(&s, 0, 0, 0);
    s.x = 0x340;
    s.y = 0x180;
    ClearImage(&s, 0, 0, 0);
    OVL2_GS->pictureComplete = 1;
    setResidentArenaCursor((int)menuMovieDecoder);
}
