#include "ovl2/picture_pages.h"

int queuePictureRequest(void)
{
    Ovl2PictView *p = OVL2_PIC;
    PictureRequest *q;

    if (p->streamEnabled == 0)
        return 0;
    q = &p->request;
    if (OVL2_GS->pictureStreamId == 0)
        q->id = 0x912;
    else
        q->id = OVL2_GS->pictureStreamId;
    q->fadeEnabled = 0;
    q->fadeTicks = 0;
    q->sectorSkip = 0;
    q->nextTrack = 0;
    enqueueStreamTrackList(q, 1, 0);
    return 1;
}

int cancelPictureRequest(void)
{
    if (OVL2_PIC->streamEnabled == 0)
    {
        return 0;
    }
    requestStreamReset(0, 0);
    return 1;
}

int queueCurrentPictureRead(void)
{
    char *p = (char *)pictureViewer;
    int r, one;

    if (*(int *)(p + 0xC) == 0) {
        return 0;
    }
    displayScene->streamReadSlot = pictureRecords[*((BriefingPageView *)p)->current].fileId;
    r = (int)allocResidentBytes(streamReadListSize(&displayScene->streamReadSlot, 1));
    one = 1;
    OVL2_CX->assetReadPending = one;
    enqueueStreamReadList(&displayScene->streamReadSlot, 1, r, clearAssetReadPending);
    return 1;
}

#define PICTURE_BASE ((char *)pictureViewer)
void initPictureList(void)
{
    Ovl2Ctx *c;
    char *q, *p;
    int *e;
    int v;
    int i;
    char *n;

    q = (char *)allocResidentBytes(0x18A0);
    n = gameDisplayState;
    *(short *)q = 0;
    *(short *)(q + 2) = 1;
    ((PictureViewer *)q)->frameCounter = 0;
    pictureViewer = (PictureViewer *)q;
    c = (Ovl2Ctx *)n;
    c->menuModeFlags = (c->menuModeFlags | 0x40) & ~0x80;
    initInputSprites();
    c = (Ovl2Ctx *)gameDisplayState;
    e = (*(int ***)((char *)menuGraphics + 0x120))[c->debriefMediaVariant + 1];
    *(int **)(PICTURE_BASE + 8) = e;
    v = *e;
    *(int **)(PICTURE_BASE + 0x18) = e + 1;
    *(int *)(PICTURE_BASE + 0xC) = v;
    *(int **)(PICTURE_BASE + 0x189C) = *(int **)(PICTURE_BASE + 8) + (c->pictureListIndex + 1);
    *(int *)(PICTURE_BASE + 0xC) -= c->pictureListIndex;
    queueCurrentPictureRead();
    *(char *)(PICTURE_BASE + 0xF2E) = 0;
    OVL2_PIC->textState = 0;
    p = PICTURE_BASE;
    for (i = 15; i >= 0; i--)
        ((Ovl2PanelView *)p)->panels[i].kind = 0;
    p = PICTURE_BASE;
    for (i = 15; i >= 0; i--)
        *(short *)(p + 0x1450 + i * 0x20) = 0;
    if (*(int *)(PICTURE_BASE + 0xC) != 0) {
        OVL2_GS->menuStep = 1;
        setActiveDrawSlotMask(0, 0);
    } else {
        OVL2_GS->menuStep = 3;
        initDrawSlotMotion(0, 0xF);
        setActiveDrawSlotMask(0, 0x8000);
    }
    *(int *)(PICTURE_BASE + 0xF30) = 0x8000;
    *(int *)(PICTURE_BASE + 0x28) = usesRectangularPictureFrame(pictureRecords[*((BriefingPageView *)pictureViewer)->current].category);
    *(int *)(PICTURE_BASE + 0x1C) = pictureDrawSlotForCategory(pictureRecords[*((BriefingPageView *)pictureViewer)->current].category);
    playGameSample(0x5A);
}

/* Single-picture entry uses the same allocation as the list viewer. */
typedef struct {
    s16 picturesAdvanced, scriptActive;
    char pad4[8];
    int remaining, frameCounter;
    void *f14;
    short *first;
    int action;
    char pad20[0xF2E - 0x20];
    u8 fF2E, fF2F;
    int baseDrawSlotMask;
    int fF34, textState;
    char padF3C[12];
    u8 fF48, fF49;
    char padF4A[0x189C - 0xF4A];
    short *current;
} PictureState;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(PictureState) == 0x18A0, "picture allocation");
_Static_assert(__builtin_offsetof(PictureState, first) == 0x18, "picture list");
_Static_assert(__builtin_offsetof(PictureState, action) == 0x1C, "picture action");
_Static_assert(__builtin_offsetof(PictureState, textState) == 0xF38, "picture text flag");
_Static_assert(__builtin_offsetof(PictureState, current) == 0x189C, "picture cursor");
#endif
#define SINGLE_PIC ((PictureState *)pictureViewer)

void initStagePictureList(void)
{
    unsigned long p;
    int *e;
    int i;

    OVL2_CX->menuModeFlags = (OVL2_CX->menuModeFlags | 0x80) & ~0x40;
    switch (stagePictureModes[OVL2_CX->missionSlot]) {
    case 0:
        OVL2_GS->sceneResult = 0x60000002;
        OVL2_CX->menuEntryMode = 1;
        break;
    case 1:
        break;
    case 2:
        if (OVL2_CX->missionSlot == 16)
            OVL2_CX->menuStreamIndex = 8;
        if (OVL2_CX->missionSlot == 37) {
            OVL2_CX->menuStreamIndex = 26;
            OVL2_CX->missionSlot = 57;
        }
        OVL2_CX->returnSceneIndex = 2;
        OVL2_CX->menuEntryMode = 1;
        OVL2_GS->sceneResult = 0x60000005;
        break;
    }
    pictureViewer = (PictureViewer *)allocResidentBytes(0x18A0);
    initInputSprites();
    SINGLE_PIC->picturesAdvanced = 0;
    SINGLE_PIC->scriptActive = 1;
    SINGLE_PIC->frameCounter = 0;
    e = (*(int ***)((char *)menuGraphics + 0x120))[0];
    *(int **)(PICTURE_BASE + 8) = e;
    SINGLE_PIC->remaining = *e;
    SINGLE_PIC->first = (short *)(*(int **)(PICTURE_BASE + 8) + 1);
    SINGLE_PIC->current = (short *)(*(int **)(PICTURE_BASE + 8) + (OVL2_CX->pictureListIndex + 1));
    SINGLE_PIC->remaining -= OVL2_CX->pictureListIndex;
    queueCurrentPictureRead();
    SINGLE_PIC->fF2E = 0;
    SINGLE_PIC->textState = 0;
    setActiveDrawSlotMask(1, 0);
    SINGLE_PIC->baseDrawSlotMask = 0x8000;
    setDrawScriptBank((s32 **)menuGraphics[0x57], 0x1B, 0);
    SINGLE_PIC->fF48 = 0;
    SINGLE_PIC->fF49 = 0;
    p = (unsigned long)pictureViewer + 0x960;
    for (i = 15; i >= 0; i--) {
        ((Ovl2Panel *)(p + 0x52C))->kind = 0;
        p -= 0xA0;
    }
    p = (unsigned long)pictureViewer + 0x1E0;
    for (i = 15; i >= 0; i--) {
        *(short *)(p + 0x1450) = 0;
        p -= 0x20;
    }
    OVL2_GS->menuStep = 1;
    *(int *)(PICTURE_BASE + 0x28) = usesRectangularPictureFrame(pictureRecords[*SINGLE_PIC->current].category);
    SINGLE_PIC->action = pictureDrawSlotForCategory(pictureRecords[*SINGLE_PIC->current].category);
    if (pictureRecords[*SINGLE_PIC->current].category == 10 && SINGLE_PIC->remaining) {
        OVL2_GS->sceneResult = 0x60000005;
        OVL2_CX->returnSceneIndex = 3;
        OVL2_CX->pictureListIndex++;
        OVL2_CX->menuEntryMode = 2;
        OVL2_CX->menuStreamIndex = pictureSelectionIds[*SINGLE_PIC->current - 8];
        unlockDetailsForPicture(*SINGLE_PIC->current);
    }
}
#undef PICTURE_BASE

void initSinglePicture(void)
{
    unsigned long p;
    PictureState *q;
    Ovl2Gs *n;
    int i;

    pictureViewer = (PictureViewer *)allocResidentBytes(0x18A0);
    initInputSprites();
    q = SINGLE_PIC;
    q->scriptActive = 1;
    q->picturesAdvanced = 0;
    q->frameCounter = 0;
    n = (Ovl2Gs *)menuGraphics;
    q->remaining = 1;
    q->first = &n->singlePictureId;
    q->current = &n->singlePictureId;
    queueCurrentPictureRead();
    SINGLE_PIC->fF2E = 0;
    SINGLE_PIC->textState = 0;
    resetDrawSlotOffset(0, 0x15);
    resetDrawSlotOffset(0, 0xE);
    setMenuRamp(0xB, 1, 0, 0x19);
    SINGLE_PIC->baseDrawSlotMask = 0x204001;
    setActiveDrawSlotMask(0, 0x204001);
    SINGLE_PIC->fF48 = 0;
    SINGLE_PIC->fF49 = 0;
    p = (unsigned long)pictureViewer + 0x960;
    for (i = 15; i >= 0; i--) {
        ((Ovl2Panel *)(p + 0x52C))->kind = 0;
        p -= 0xA0;
    }
    p = (unsigned long)pictureViewer + 0x1E0;
    for (i = 15; i >= 0; i--) {
        *(short *)(p + 0x1450) = 0;
        p -= 0x20;
    }
    /* Both lookups write the same field in this path. */
    SINGLE_PIC->action = usesRectangularPictureFrame(pictureRecords[*SINGLE_PIC->current].category);
    SINGLE_PIC->action = pictureDrawSlotForCategory(pictureRecords[*SINGLE_PIC->current].category);
    OVL2_GS->menuStep = 4;
    playGameSample(0x5A);
}
#undef SINGLE_PIC

void stepPictureListFadeIn(void)
{
    if (((int *)pictureViewer)[4]++ < 0x20) {
        displayControl->clearR = (((int *)pictureViewer)[4] + 1) * 143 / 32;
        displayControl->clearG = (((int *)pictureViewer)[4] + 1) * 135 / 32;
        displayControl->clearB = (((int *)pictureViewer)[4] + 1) * 83 / 32;
        displayControl->requestFlags |= 8;
    } else {
        startMenuTrail();
        ((int *)pictureViewer)[4] = 0;
        OVL2_GS->menuStep = 2;
    }
}

void stepStagePictureFadeIn(void)
{
    if (((int *)pictureViewer)[4]++ < 0x20) {
        displayControl->clearR = (((int *)pictureViewer)[4] + 1) * 143 / 32;
        displayControl->clearG = (((int *)pictureViewer)[4] + 1) * 135 / 32;
        displayControl->clearB = (((int *)pictureViewer)[4] + 1) * 83 / 32;
        displayControl->requestFlags |= 8;
    } else {
        startMenuTrail();
        ((int *)pictureViewer)[4] = 0;
        OVL2_GS->menuStep = 2;
    }
}

void advancePictureListAfterEffect(void)
{
    if (((MenuEffectState *)menuEffects)->ringState == 2) {
        if (OVL2_CX->menuEntryMode == 1) {
            if (((PictureState *)pictureViewer)->remaining != 0) {
                initDrawSlotMotion(0, 0xF);
                setActiveDrawSlotMask(0, 0x8000);
                OVL2_GS->menuStep = 3;
            } else {
                reverseDrawSlotMotion(0, 0xF);
                OVL2_GS->menuStep = 0xF;
            }
        } else if ((unsigned short)(*(unsigned short *)(gameDisplayState + 0x954) - 2) < 2 &&
                   ((PictureState *)pictureViewer)->remaining == 0) {
            OVL2_GS->menuBank = 0;
            OVL2_GS->menuPhase = 0;
            OVL2_GS->menuChoice = 4;
            setResidentArenaCursor((int)pictureViewer);
            initDrawSlotMotion(0, 0);
            initDrawSlotMotion(0, 1);
            setActiveDrawSlotMask(0, 3);
            startMenuPathSprites();
            *(char *)(gameDisplayState + 0x95E) = 0;
            OVL2_CX->menuEntryMode = 0;
        } else {
            OVL2_GS->menuStep = 3;
            initDrawSlotMotion(0, 0xF);
            setActiveDrawSlotMask(0, 0x8000);
        }
    }
}

void waitForPictureListDrawSlot(void) {
    int *a;
    short *b;
    int v;

    a = menuGraphics;
    if (((Ovl2Gs *)a)->records[0][15].phase == 1) {
        b = (short *)pictureViewer;
        v = ((PictureState *)b)->remaining;
        if (v == 0) {
            ((Ovl2Gs *)a)->menuStep = 0xF;
        } else {
            v = 4;
            ((Ovl2Gs *)a)->menuStep = v;
            ((PictureState *)b)->frameCounter = 0;
        }
    }
}

void waitForStagePictureDrawSlot(void) {
    int *a0 = menuGraphics;
    if (((Ovl2Gs *)a0)->records[0][15].phase == 1) {
        short *v1 = (short *)pictureViewer;
        int t = ((PictureState *)v1)->remaining;
        if (t == 0) {
            ((Ovl2Gs *)a0)->menuStep = 0xF;
        } else {
            ((Ovl2Gs *)a0)->menuStep = 4;
            ((PictureState *)v1)->frameCounter = 0;
        }
    }
}

void stepPictureFrameOpening(void)
{
    int *p = (int *)pictureViewer;

    if (p[4] < 0x3C) {
        p[4] = p[4] + 1;
    } else {
        OVL2_GS->menuStep = 5;
    }

    drawPictureFrame();
}

const RECT pictureBackupRect = {0x340, 0x100, 0x40, 0x100};
const RECT pictureStripRect = {0x2C0, 0x100, 0x40, 0x100};

/* State step: relocate the loaded file's offset lists, hand its parts to
 * ignoreMenuBundleEntry, uploadMenuTim (one to four) and uploadMenuTimBundleWithScratchSize, then keep a
 * copy of a screen rectangle; sets state 6. */
int prepareLoadedPicture(void)
{
    int *file;
    int *pics;
    int size;
    int count;

    drawPictureFrame();
    if (OVL2_CX->assetReadPending != 0) {
        return 0;
    }
    /* From here retail leaves the result unset: there is no other return. */
    size = displayScene->streamReadSlot;
    file = (int *)relocateOffsetList((void *)size);
    *(int *)((char *)menuGraphics + 0x28) = size;
    if (*(int *)file[3] != 0) {
        ignoreMenuBundleEntry(file[3]);
    }
    {
        PictureViewer *db = pictureViewer;
        volatile MenuGridPrefix *grid = (MenuGridPrefix *)menuGridState;

        *(int *)((char *)db + 0xF34) = file[0];
        ((u8 *)grid->selection)[0x33] = pictureRecords[*((PictureState *)db)->current].icon;
    }
    count = *(int *)file[1];
    {
        RECT store = pictureBackupRect;

        *(int *)((char *)menuGraphics + 0xB0) = 0;
        *(int *)((char *)menuGraphics + 0xB4) = 0;
        pics = (int *)relocateOffsetList((void *)file[1]);
        {
            RECT strip = pictureStripRect;

            MoveImage(&strip, 0x340, 0x100);
            DrawSync(0);
            *(int *)((char *)pictureViewer + 0x1694) = 0;
            switch (count) {
            case 1:
                uploadMenuTim(pics[0]);
                break;
            case 2:
                uploadMenuTim(pics[0]);
                uploadMenuTim(pics[1]);
                break;
            case 3:
                uploadMenuTim(pics[0]);
                uploadMenuTim(pics[1]);
                uploadMenuTim(pics[2]);
                break;
            case 4:
                uploadMenuTim(pics[0]);
                uploadMenuTim(pics[1]);
                uploadMenuTim(pics[2]);
                uploadMenuTim(pics[3]);
                break;
            }
            if (*(int *)file[2] != 0) {
                uploadMenuTimBundleWithScratchSize(file[2], 0x4000);
                initBriefingPage();
            }
            setResidentArenaCursor(pics[0]);
            *(int *)((char *)pictureViewer + 0x1694) = (int)allocResidentBytes(0x8100);
            StoreImage(&store, *(u_long **)((char *)pictureViewer + 0x1694));
            DrawSync(0);
            OVL2_GS->menuStep = 6;
        }
    }
}

void queuePictureIntroStream(void *arg)
{
    drawPictureFrame();
    OVL2_PIC->streamEnabled = 1;
    switch (pictureRecords[*((PictureState *)pictureViewer)->current].fileId) {
    case 0x174:
    case 0x16A:
    case 0x178:
        OVL2_GS->pictureStreamId = 0x912;
        break;
    case 0x14B:
    case 0x10E:
        OVL2_GS->pictureStreamId = 0x913;
        break;
    case 0x135:
        OVL2_GS->pictureStreamId = 0x915;
        break;
    default:
        OVL2_PIC->streamEnabled = 0;
        break;
    }
    if (queuePictureRequest() != 0) {
        setActiveDrawSlotMask(0, ((PictureState *)pictureViewer)->baseDrawSlotMask | 0x800000);
        setMenuRamp(3, 1, 0, 0xA);
        ((char *)((MenuGridPrefix *)menuGridState)->selection)[0x32] = 0;
    }
    if (OVL2_PIC->streamEnabled != 0)
        playGameSample(0x37);
    OVL2_GS->menuStep = 7;
    *(int *)((char *)pictureViewer + 0xF44) = MENU_STREAM_COUNTDOWN;
}

#define DB0_INT(off) (*(int *)((char *)pictureViewer + (off)))

/* State step: while 0x1698 of pictureViewer is set, count 0xF44 down and watch
 * getStreamPlaybackTicks and the confirm button; once slot 3 is idle, set up state 8. */
int stepPictureIntroStream(void)
{
    int r;
    int v;

    r = getMenuRampState(3);
    drawPictureFrame();
    if (OVL2_PIC->streamEnabled != 0) {
        if (getCdStreamTicks() == 0) {
            if (DB0_INT(0xF44) > 0) {
                DB0_INT(0xF44)--;
                return 0;
            }
        }
        if (OVL2_PIC->streamEnabled != 0) {
            if (getStreamPlaybackTicks(OVL2_GS->pictureStreamId) == -1) {
                setMenuRamp(3, 3, -1, -1);
            } else if (OVL2_CX->pressed & 0x10) {
                setMenuRamp(3, 3, -1, -1);
                requestStreamReset(0, 0);
            }
        }
    }
    if (r == 0) {
        cancelPictureRequest();
        setActiveDrawSlotMask(0, DB0_INT(0xF30) | (1 << DB0_INT(0x1C)));
        DB0_INT(0x16AC) = resetAndSelectPictureRamp(pictureRecords[*((PictureState *)pictureViewer)->current].category);
        setMenuRamp(1, 1, 0, 15);
        if (DB0_INT(0x16AC) != 0) {
            setMenuRamp(DB0_INT(0x16AC), 1, 0, 15);
        }
        playGameSample(100);
        v = pictureRecords[*((PictureState *)pictureViewer)->current].category;
        if (v == 0) {
            ((char *)MENU_GRID_SELECTION)[0x32] = 0;
        } else if (v == 1) {
            ((char *)MENU_GRID_SELECTION)[0x32] = v;
        }
        OVL2_GS->menuStep = 8;
    }
    /* Retail leaves the result unset here: only the early exit returns 0. */
}

const RECT pictureRampRect = {0x340, 0x100, 0xC4, 0x100};

void waitForPictureRamp(void)
{
    RECT buf;
    Ovl2Gs *p;

    drawPictureFrame();
    if (getMenuRampState(1) == 2) {
        p = OVL2_GS;
        p->menuStep = 9;
        p->transitionTick = 0;
        pictureViewer->frameCounter = -1;
        setGameVoiceLevelTarget(p->menuVoiceIndices[0], 0x32, 0x1E);
        setGameVoiceLevelTarget(OVL2_GS->menuVoiceIndices[1], 0x32, 0x1E);
        setGameVoiceLevelTarget(OVL2_GS->menuVoiceIndices[2], 0x32, 0x1E);
        setGameVoiceLevelTarget(OVL2_GS->menuVoiceIndices[3], 0x32, 0x1E);
        setGameVoiceLevelTarget(OVL2_GS->menuVoiceIndices[4], 0x32, 0x1E);
    } else {
        OVL2_GS->transitionTick += 1;
        buf = pictureRampRect;
        ClearImage(&buf, 0, 0, 0);
    }
}

extern void configurePictureLayout(short kind);

int startPicturePresentation(void *arg)
{
    char *p;
    Ovl2Gs *q;

    drawPictureFrame();
    configurePictureLayout(pictureRecords[*((PictureState *)pictureViewer)->current].category);
    p = (char *)pictureViewer;
    q = (Ovl2Gs *)menuGraphics;
    q->pictureStreamId = pictureRecords[*((PictureState *)p)->current].resourceId;
    ((PictureViewer *)p)->frameCounter = 0;
    setInputSpriteLayout(pictureRecords[*((PictureState *)p)->current].inputSpriteLayout, q->fB0, q->fB4);
    if (queuePictureRequest()) {
        OVL2_GS->menuStep = 10;
        *(int *)((char *)pictureViewer + 0xF44) = MENU_STREAM_COUNTDOWN;
    } else {
        OVL2_GS->menuStep = 11;
    }
    OVL2_GS->pictureComplete = 0;
    return 1;
}

void waitForPictureStreamStart(void *arg) {
    int x;

    drawPictureFrame();
    if (getCdStreamTicks() != 0) {
        OVL2_GS->menuStep = 0xB;
        return;
    }
    x = *(int *)((char *)pictureViewer + 0xF44) - 1;
    *(int *)((char *)pictureViewer + 0xF44) = x;
    if (x < 0) {
        OVL2_GS->menuStep = 0xB;
        OVL2_PIC->textState = 2;
    }
}

int drawPicturePanelsAndStepText(void);

#define F1D_CX ((Ovl2Ctx *)gameDisplayState)
#define F1D_VW ((char *)pictureViewer)
#define F1D_CUR (*(short **)(F1D_VW + 0x189C))
#define F1D_KIND (pictureRecords[*F1D_CUR].category)

typedef struct { short picturesAdvanced, f2; char pad4[0x189C - 4]; short *cur; } ViewHdr;

void updatePictureDisplay(void *arg)
{
    int i;
    int r;
    char *v;
    Ovl2Gs *gs;
    int idx;
    u8 *seen;

    drawPictureFrame();
    if (F1D_KIND == 8)
        stepBriefingToLastPage();
    if (F1D_KIND == 0xB)
        stepBriefingToPenultimatePage();
    if (OVL2_GS->pictureMovieState != 0) {
        if (F1D_KIND == 9)
            stepPictureMovie(0x40);
        else
            stepPictureMovie(0x10);
        if (OVL2_GS->pictureComplete == 0) {
            for (i = 0; i < OVL2_PIC->count; i++) {
                OVL2_GS->packetCursor = (int)drawPagedTexture(
                    (POLY_FT4 *)OVL2_GS->packetCursor, OVL2_GS->activeOrderingTable + 2,
                    (RECT *)(F1D_VW + 0x1654 + i * 8), (RECT *)(F1D_VW + 0x1674 + i * 8));
            }
        }
    }
    r = drawPicturePanelsAndStepText();
    if (r == 1) {
        OVL2_PIC->textState = 2;
    } else if (r == 2) {
        restorePictureArenaCursor();
        {
            char *w = F1D_VW;
            Ovl2Gs *g = OVL2_GS;
            ((PictureState *)w)->textState = 0;
            g->pictureComplete = 1;
        }
    }
    if (OVL2_PIC->textState == 1 && (F1D_CX->pressed & 0x10))
        OVL2_PIC->textState = 2;
    OVL2_GS->packetCursor = (int)updateAndDrawInputSprites(OVL2_GS->activeOrderingTable, (u_long *)OVL2_GS->packetCursor);
    v = F1D_VW;
    gs = OVL2_GS;
    if (((PictureState *)v)->scriptActive == 0 || gs->pictureComplete == 1) {
        RECT rect;

        idx = *((PictureState *)v)->current;
        gs->menuStep = 0xC;
        *(int *)(v + 0x24) = pictureRecords[*((PictureState *)v)->current].category;
        seen = (u8 *)F1D_CX + (idx + 0xD98);
        if (*seen == 0) {
            if (*((PictureState *)v)->current != 0x58 && *((PictureState *)v)->current != 0xA7 &&
                *((PictureState *)v)->current != 0x7F && *((PictureState *)v)->current != 0x95)
                *seen = 1;
        } else if (*seen == 1) {
            *seen = 2;
        }
        rect = pictureStripRect;
        if (*(int *)(F1D_VW + 0x1694) != 0) {
            LoadImage((RECT *)&rect, *(u_long **)(F1D_VW + 0x1694));
            DrawSync(0);
        }
        if (pictureRecords[*F1D_CUR].fileId == 0x153) {
            Ovl2Ctx *x = F1D_CX;
            if (x->menuModeFlags & 0x20) {
                OVL2_GS->sceneResult = 0x60000005;
                x->returnSceneIndex = 3;
                x->menuStreamIndex = 0x1D;
                x->menuEntryMode = 1;
                F1D_CX->pictureListIndex = 0;
                return;
            }
        }
        {
            ViewHdr *w = (ViewHdr *)F1D_VW;
            w->cur += 2;
            w->picturesAdvanced++;
            F1D_CX->pictureListIndex++;
        }
        {
            char *w = F1D_VW;
            ((PictureState *)w)->scriptActive = 1;
            ((PictureState *)w)->frameCounter = 0;
            reverseDrawSlotMotion(0, ((PictureState *)w)->action);
        }
        OVL2_GS->transitionTick = 0x3C;
        setMenuRamp(1, 3, -1, -1);
        if (*(int *)(F1D_VW + 0x16AC) != 0)
            setMenuRamp(*(int *)(F1D_VW + 0x16AC), 3, -1, -1);
        {
            char *w = F1D_VW;
            Ovl2Gs *g = OVL2_GS;
            ((PictureState *)w)->textState = 0;
            setResidentArenaCursor(*(int *)((char *)g + 0x28));
        }
        (((PictureState *)pictureViewer)->remaining)--;
        cancelPictureRequest();
        playGameSample(0x65);
        setGameVoiceLevelTarget(OVL2_GS->menuVoiceIndices[0], 0x64, 0x1E);
        setGameVoiceLevelTarget(OVL2_GS->menuVoiceIndices[1], 0x64, 0x1E);
        setGameVoiceLevelTarget(OVL2_GS->menuVoiceIndices[2], 0x64, 0x1E);
        setGameVoiceLevelTarget(OVL2_GS->menuVoiceIndices[3], 0x64, 0x1E);
        setGameVoiceLevelTarget(OVL2_GS->menuVoiceIndices[4], 0x64, 0x1E);
    } else {
        (((PictureState *)v)->frameCounter)++;
    }
}

int queuePreviousPictureRequest(void *arg)
{
    drawPictureFrame();
    if (OVL2_CX->pressed & 0x10)
        setMenuRamp(1, 0, 0, 0);
    if (getMenuRampState(1) != 0)
        return 1;
    {
        setActiveDrawSlotMask(0, ((PictureState *)pictureViewer)->baseDrawSlotMask);
        OVL2_PIC->streamEnabled = 1;
        switch (pictureRecords[((PictureState *)pictureViewer)->current[-2]].fileId) {
        case 0x10E:
        case 0x14B:
        case 0x15D:
            OVL2_GS->pictureStreamId = 0x914;
            break;
        case 0x135:
            OVL2_GS->pictureStreamId = 0x916;
            break;
        default:
            OVL2_PIC->streamEnabled = 0;
            break;
        }
        if (queuePictureRequest() != 0) {
            setActiveDrawSlotMask(0, 0x808000);
            setMenuRamp(3, 1, 0, 0xA);
            ((char *)((MenuGridPrefix *)menuGridState)->selection)[0x32] = 1;
        } else {
            setMenuRamp(3, 0, 0, 0);
        }
        OVL2_GS->menuStep = 0xD;
        *(int *)((char *)pictureViewer + 0xF44) = MENU_STREAM_COUNTDOWN;
    }
}

#define OVL2_VW23 ((char *)pictureViewer)
#define ENTRY_F23CC (pictureRecords[**(short **)(OVL2_VW23 + 0x189C)])

/* PROTO: integer result; only the early exits return 0, the rest falls off the end as retail does. */
int chooseNextPictureStep(void)
{
    int r;

    r = getMenuRampState(3);
    drawPictureFrame();
    if (OVL2_PIC->streamEnabled != 0) {
        if (getCdStreamTicks() == 0) {
            *(int *)(OVL2_VW23 + 0xF44) -= 1;
            return 0;
        }
        if (OVL2_PIC->streamEnabled != 0) {
            if (getStreamPlaybackTicks(OVL2_GS->pictureStreamId) == -1) {
                setMenuRamp(3, 3, -1, -1);
            } else if (OVL2_CX->pressed & 0x10) {
                setMenuRamp(3, 3, -1, -1);
                requestStreamReset(0, 0);
            }
        }
    }
    if (r == 0) {
        cancelPictureRequest();
        queueCurrentPictureRead();
        ((PictureState *)pictureViewer)->action = pictureDrawSlotForCategory(ENTRY_F23CC.category);
        if (((PictureState *)pictureViewer)->remaining == 0 || ENTRY_F23CC.category == 10) {
            OVL2_GS->menuStep = 14;
            menuGraphics[0x69] = 30;
            return 0;
        }
        switch (ENTRY_F23CC.category) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 11:
            if (*(unsigned *)(OVL2_VW23 + 0x24) < 3) {
                OVL2_GS->menuStep = 14;
                menuGraphics[0x69] = 30;
            } else {
                OVL2_GS->menuStep = 5;
            }
            break;
        case 0:
        case 1:
        case 2:
            if (*(unsigned *)(OVL2_VW23 + 0x24) >= 3) {
                OVL2_GS->menuStep = 14;
                pictureViewer->frameCounter = 30;
            } else {
                OVL2_GS->menuStep = 5;
            }
            break;
        }
    }
}

void advancePictureTransition(void *arg)
{
    short *p;
    int x;
    int idx;
    Ovl2Gs *cnt;

    drawPictureFrame();
    p = (short *)pictureViewer;
    x = ((PictureState *)p)->frameCounter;
    if (x > 0) {
        ((PictureState *)p)->frameCounter = x - 1;
        return;
    }
    idx = 0;
    if (((PictureState *)p)->remaining != 0) {
        idx = *((PictureState *)p)->current;
    }
    if (((PictureState *)p)->remaining == 0 || pictureRecords[idx].category == 0xA) {
        cnt = (Ovl2Gs *)menuGraphics;
        x = (unsigned short)cnt->menuStep;
        cnt->menuStep = x + 1;
        reverseDrawSlotMotion(0, 0xF);
        playGameSample(0x5B);
    } else {
        cnt = (Ovl2Gs *)menuGraphics;
        cnt->menuStep = 4;
        *(int *)((char *)p + 0x28) = 1 - *(int *)((char *)p + 0x28);
        initDrawSlotMotion(0, ((PictureState *)p)->action);
    }
}

#define SINGLE_PIC ((PictureState *)pictureViewer)

/* PROTO: Menu step [5][15] ignores the result. Only the picture-selection path returns zero. */
int finishPictureList(void)
{
    Ovl2Gs *p = OVL2_GS;

    p->records[0][15].phase = 1;
    p->menuChoice = 0;
    p->viewerBank = 6;
    p->menuStep = 0;
    p->saveMenuReturnMode = 0;

    if (SINGLE_PIC->remaining != 0 && pictureRecords[*SINGLE_PIC->current].category == 0xA) {
        Ovl2Ctx *c;

        OVL2_GS->pictureListFinished = 1;
        c = OVL2_CX;
        c->pictureListIndex++;
        c->menuEntryMode = 2;
        OVL2_CX->menuStreamIndex = pictureSelectionIds[*SINGLE_PIC->current - 8];
        unlockDetailsForPicture(*SINGLE_PIC->current);
        return 0;
    }

    OVL2_CX->pictureListIndex = 0;
    OVL2_CX->menuModeFlags &= ~0x40;
    setResidentArenaCursor((int)pictureViewer);
    setActiveDrawSlotMask(0, 0x8000);
}

#undef SINGLE_PIC

int finishStagePictureList(void)
{
    Ovl2Ctx *c;
    int idx;
    int s;

    if (getMenuRampState(1) == 0) {
        OVL2_GS->menuBank = 0;
        OVL2_GS->menuPhase = 0;
        OVL2_GS->menuChoice = 0;
        setResidentArenaCursor((int)pictureViewer);
        initDrawSlotMotion(0, 1);
        setActiveDrawSlotMask(0, 3);
        setMenuRamp(0xF, 1, 0, 0x19);
        startMenuPathSprites();
        if (((PictureState *)pictureViewer)->remaining != 0 &&
            pictureRecords[*((PictureState *)pictureViewer)->current].category == 0xA) {
            OVL2_GS->pictureListFinished = 1;
            c = (Ovl2Ctx *)gameDisplayState;
            c->pictureListIndex++;
            c->menuEntryMode = 2;
            idx = *((PictureState *)pictureViewer)->current;
            s = pictureSelectionIds[idx - 8];
            unlockDetailsForPicture(idx);
            ((Ovl2Ctx *)gameDisplayState)->menuStreamIndex = s;
            return 0;
        } else {
            ((Ovl2Ctx *)gameDisplayState)->pictureListIndex = 0;
            ((Ovl2Ctx *)gameDisplayState)->menuModeFlags &= ~0x80;
            ((Ovl2Ctx *)gameDisplayState)->menuEntryMode = 0;
        }
    }
}

void finishSinglePicture(void)
{
    if (!getMenuRampState(1)) {
        OVL2_GS->menuBank = 3;
        OVL2_GS->menuPhase = 3;
        OVL2_GS->loadStep = 6;
        setResidentArenaCursor((int)pictureViewer);
    }
}

void checkPictureResourceDisc(void) {
    int *p1;
    int *p2;
    int *p3;
    int *p4;

    if (isDiscResourceAvailable(
            pictureRecords[*(short *)((int)*(int * volatile *)&menuGraphics + 0x124)].resourceId) == 1) {
        setActiveDrawSlotMask(0, 0);
        p1 = *(int * volatile *)&menuGraphics;
        setResidentArenaCursor(*(int *)((int)p1 + 0x28));
        playGameSample(0x3C);
        p2 = *(int * volatile *)&menuGraphics;
        *(char *)((int)p2 + 0x7D) = 2;
        p3 = *(int * volatile *)&menuGraphics;
        ((Ovl2Gs *)p3)->menuStep = 0;
    } else {
        p4 = *(int * volatile *)&menuGraphics;
        *(unsigned short *)((int)p4 + 0x86) =
            *(unsigned short *)((int)p4 + 0x86) + 1;
    }
}

void startPictureDiscChange(void)
{
    int v;

    v = getResourceDiscMask(pictureRecords[OVL2_GS->singlePictureId].resourceId);
    if (v == 1 || v == 3) {
        beginCdStop();
        setActiveDrawSlotMask(0, 0x200000B);
        ((char *)((MenuGridPrefix *)menuGridState)->selection)[0x3D] = 0;
        OVL2_GS->menuStep += 1;
    } else if (v == 2) {
        beginCdStop();
        setActiveDrawSlotMask(0, 0x200000B);
        ((char *)((MenuGridPrefix *)menuGridState)->selection)[0x3D] = 1;
        OVL2_GS->menuStep += 1;
    }
}

void waitForPictureDiscLidOpen(void) {
    int a;
    a = getCdRecoveryPhase();
    if (a == 3) {
        *(unsigned short *)((char *)menuGraphics + 0x86) += 1;
    }
    if (OVL2_CX->pressed & 0x20) {
        if (a != 1) {
            a = tryCdStandby();
            if (a == 1) {
                *((char *)menuGraphics + 0x7D) = a;
                OVL2_GS->menuStep = 0;
            } else {
                *((char *)menuGraphics + 0x7D) = 5;
                OVL2_GS->menuStep = 3;
            }
        }
    }
}

void pollPictureDiscChange(void) {
    int a;
    char *p;

    a = getCdRecoveryPhase();
    if (a == 0 || a == 2) {
        p = (char *)menuGraphics;
        *(unsigned short *)(p + 0x86) += 1;
    } else if (a == 1) {
        ((u8 *)MENU_GRID_SELECTION)[0x3D] = 4;
    }
    if ((OVL2_CX->pressed & 0x20) && a != 1) {
        a = tryCdStandby();
        if (a == 1) {
            OVL2_GS->menuPhase = a;
            *(unsigned short *)((char *)menuGraphics + 0x86) = 0;
        } else {
            OVL2_GS->menuPhase = 5;
            *(unsigned short *)((char *)menuGraphics + 0x86) = 3;
        }
    }
}

void recheckPictureResourceDisc(void)
{
    if (isDiscResourceAvailable(pictureRecords[OVL2_GS->singlePictureId].resourceId) == 1)
    {
        setActiveDrawSlotMask(0, 0);
        setResidentArenaCursor(OVL2_GS->listBundleBase);
        playGameSample(0x3C);
        OVL2_GS->menuPhase = 2;
        OVL2_GS->menuStep = 0;
    }
    else
    {
        OVL2_GS->menuStep += 1;
    }
}

void retryPictureDiscChange(void) {
    int idx;
    int r;
    idx = *(short *)((char *)menuGraphics + 0x124);
    r = getResourceDiscMask(pictureRecords[idx].resourceId);
    if (r == 1 || r == 3) {
        beginCdStop();
        setActiveDrawSlotMask(0, 0x200000B);
        ((char *)((MenuGridPrefix *)menuGridState)->selection)[0x3D] = 2;
        OVL2_GS->menuStep = 2;
    } else if (r == 2) {
        beginCdStop();
        setActiveDrawSlotMask(0, 0x200000B);
        ((char *)((MenuGridPrefix *)menuGridState)->selection)[0x3D] = 3;
        OVL2_GS->menuStep = r;
    }
}

void checkStageDiscMask(void)
{
    int r;
    int t;

    r = getDiscStatus();
    if (r == 1) {
        t = stageDiscMask[OVL2_CX->missionSlot];
        if (t == r || t == 3)
            goto A; /* FAKE(goto): the t == 1 and r == 2 tests share the call block A; the labels sit inside later blocks */
        beginCdStop();
        setActiveDrawSlotMask(0, 0x200000B);
        ((char *)((MenuGridPrefix *)menuGridState)->selection)[0x3D] = r;
        goto bump;
    } else if (r == 2) {
        if ((unsigned)(stageDiscMask[OVL2_CX->missionSlot] - 2) < 2) {
A:
            setActiveDrawSlotMask(0, 3);
            OVL2_GS->menuBank = 0;
            OVL2_GS->menuPhase = 0;
            OVL2_GS->loadStep = 0;
            setResidentArenaCursor((int)pictureMenuState);
            playGameSample(0x3B);
            return;
        }
        goto C;
    }
    if (r == 4 || r == -1) {
C:
        beginCdStop();
        setActiveDrawSlotMask(0, 0x200000B);
        ((char *)((MenuGridPrefix *)menuGridState)->selection)[0x3D] = 0;
bump:
        OVL2_GS->menuStep++;
    }
}

void waitForStageDiscLidOpen(void)
{
    if (getCdRecoveryPhase() == 3)
    {
        int *p = *(int *volatile *)&menuGraphics;
        ((Ovl2Gs *)p)->menuStep += 1;
    }
}

void pollStageDiscChange(void)
{
    int r;

    r = getCdRecoveryPhase();
    if (r == 0 || r == 2) {
        (*(unsigned short *)((char *)menuGraphics + 0x86))++;
    } else if (r == 1) {
        ((unsigned char *)((MenuGridPrefix *)menuGridState)->selection)[0x3D] = 4;
    }
}

void recheckStageDiscMask(void)
{
    int r;
    int x;
    int one;
    int t;
    int v;
    r = getDiscStatus();
    one = 1;
    x = 2;
    if (r == one) {
        v = stageDiscMask[OVL2_CX->missionSlot];
        if (v == one)
            goto A; /* FAKE(goto): both arms share the call tail; the label sits inside the second test */
        x = 3;
        if (v == x)
            goto A;
        goto B;
    }
    if (r == 2) {
        v = stageDiscMask[OVL2_CX->missionSlot];
        if ((unsigned)(v - 2) < 2) {
A:
            setActiveDrawSlotMask(0, 3);
            *((char *)menuGraphics + 0x7C) = 0;
            *((char *)menuGraphics + 0x7D) = 0;
            t = (int)pictureMenuState;
            OVL2_GS->loadStep = 0;
            setResidentArenaCursor(t);
            playGameSample(0x3B);
            return;
        }
        goto B;
    }
    if (r == 4 || r == -1) {
B:
        beginCdStop();
        setActiveDrawSlotMask(0, 0x200000B);
        ((char *)((MenuGridPrefix *)menuGridState)->selection)[0x3D] = x;
        OVL2_GS->menuStep = one;
    }
}

void restartMenuVoicesWithNoteOffset(int a)
{
    int r;
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[0]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[1]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[2]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[3]);
    requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[4]);
    OVL2_GS->menuVoiceIndices[0] = playGameSample(0x5D);
    OVL2_GS->menuVoiceIndices[1] = playGameSample(0x5E);
    OVL2_GS->menuVoiceIndices[2] = playGameSample(0x5F);
    OVL2_GS->menuVoiceIndices[3] = playGameSample(0x60);
    OVL2_GS->menuVoiceIndices[4] = playGameSample(0x61);
    r = getGameSampleDefaultNote(0x5D);
    setGameVoiceNote(OVL2_GS->menuVoiceIndices[0], (unsigned short)(a + r));
    r = getGameSampleDefaultNote(0x5E);
    setGameVoiceNote(OVL2_GS->menuVoiceIndices[1], (unsigned short)(a + r));
    r = getGameSampleDefaultNote(0x5F);
    setGameVoiceNote(OVL2_GS->menuVoiceIndices[2], (unsigned short)(a + r));
    r = getGameSampleDefaultNote(0x60);
    setGameVoiceNote(OVL2_GS->menuVoiceIndices[3], (unsigned short)(a + r));
    r = getGameSampleDefaultNote(0x61);
    setGameVoiceNote(OVL2_GS->menuVoiceIndices[4], (unsigned short)(a + r));
}

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(OverlayFontView, cur) + 0x8000 == __builtin_offsetof(Ovl2Text, cur), "upper cursor view");
_Static_assert(__builtin_offsetof(OverlayFontView, font) + 0x8000 == __builtin_offsetof(Ovl2Text, font), "upper font view");
_Static_assert(sizeof(Ovl2Text) == 0xA914, "text state size");
_Static_assert(__builtin_offsetof(Ovl2Text, cur) == 0x8CA4, "glyph cursor");
_Static_assert(__builtin_offsetof(Ovl2Text, font.widths) == 0xA904, "advance table");
#endif

void setOverlayTextPosition(int a0, int a1)
{
    char *p = menuText + 0x8000;
    *(int *)(p + 0x28E4) = (a0 & 0xFFFF) | (a1 << 16);
    *(int *)(p + 0x28E8) = (a0 & 0xFFFF) | (a1 << 16);
}

void setOverlayTextColor(int a0, int a1, int a2)
{
    *(int *)(*(int *)&menuText + 0x8000 + 0x28CC) = a0 | (a1 << 8) | (a2 << 16);
}

void setOverlayTextBlend(short mode)
{
    if (mode == -1) {
        FONT.abe = 0;
        FONT.abr = 0;
    } else {
        FONT.abe = 1;
        FONT.abr = mode;
    }
    FONT.tpage = getTPage(0, FONT.abr, FONT.tx, FONT.ty);
}

void setOverlayTextTweenTime(int tweenTime)
{
    FONT.t = tweenTime;
}

void configureOverlayTextTween(int a0, int a1, int a2)
{
    FONT.tween = a0;
    FONT.t0 = a1;
    FONT.t1 = a2;
}

void setOverlayTextHighlight(int enabled)
{
    /* Disabling blending leaves the previous page mode intact. */
    if (enabled) {
        FONT.cy = 0x15;
        FONT.abe = 1;
        FONT.abr = 2;
    } else {
        FONT.cy = 0x13;
        FONT.abe = 0;
    }
    FONT.tpage = getTPage(0, FONT.abr, FONT.tx, FONT.ty);
    FONT.clut = getClut(FONT.cx, FONT.cy);
}
