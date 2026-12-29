#include "common.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ovl2/variables.h"
#include "ovl2/menu_list.h"
#include "ovl2/picture_banks.h"
#include "ovl2/picture_catalog.h"
#include "ovl2/functions.h"
#include "ovl2/menu_phases.h"
#include "ace3/offset_list.h"

/* Used by this file alone; defined in another. */
extern DetailPageState *detailPageState;
extern int pageArrowFrames;
extern void (*stageDiscMaskSteps[])(void);
extern void (*detailListSteps[])(void);
extern PictureRecord menuIconEntries[176];
extern const char fontCostFormat[];

#define OVL2_DC0 ((MenuGridPrefix *)menuGridState)

int selectMenuPacketBuffer(void)
{
    OVL2_GS->packetCursor = OVL2_GS->packetBuffers[OVL2_CX->displayBufferIndex];
    return 1;
}

extern Ovl2Cam *stageScene;
int initMenuScene(void)
{
    int i;
    int t;

    t = OVL2_GS->packetBuffers[OVL2_CX->displayBufferIndex];
    OVL2_GS->menuFrame = 0;
    OVL2_GS->menuInitTicks = 0;
#ifdef REGION_JPN
    OVL2_GS->mapInput = 0;
#endif
    OVL2_GS->packetCursor = t;
    stageScene->nearModels = (int *)allocResidentBytes(0x100);
    for (i = 0; i < 0x40; i++) {
        stageScene->nearModels[i] = (int)allocResidentBytes(0x1C);
    }
    OVL2_CX->reopenFlags |= 1;
    unlockDetailsForStage(OVL2_CX->missionSlot);
    OVL2_GS->sceneResult = 0;
    *(short *)(menuEffects + 0x6E) = 0;
    SetGeomOffset(0xA0, 0xF0);
    func_800A7138(0xFA);
    OVL2_GS->f30 = 0;
    OVL2_GS->f32 = 0;
    OVL2_GS->f144 = 0;
    OVL2_GS->f148 = 1;
    OVL2_GS->menuVoiceIndices[0] = playGameSample(0x5D);
    OVL2_GS->menuVoiceIndices[1] = playGameSample(0x5E);
    OVL2_GS->menuVoiceIndices[2] = playGameSample(0x5F);
    OVL2_GS->menuVoiceIndices[3] = playGameSample(0x60);
    OVL2_GS->menuVoiceIndices[4] = playGameSample(0x61);
    setGameVoiceLevelTarget(OVL2_GS->menuVoiceIndices[0], 0, 1);
    setGameVoiceLevelTarget(OVL2_GS->menuVoiceIndices[1], 0, 1);
    setGameVoiceLevelTarget(OVL2_GS->menuVoiceIndices[2], 0, 1);
    setGameVoiceLevelTarget(OVL2_GS->menuVoiceIndices[3], 0, 1);
    setGameVoiceLevelTarget(OVL2_GS->menuVoiceIndices[4], 0, 1);
    OVL2_GS->menuPhase = 0;
    if (OVL2_CX->recordConfirmed == 1) {
        OVL2_GS->menuBank = 4;
        OVL2_GS->menuPhase = 2;
    } else if (OVL2_CX->menuModeFlags & 8) {
        OVL2_GS->menuBank = 1;
        OVL2_GS->menuPhase = 0;
    } else if (OVL2_CX->menuEntryMode == 0 || OVL2_CX->menuEntryMode == 3) {
        OVL2_GS->menuBank = 0;
    } else {
        OVL2_GS->menuBank = 1;
    }
    OVL2_GS->menuChoice = 4;
    OVL2_GS->returnToTitle = 0;
    OVL2_GS->pictureListFinished = 0;
    OVL2_GS->f34 = 2;
    OVL2_GS->f1B0 = 0;
    OVL2_GS->f1B1 = 0;
    OVL2_GS->f1B2 = 0;
    OVL2_CX->f103C = 0xC;
    selectOverlayFont(1);
    setOverlayTextBlend(-1);
    configureOverlayTextTween(1, 1, 1);
    setOverlayTextTweenTime(1);
    OVL2_GS->animationTick = 0;
    if (OVL2_CX->menuModeFlags & 8)
        return 2;
    if (OVL2_CX->menuEntryMode != 0 && OVL2_CX->menuEntryMode != 3)
        return 2;
    return 1;
}

int fadeInMenuBackground(void)
{
    int i;
    int *p;

    i = menuGraphics[20];
    displayControl->clearR = (i * 143) / 32;
    i = menuGraphics[20];
    displayControl->clearG = (i * 135) / 32;
    i = menuGraphics[20];
    displayControl->clearB = (i * 83) / 32;

    p = menuGraphics;
    displayControl->requestFlags |= 8;

    p[20] = p[20] + 1;
    if (p[20] >= 0x21) {
        p[20] = 0;
        return 1;
    }
    return 0;
}

int startMenuEntryTrail(void) {
    short v;

    v = OVL2_CX->menuEntryMode;
    if (v == 0 || v == 3) {
        startMenuTrail();
    }
    if (OVL2_CX->menuEntryMode == 2) {
        startMenuTrail();
    } else if (OVL2_CX->menuModeFlags & 0x20) {
        startMenuTrail();
    }
    return 1;
}

int waitForMenuTrailStart(void)
{
    char *a;
    int v;

    a = gameDisplayState;
    v = ((Ovl2Ctx *)a)->menuEntryMode;
    if (v == 0 || v == 3 || v == 2 || (((Ovl2Ctx *)a)->menuModeFlags & 0x20)) {
        if (((MenuEffectState *)menuEffects)->ringState == 1)
            return 2;
    }
    return 0;
}

int (*menuSceneEntrySteps[])(void) = {
    selectMenuPacketBuffer, initMenuScene, fadeInMenuBackground, startMenuEntryTrail, waitForMenuTrailStart,
};

short menuResourceIds[6] = {0x75, 0x74, 0x76, 0x77, 0x78, 0};

/* The five callbacks above return only 0, 1 and 2. The last one
 * cannot advance the index. The original switch has no default. */
int stepMenuSceneEntry(void)
{
    int result = menuSceneEntrySteps[OVL2_GS->sceneEntryStep]();

    switch (result) {
    case 1:
        OVL2_GS->sceneEntryStep++;
        /* fall through */
    case 0:
        return 0;
    case 2:
        OVL2_GS->loadStep = 0;
        return 0x4000000;
    }
}

void printMenuPerformanceStats(void)
{
    OVL2_GS->fontCost = OVL2_GS->fontTimer;
    OVL2_GS->fontTimer = VSync(1);
    selectOverlayFont(1);
    setOverlayTextBlend(2);
    configureOverlayTextTween(1, 1, 1);
    setOverlayTextTweenTime(1);
    setOverlayTextPosition(10, 10);
    setOverlayTextColor(0x80, 0x80, 0x80);
    printOverlayQuadText("CPU  %3d%% %3d\n", OVL2_CX->beforeDrawSync * 100 / 240, OVL2_CX->beforeDrawSync);
    printOverlayQuadText("GPU  %3d%% %3d\n", OVL2_CX->afterDrawSync * 100 / 240, OVL2_CX->afterDrawSync);
    printOverlayQuadText("MEM  %8X\n     %8X\n     %8d\n",
                         OVL2_CX->residentArenaBase, OVL2_CX->residentArenaCursor,
                         OVL2_CX->residentArenaCursor - OVL2_CX->residentArenaBase);
    printOverlayQuadText("PTA  %3d%% %3d\n", OVL2_GS->f1B8 * 100 / 240, OVL2_GS->f1B8);
    printOverlayQuadText((char *)fontCostFormat, OVL2_GS->fontCost);
    OVL2_GS->fontTimer = VSync(1) - OVL2_GS->fontTimer;
}

/* The three bytes after the terminator are nonzero only in Rev 1. */
#ifdef REGION_JPN
const char fontCostFormat[20] = "FONT COST : %3d\n";
#else
const char fontCostFormat[20] = "FONT COST : %3d\n\0;.4";
#endif

extern int drawMenuEffects(int);
extern int emitMenuDrawScripts(int);
extern void disableGameVoiceReverb(void);
extern void stopAllGameVoices(void);

#define DC0_BYTE(off) (*(u8 *)((int)OVL2_DC0->selection + (off)))

int runMenuSceneFrame(void)
{
    OVL2_GS->activeGraphicsBuffer = OVL2_GS->graphicsBuffers[OVL2_CX->displayBufferIndex];
    OVL2_GS->packetCursor = OVL2_GS->packetBuffers[OVL2_CX->displayBufferIndex];
    OVL2_GS->activeOrderingTable = OVL2_GS->ot[OVL2_CX->displayBufferIndex];
    ClearOTagR(OVL2_GS->activeOrderingTable, 0x10);
    setaddr(OVL2_GS->activeOrderingTable, getaddr(OVL2_CX->sceneOrderingTableSlot)),
    setaddr(OVL2_CX->sceneOrderingTableSlot, OVL2_GS->activeOrderingTable + 15);
    beginOverlayTextFrame(OVL2_GS->activeOrderingTable);
    linkMenuEffectOrderingTable(OVL2_GS->activeOrderingTable + 15);
    OVL2_GS->cur_sub = OVL2_GS->sub[OVL2_CX->displayBufferIndex];
    ClearOTagR((unsigned long *)OVL2_GS->cur_sub, 0x100);
    setaddr(OVL2_GS->cur_sub, getaddr(OVL2_GS->activeOrderingTable + 1)), setaddr(OVL2_GS->activeOrderingTable + 1, OVL2_GS->cur_sub + 0x3FC);
    stageScene->activeOrderingTable = stageScene->orderingTables[OVL2_CX->displayBufferIndex];
    stageScene->packetCursor = stageScene->packetBuffers[OVL2_CX->displayBufferIndex];
    gte_ctc2(0xC00, 13);
    gte_ctc2(0xC00, 14);
    gte_ctc2(0xC00, 15);
    gte_ldfc123(0x600);
    gte_ctc2(-0x7800, 27);
    gte_ctc2(0x3000000, 28);
    gte_ctc2(0x8000000, 8);
    gte_ctc2(0x4000000, 9);
    gte_ctc2(0x400, 10);
    gte_ctc2(0x400FC00, 11);
    gte_ctc2(0, 12);
    gte_ctc2(0x2000400, 16);
    gte_ctc2(0x4000200, 17);
    gte_ctc2(0x2000200, 18);
    gte_ctc2(0x2000400, 19);
    gte_ctc2(0x200, 20);
    if (OVL2_CX->deviceKind & 0x10)
        setDrawSelectionByte(0x14, 1);
    else
        setDrawSelectionByte(0x14, 0);
    DC0_BYTE(0x20) = *(u8 *)(gameDisplayState + 0x394);
    ((MenuPhaseDispatch const *)menuPhaseBanks[OVL2_GS->menuBank])[OVL2_GS->menuPhase]();
    if (OVL2_CX->menuModeFlags & 0x10) {
        if (OVL2_GS->viewerBank != 6) {
            if (OVL2_GS->menuBank == 0)
                setDrawSelectionByte(0x2C, OVL2_GS->menuChoice + 9);
            else
                setDrawSelectionByte(0x2C, 5);
        }
    } else if (OVL2_GS->menuBank != 1 && OVL2_GS->viewerBank != 6) {
        if (OVL2_GS->menuBank != 0)
            setDrawSelectionByte(0x2C, OVL2_GS->menuChoice + 5);
        else
            setDrawSelectionByte(0x2C, OVL2_GS->menuChoice + 1);
    }
    OVL2_GS->packetCursor = drawMenuEffects(OVL2_GS->packetCursor);
    OVL2_GS->packetCursor = emitMenuDrawScripts(OVL2_GS->packetCursor);
    OVL2_GS->menuFrame++;
    if (OVL2_CX->deviceKind & 0x10)
        DC0_BYTE(0x28) = 1;
    else
        DC0_BYTE(0x28) = 0;
    if (OVL2_GS->sceneResult != 0) {
        requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[0]);
        requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[1]);
        requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[2]);
        requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[3]);
        requestGameVoiceKeyOff(OVL2_GS->menuVoiceIndices[4]);
        disableGameVoiceReverb();
        stopAllGameVoices();
        requestStreamReset(0, 0);
        displayControl->requestFlags |= 4;
        if (*(u8 *)&OVL2_GS->sceneResult == 4) {
            OVL2_CX->savedMissionSlot = OVL2_CX->missionSlot;
            OVL2_CX->savedStageEntryId = OVL2_CX->stageEntryId;
        }
        return OVL2_GS->sceneResult;
    }
    if (OVL2_GS->returnToTitle == 1) {
        stopAllGameVoices();
        requestStreamReset(0, 0);
        displayControl->requestFlags |= 4;
        OVL2_CX->savedMissionSlot = OVL2_CX->missionSlot;
        OVL2_CX->savedStageEntryId = OVL2_CX->stageEntryId;
        return 0x60000004;
    }
    if (OVL2_GS->pictureListFinished == 1) {
        stopAllGameVoices();
        requestStreamReset(0, 0);
        OVL2_CX->returnSceneIndex = 3;
        displayControl->requestFlags |= 4;
        return 0x60000005;
    }
    return 0;
}

void queuePanelReadAtStageEntries(void)
{
    int r;

    setResidentArenaCursor(*OVL2_GS->stageGroupResources);
    displayScene->streamReadSlot = 0x73;
    r = (int)allocResidentBytes(streamReadListSize(&displayScene->streamReadSlot, 1));
    OVL2_CX->assetReadPending = 1;
    enqueueStreamReadList(&displayScene->streamReadSlot, 1, r, clearAssetReadPending);
}

void queueStageGroupRead(int mode)
{
    int idx;
    int r;

    if (OVL2_CX->menuModeFlags & 0x10) {
        idx = OVL2_GS->stageEntryGroup;
    } else {
        idx = getStageEntryGroup(OVL2_CX->missionSlot, 0);
    }
    if (mode == 0) {
        displayScene->streamReadSlot = menuResourceIds[idx];
        r = (int)allocResidentBytes(streamReadListSize(&displayScene->streamReadSlot, 1));
        OVL2_GS->savedArenaCursor = r;
        }
    if (mode == 1) {
        displayScene->streamReadSlot = menuResourceIds[idx];
        r = OVL2_GS->savedArenaCursor;
    }
    OVL2_GS->stageEntryCount = countStageEntries(OVL2_CX->missionSlot, idx);
    OVL2_CX->assetReadPending = 1;
    enqueueStreamReadList(&displayScene->streamReadSlot, 1, r, clearAssetReadPending);
    OVL2_GS->loadStep++;
}

void waitForStageGroupRead(int mode)
{
    if (OVL2_CX->assetReadPending == 0) {
        *(unsigned short *)((char *)menuGraphics + 0x1C6) += 1;
    }
}

void relocateStageGroup(int mode)
{
    int *t;

    t = (int *)relocateOffsetList((void *)displayScene->streamReadSlot);
    OVL2_GS->stageGroupResources = t;
    OVL2_GS->statRecords = *t;
    OVL2_GS->previewResources = (int)relocateOffsetList((void *)OVL2_GS->stageGroupResources[1]);
    OVL2_GS->loadStep = 3;
}

void idleMenuLoad(int mode) {
}

void queueDetailMenuRead(int mode)
{
    int r;

    displayScene->streamReadSlot = 0x79;
    r = (int)allocResidentBytes(streamReadListSize(&displayScene->streamReadSlot, 1));
    OVL2_GS->savedArenaCursor = r;
    OVL2_CX->assetReadPending = 1;
    enqueueStreamReadList(&displayScene->streamReadSlot, 1, r, clearAssetReadPending);
    OVL2_GS->loadStep++;
}

void finishDetailMenuLoad(int mode)
{
    int *p;
    int t;

    if (OVL2_CX->assetReadPending != 1) {
        t = displayScene->streamReadSlot;
        menuGraphics[0xA] = t;
        p = (int *)relocateOffsetList((void *)t);
        uploadMenuTimBundle(p[2]);
        setResidentArenaCursor(p[2]);
        menuGraphics[0x75] = (int)relocateOffsetList((void *)p[0]);
        menuGraphics[0x77] = (int)relocateOffsetList((void *)p[1]);
        OVL2_GS->loadStep = 3;
    }
}

void queuePictureMenuRead(int mode)
{
    int r;

    displayScene->streamReadSlot = 0x7A;
    r = (int)allocResidentBytes(streamReadListSize(&displayScene->streamReadSlot, 1));
    OVL2_GS->savedArenaCursor = r;
    OVL2_CX->assetReadPending = 1;
    enqueueStreamReadList(&displayScene->streamReadSlot, 1, r, clearAssetReadPending);
    OVL2_GS->loadStep++;
}

void finishPictureMenuLoad(int mode)
{
    int *p;
    int t;

    if (OVL2_CX->assetReadPending != 1) {
        t = displayScene->streamReadSlot;
        OVL2_GS->listBundleBase = t;
        p = (int *)relocateOffsetList((void *)t);
        uploadMenuTimBundle(p[3]);
        setResidentArenaCursor(p[3]);
        OVL2_GS->listLabelImages = (int *)relocateOffsetList((void *)p[0]);
        OVL2_GS->pictureIcons = (int *)relocateOffsetList((void *)p[1]);
        OVL2_GS->selectionImages = (int *)relocateOffsetList((void *)p[2]);
        OVL2_GS->loadStep = 3;
    }
}

void queueRecordPageRead(int mode)
{
    int r;

    displayScene->streamReadSlot = 0x7B;
    r = (int)allocResidentBytes(streamReadListSize(&displayScene->streamReadSlot, 1));
    OVL2_CX->assetReadPending = 1;
    enqueueStreamReadList(&displayScene->streamReadSlot, 1, r, clearAssetReadPending);
    OVL2_GS->loadStep++;
}

void finishRecordPageLoad(int mode)
{
    int *p;
    int t;

    if (OVL2_CX->assetReadPending != 1) {
        t = displayScene->streamReadSlot;
        OVL2_GS->listBundleBase = t;
        p = (int *)relocateOffsetList((void *)t);
        OVL2_GS->listLabelImages = (int *)relocateOffsetList((void *)p[0]);
        OVL2_GS->selectionImages = (int *)relocateOffsetList((void *)p[1]);
        OVL2_GS->loadStep = 3;
    }
}

void allocatePanelAndQueueRead(int mode)
{
    int r;

    panelMenuState = (unsigned char *)allocResidentBytes(0x144);
    displayScene->streamReadSlot = 0x73;
    r = (int)allocResidentBytes(streamReadListSize(&displayScene->streamReadSlot, 1));
    OVL2_CX->assetReadPending = 1;
    enqueueStreamReadList(&displayScene->streamReadSlot, 1, r, clearAssetReadPending);
    OVL2_GS->loadStep++;
}

void finishPanelMenuLoad(int mode)
{
    int *p;

    if (OVL2_CX->assetReadPending != 1) {
        if (OVL2_CX->recordConfirmed == 0) {
            OVL2_GS->loadStep = 3;
        } else {
            p = (int *)relocateOffsetList((void *)displayScene->streamReadSlot);
            OVL2_GS->panelResources = p;
            setDrawScriptBank(relocateOffsetList((void *)p[1]), 0x16, 2);
            OVL2_GS->f98 = OVL2_GS->panelResources[2];
            OVL2_GS->fA0 = OVL2_GS->panelResources[4];
            OVL2_GS->fA4 = OVL2_GS->panelResources[5];
            OVL2_GS->fA8 = OVL2_GS->panelResources[6];
            OVL2_GS->loadStep++;
        }
    }
}

void allocatePanelAndQueueRecordConfirmRead(int mode)
{
    int r;

    panelMenuState = (unsigned char *)allocResidentBytes(0x144);
    displayScene->streamReadSlot = 0x7D;
    r = (int)allocResidentBytes(streamReadListSize(&displayScene->streamReadSlot, 1));
    OVL2_CX->assetReadPending = 1;
    enqueueStreamReadList(&displayScene->streamReadSlot, 1, r, clearAssetReadPending);
    OVL2_GS->loadStep++;
}

void waitForPanelRecordConfirmRead(int mode)
{
    if (OVL2_CX->assetReadPending != 1) {
        OVL2_GS->loadStep = 3;
    }
}

/* All four dispatch sites pass the load mode. Only the first step uses
 * it to choose between allocating a buffer and reusing the current one. */
void (*menuLoadSteps[14])(int) = {
    queueStageGroupRead, waitForStageGroupRead, relocateStageGroup, idleMenuLoad,
    queueDetailMenuRead, finishDetailMenuLoad, queuePictureMenuRead, finishPictureMenuLoad,
    queueRecordPageRead, finishRecordPageLoad, allocatePanelAndQueueRead, finishPanelMenuLoad,
    allocatePanelAndQueueRecordConfirmRead, waitForPanelRecordConfirmRead
};

void stepMenuChoiceOpening(void)
{
    if (getDrawSlotPhase(0, 1) == 0)
    {
        menuGraphics[0x69]++;
    }
    if (getMenuRampState(1) == 2)
    {
        OVL2_GS->choiceStep++;
    }
}

void stepMenuChoice(void)
{
    drawMenuChoiceFrame();
    if ((OVL2_CX->pressed & 0x10) && !(OVL2_CX->held & 0x2F) && OVL2_GS->loadStep == 3) {
        OVL2_GS->choiceStep++;
        if (OVL2_GS->menuChoice == 0) {
            if (!(OVL2_CX->menuModeFlags & 0x10))
                reverseDrawSlotMotion(0, 1);
            if (OVL2_GS->menuChoice == 0 && (OVL2_CX->missionSlot == 59 || OVL2_CX->menuEntryMode == 3))
                OVL2_GS->loadStep = 8;
        }
        if (OVL2_GS->menuChoice == 1) {
            if (OVL2_CX->menuModeFlags & 0x10) {
                OVL2_GS->loadStep = 3;
            } else {
                setResidentArenaCursor(OVL2_GS->savedArenaCursor);
                OVL2_GS->loadStep = 4;
            }
        }
        if (OVL2_GS->menuChoice == 2) {
            setResidentArenaCursor(OVL2_GS->savedArenaCursor);
            pictureMenuState = (PictureMenuState *)allocResidentBytes(0xBC);
            OVL2_GS->loadStep = 6;
        }
        setMenuRamp(1, 3, -1, -1);
        setMenuRamp(2, 3, -1, -1);
        if (OVL2_GS->menuChoice == 0)
            retractMenuPathSprites();
        if (OVL2_GS->menuChoice == 3) {
            setResidentArenaCursor(OVL2_GS->savedArenaCursor);
            OVL2_GS->loadStep = 10;
        }
        playGameSample(0x3C);
    }
    if (OVL2_CX->menuModeFlags & 0x10) {
        if ((OVL2_CX->pressedOrRepeat & 8) && OVL2_GS->loadStep == 3) {
            if (getDrawSlotPhase(0, 1) != 2 && OVL2_GS->loadStep == 3) {
                if (OVL2_GS->menuChoice < 1)
                    OVL2_GS->menuChoice++;
                else
                    OVL2_GS->menuChoice = 0;
                playGameSample(0x3D);
            }
        } else if ((OVL2_CX->pressedOrRepeat & 4) && OVL2_GS->loadStep == 3) {
            if (getDrawSlotPhase(0, 1) != 2 && OVL2_GS->loadStep == 3) {
                if (OVL2_GS->menuChoice != 0)
                    OVL2_GS->menuChoice--;
                else
                    OVL2_GS->menuChoice = 1;
                playGameSample(0x3D);
            }
        }
    } else {
        if ((OVL2_CX->pressedOrRepeat & 8) && OVL2_GS->loadStep == 3) {
            if (getDrawSlotPhase(0, 1) != 2 && OVL2_GS->loadStep == 3) {
                if (OVL2_GS->menuChoice < 3)
                    OVL2_GS->menuChoice++;
                else
                    OVL2_GS->menuChoice = 0;
                playGameSample(0x3D);
            }
        } else if ((OVL2_CX->pressedOrRepeat & 4) && OVL2_GS->loadStep == 3) {
            if (getDrawSlotPhase(0, 1) != 2 && OVL2_GS->loadStep == 3) {
                if (OVL2_GS->menuChoice != 0)
                    OVL2_GS->menuChoice--;
                else
                    OVL2_GS->menuChoice = 3;
                playGameSample(0x3D);
            }
        }
    }
    expandMenuGrid();
    drawMenuGrid();
    updateMenuGridTimer();
}

void commitMenuChoice(void)
{
    if (getMenuRampState(1) == 0 && OVL2_GS->loadStep == 3) {
        switch (OVL2_GS->menuChoice) {
        case 0:
            OVL2_GS->menuBank = 1;
            if (mapTracks[OVL2_CX->missionSlot].id == -1) {
                break;
            }
            initDrawSlotMotion(0, 5);
            initDrawSlotMotion(0, 6);
            setDrawSlotMotion(0, 7, 0, 0, 0x1FA, 0);
            setActiveDrawSlotMask(0, 0xE1);
            setMenuRamp(1, 1, 0, 0x28);
            playGameSample(0x5A);
            break;
        case 1:
            if (OVL2_CX->menuModeFlags & 0x10) {
                OVL2_GS->returnToTitle = 1;
                OVL2_CX->menuModeFlags |= 2;
            } else {
                OVL2_GS->menuBank = 2;
            }
            break;
        case 2:
            OVL2_GS->menuBank = 3;
            break;
        case 3:
            OVL2_GS->menuBank = 4;
            playGameSample(0x5A);
            break;
        }
        OVL2_GS->menuPhase = 0;
    }
}

void initMenuChoice(void)
{
    OVL2_GS->choiceStep = 0;
    OVL2_GS->animationTick = 0;
    OVL2_GS->menuPhase = 1;
    setMenuRamp(1, 1, 0, 0x28);
    setMenuRamp(2, 1, 0, 0x28);
    initMenuGrid();
    seedMenuGrid(1, 0);
    resetDrawSlotOffset(0, 2);
    if (OVL2_GS->menuChoice == 4) {
        initDrawSlotMotion(0, 1);
        resetDrawSlotOffset(0, 0);
        setMenuRamp(0xF, 1, 0, 0x19);
        OVL2_GS->menuChoice = 0;
    }
    setActiveDrawSlotMask(0, 7);
    setActiveDrawSlotMask(2, 0);
    setDrawSelectionByte(1, OVL2_GS->menuChoice + 1);
    OVL2_GS->stageEntryGroup = getStageEntryGroup(OVL2_CX->missionSlot, OVL2_CX->stageEntryId);
    playGameSample(0x5A);
    restartMenuVoicesWithNoteOffset(0);
}

void dispatchMenuChoiceAndLoad(void) {
    menuChoiceSteps[OVL2_GS->choiceStep]();
    menuLoadSteps[OVL2_GS->loadStep](0);
}

void uploadSelectedDetailLabel(int a, int b)
{
    uploadMenuTimAt(OVL2_GS->listLabelImages[detailPageState->detailIds[b + (a << 2)]], 0x3C0, 0x154, 0x180, 6);
}

void uploadDetailListLabels(int pg)
{
    int i, n, q;

    q = detailPageState->listCount / 4;
    n = 4;
    if (pg >= q) {
        n = detailPageState->listCount - q * 4;
    }

    for (i = 0; i < n; i++) {
        if (i + pg * 4 < detailPageState->listCount) {
            uploadMenuTimAt(OVL2_GS->listLabelImages[detailPageState->detailIds[i + pg * 4]], 0x3C0, i * 0x12 + 0x154, 0x180, 6);
        }
    }
}

void uploadDetailListSelection(int a)
{
    int i;
    u8 c;

    i = a + (detailPageState->listPage << 2);
    if (i < detailPageState->listCount) {
        c = detailPageState->detailIds[i];
        uploadMenuTimAt(OVL2_GS->selectionImages[c], 0x3C0, 0x100, 0x300, 1);
    }
}

void resetDetailPage(void)
{
    detailPageState->detailPage = 0;
}

void drawDetailPageStrips(void)
{
    int i;
    SPRT *p;
    DR_MODE *d;

    for (i = 0; i < 11; i++) {
        p = (SPRT *)(detailPageState->stripBuffer + i * 0x14);
        setSprt(p);
        p->x0 = 0x65;
        p->w = 0x90;
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->u0 = 0;
        p->v0 = i * 0x12;
        p->y0 = i * 0x18 + 0x78;
        p->h = 0x12;
        p->clut = ((detailPageState->detailPage + 0xD2) << 6) | 0x3F;
        addPrim(OVL2_GS->activeOrderingTable, p);
    }
    d = (DR_MODE *)(detailPageState->stripBuffer + 0xF0);
    SetDrawMode(d, 0, 0, ((((detailPageState->detailPage >> 1) << 6) + 0x280) & 0x3FF) >> 6 | 0x10, 0);
    addPrim(OVL2_GS->activeOrderingTable, d);
}

void showDetailList(void)
{
    u8 *c;
    int i;

    c = ((GameDisplayState *)gameDisplayState)->menuRecordBlock.detailStatus;
    detailPageState->step = 1;
    uploadDetailListLabels(detailPageState->listPage);
    OVL2_DC0->selection->f2 = 0;
    OVL2_DC0->selection->view.list.isPictureList = 0;
    OVL2_DC0->selection->view.list.pageArrow = 0;
    OVL2_DC0->selection->view.list.selectedRow = 0;
    setDrawSelectionByte(0x31, 0);
    pageArrowFrames = 0;
    for (i = 0; i < 4; i++) {
        if (i < detailPageState->listCount) {
            *(i + OVL2_DC0->selection->view.list.rowStatus) = c[detailPageState->detailIds[i]];
            *(i + OVL2_DC0->selection->listRowKinds) = 1;
        } else {
            *(i + OVL2_DC0->selection->view.list.rowStatus) = 0;
            *(i + OVL2_DC0->selection->listRowKinds) = 0;
        }
    }
}

void updateDetailListSelection(void)
{
    int i;
    int flags;
    int r;
    u8 *seen;

    if (pageArrowFrames == 0) {
        flags = 0;
        if (detailPageState->listPage < (detailPageState->listCount - 1) / 4)
            flags = 2;
        if (detailPageState->listPage != 0)
            flags |= 1;
        setDrawSelectionByte(0x31, flags);
        OVL2_DC0->selection->view.list.pageArrow = 0;
    } else {
        pageArrowFrames--;
    }
    if (OVL2_CX->pressedOrRepeat & 2) {
        if (detailPageState->listRow + (detailPageState->listPage << 2) < detailPageState->listCount - 1) {
            if (detailPageState->listRow < 3) {
                detailPageState->listRow++;
                playGameSample(0x3D);
            } else {
                detailPageState->listRow = 0;
                detailPageState->listPage++;
                uploadDetailListLabels(detailPageState->listPage);
                OVL2_DC0->selection->view.list.pageArrow = 2;
                pageArrowFrames = 0xC;
                playGameSample(0x3D);
            }
            uploadDetailListSelection(detailPageState->listRow);
        }
    }
    if (OVL2_CX->pressedOrRepeat & 1) {
        if (detailPageState->listRow != 0) {
            detailPageState->listRow--;
            playGameSample(0x3D);
            uploadDetailListSelection(detailPageState->listRow);
        } else if (detailPageState->listPage != 0) {
            detailPageState->listRow = 3;
            detailPageState->listPage--;
            uploadDetailListLabels(detailPageState->listPage);
            OVL2_DC0->selection->view.list.pageArrow = 1;
            pageArrowFrames = 0xC;
            playGameSample(0x3D);
            uploadDetailListSelection(detailPageState->listRow);
        }
    }
    if (OVL2_CX->pressedOrRepeat & 0x200) {
        if (detailPageState->listPage < (detailPageState->listCount - 1) / 4) {
            detailPageState->listPage++;
            if (detailPageState->listRow + (detailPageState->listPage << 2) >= detailPageState->listCount)
                detailPageState->listRow = (detailPageState->listCount - 1) % 4;
            playGameSample(0x3D);
            uploadDetailListLabels(detailPageState->listPage);
            uploadDetailListSelection(detailPageState->listRow);
            OVL2_DC0->selection->view.list.pageArrow = 2;
            pageArrowFrames = 0xC;
        }
    }
    if (OVL2_CX->pressedOrRepeat & 0x100) {
        if (detailPageState->listPage != 0) {
            detailPageState->listPage--;
            playGameSample(0x3D);
            uploadDetailListLabels(detailPageState->listPage);
            uploadDetailListSelection(detailPageState->listRow);
            OVL2_DC0->selection->view.list.pageArrow = 1;
            pageArrowFrames = 0xC;
        }
    }
    if ((OVL2_CX->pressed & 0x10) && !(OVL2_CX->held & 0x2F)) {
        playGameSample(0x3C);
        resetDetailPage();
        detailPageState->step = 2;
        detailPageState->listChoice = 0;
        displayScene->streamReadSlot = detailResourceIds[detailPageState->detailIds[detailPageState->listRow + (detailPageState->listPage << 2)]];
        r = (int)allocResidentBytes(streamReadListSize(&displayScene->streamReadSlot, 1));
        OVL2_CX->assetReadPending = 1;
        enqueueStreamReadList(&displayScene->streamReadSlot, 1, r, clearAssetReadPending);
    }
    if ((OVL2_CX->pressed & 0x20) && !(OVL2_CX->held & 0x5F)) {
        playGameSample(0x3B);
        detailPageState->step = 2;
        detailPageState->listChoice = 1;
    }
    seen = ((GameDisplayState *)gameDisplayState)->menuRecordBlock.detailStatus;
    OVL2_DC0->selection->view.list.selectedRow = detailPageState->listRow;
    for (i = 0; i < 4; i++) {
        if (i + (detailPageState->listPage << 2) < detailPageState->listCount) {
            *(i + OVL2_DC0->selection->view.list.rowStatus) = seen[detailPageState->detailIds[i + (detailPageState->listPage << 2)]];
            *(i + OVL2_DC0->selection->listRowKinds) = 1;
        } else {
            *(i + OVL2_DC0->selection->view.list.rowStatus) = 0;
            *(i + OVL2_DC0->selection->listRowKinds) = 0;
        }
    }
}

void applyDetailListChoice(void)
{
    if (detailPageState->listChoice == 0) {
        detailPageState->step = 3;
        resetDrawSlotOffset(0, 4);
        setMenuRamp(0xB, 1, 0, 0x19);
        setActiveDrawSlotMask(0, 0x4011);
        uploadSelectedDetailLabel(detailPageState->listPage, detailPageState->listRow);
        OVL2_DC0->selection->f3 = 0;
    } else if (detailPageState->listChoice == 1) {
        setActiveDrawSlotMask(0, 3);
        OVL2_GS->menuBank = 0;
        OVL2_GS->menuPhase = 0;
        OVL2_GS->loadStep = 0;
        setResidentArenaCursor(OVL2_GS->savedArenaCursor);
    }
}

void finishSelectedDetailLoad(void)
{
    int *q;
    DetailPageState *p = detailPageState;
    u8 *seen = ((GameDisplayState *)gameDisplayState)->menuRecordBlock.detailStatus;

    seen[p->detailIds[p->listPage * 4 + p->listRow]] = 2;
    setDrawSelectionByte(0x31, 0);
    detailPageState->scriptIndicator = 0;
    if (OVL2_CX->assetReadPending == 0) {
        q = (int *)relocateOffsetList((void *)displayScene->streamReadSlot);
        uploadMenuTimBundle(q[0]);
        setResidentArenaCursor(q[0]);
        detailPageState->f258 = 0;
        OVL2_DC0->selection->f1 = 0;
        OVL2_DC0->selection->f2 = 0;
        setMenuRamp(3, 0, 0, 0);
        setMenuRamp(4, 0, 0, 0);
        detailPageState->step = 4;
    }
}

#define SELECTED_DETAIL (detailPageState->detailIds[detailPageState->listPage * 4 + detailPageState->listRow])

void stepMenuDetail(void)
{
    int index;
    int last = menuDetails[SELECTED_DETAIL].count - 1;
    int flags;

    index = SELECTED_DETAIL;
    OVL2_DC0->selection->view.list.pageArrow = 0;
    flags = (detailPageState->detailPage < last) << 1;
    if (detailPageState->detailPage != 0)
        flags |= 1;
    setDrawSelectionByte(0x31, flags);
    if (menuDetails[index].count != 0) {
        drawDetailPageStrips();
        if ((OVL2_CX->pressed & 2) && detailPageState->detailPage < last) {
            detailPageState->f258 = 1;
            OVL2_DC0->selection->view.list.pageArrow = 2;
            playGameSample(0x3D);
            detailPageState->detailPage++;
            OVL2_DC0->selection->view.list.pageArrow = 2;
        }
        if ((OVL2_CX->pressed & 1) && detailPageState->detailPage != 0) {
            detailPageState->f258 = 2;
            OVL2_DC0->selection->view.list.pageArrow = 1;
            playGameSample(0x3D);
            detailPageState->detailPage--;
            OVL2_DC0->selection->view.list.pageArrow = 1;
        }
        if (getMenuRampState(5) == 0)
            setMenuRamp(5, 1, 0, 10);
        OVL2_DC0->selection->f1 = menuDetails[index].flags[detailPageState->detailPage * 2];
        if (menuDetails[index].flags[detailPageState->detailPage * 2] && getMenuRampState(3) == 0) {
            setMenuRamp(3, 1, 0, 10);
            detailPageState->scriptIndicator = 1;
        }
        OVL2_DC0->selection->f2 = menuDetails[index].flags[detailPageState->detailPage * 2 + 1];
        if (menuDetails[index].flags[detailPageState->detailPage * 2 + 1] && getMenuRampState(4) == 0) {
            setMenuRamp(4, 1, 0, 10);
            detailPageState->scriptIndicator = 2;
        }
        OVL2_DC0->selection->f3 = detailPageState->scriptIndicator;
    } else {
        OVL2_DC0->selection->f3 = 3;
    }
    if ((OVL2_CX->pressed & 0x20) && !(OVL2_CX->held & 0x5F)) {
        playGameSample(0x3B);
        detailPageState->step = 5;
    }
}

#undef SELECTED_DETAIL

void closeDetailPage(void)
{
    detailPageState->step = 0;
    resetDrawSlotOffset(0, 3);
    setActiveDrawSlotMask(0, 0xB);
    setMenuRamp(5, 0, 0, 0);
    setMenuRamp(3, 0, 0, 0);
    setMenuRamp(4, 0, 0, 0);
    setDrawSelectionByte(1, OVL2_GS->menuChoice + 1);
}

void initDetailMenu(void)
{
    u8 *c;
    DetailPageState *d; /* FAKE(var): the call result goes through d, which keeps the sw of menuInitTicks in the jal slot */
    int i;

    c = ((GameDisplayState *)gameDisplayState)->menuRecordBlock.detailStatus;
    OVL2_GS->menuInitTicks++;
    if (OVL2_GS->menuInitTicks >= 2) {
        OVL2_GS->menuInitTicks = 0;
        d = (DetailPageState *)allocResidentBytes(0x260);
        detailPageState = d;
        detailPageState->step = 0;
        detailPageState->listChoice = 0;
        detailPageState->listRow = 0;
        detailPageState->listPage = 0;
        OVL2_GS->menuPhase = 1;
        OVL2_DC0->selection->f5 = 0;
        resetDrawSlotOffset(0, 3);
        setActiveDrawSlotMask(0, 0xB);
        detailPageState->listCount = 0;
        /* Retail scans 79 slots even though only 62 have detail records. */
        for (i = 0; i < 0x4F; i++) {
            detailPageState->detailIds[i] = 0;
            if (c[i] != 0) {
                detailPageState->detailIds[detailPageState->listCount] = i;
                detailPageState->listCount++;
            }
        }
        uploadDetailListLabels(detailPageState->listPage);
        uploadDetailListSelection(detailPageState->listRow);
        OVL2_DC0->selection->view.list.isPictureList = 0;
        OVL2_DC0->selection->view.list.pageArrow = 0;
        OVL2_DC0->selection->view.list.selectedRow = 0;
        for (i = 0; i < 4; i++) {
            if (i < detailPageState->listCount) {
                *(i + OVL2_DC0->selection->view.list.rowStatus) = c[detailPageState->detailIds[i]];
                *(i + OVL2_DC0->selection->listRowKinds) = 1;
            } else {
                *(i + OVL2_DC0->selection->view.list.rowStatus) = 0;
                *(i + OVL2_DC0->selection->listRowKinds) = 0;
            }
        }
    }
}

void dispatchDetailMenuStep(void)
{
    detailPageState->stripBuffer = (char *)detailPageState + (OVL2_CX->displayBufferIndex * 252 + 8);
    detailListSteps[detailPageState->step]();
}

void func_800D0828(void) {
}

void uploadPictureMenuPage(int pg)
{
    int i, n, q;

    q = pictureMenuState->pictureCount / 4;
    n = 4;
    if (pg >= q) {
        n = pictureMenuState->pictureCount - q * 4;
    }

    for (i = 0; i < n; i++) {
        uploadMenuTimAt(OVL2_GS->listLabelImages[pictureMenuState->pictureIds[i + pg * 4] - 26], 0x3C0, i * 0x12 + 0x154, 0x180, 6);
        uploadMenuTimAt(OVL2_GS->pictureIcons[menuIconEntries[pictureMenuState->pictureIds[i + pg * 4]].icon], 0x3E0, i * 0x12 + 0x154, 0x180, 6);
    }
}

void uploadPictureMenuSelection(int pg)
{
    uploadMenuTimAt(OVL2_GS->selectionImages[menuIconEntries[pictureMenuState->pictureIds[pg + pictureMenuState->pageIndex * 4]].icon], 0x3C0, 0x100, 0x300, 1);
}

int initPictureMenu(void)
{
    char *c;
    int i;

    c = (char *)OVL2_CX + 0xD98;
    OVL2_GS->menuInitTicks++;
    if (OVL2_GS->menuInitTicks < 2) {
        return 0;
    }
    OVL2_GS->menuInitTicks = 0;
    OVL2_GS->loadStep = 0;
    pictureMenuState->f0 = 0;
    pictureMenuState->f1 = 0;
    pictureMenuState->selectedRow = 0;
    pictureMenuState->pageIndex = 0;
    OVL2_GS->menuPhase = 1;
    OVL2_DC0->selection->f5 = 1;
    resetDrawSlotOffset(0, 3);
    setActiveDrawSlotMask(0, 0xB);
    pictureMenuState->pictureCount = 0;
    for (i = 0x1A; i < 0xAF; i++) {
        if ((gameDisplayState + i)[0xD98] != 0) {
            pictureMenuState->pictureIds[pictureMenuState->pictureCount] = i;
            pictureMenuState->pictureCount++;
        }
    }
    uploadPictureMenuPage(pictureMenuState->pageIndex);
    uploadPictureMenuSelection(pictureMenuState->selectedRow);
    OVL2_DC0->selection->view.list.isPictureList = 1;
    OVL2_DC0->selection->view.list.pageArrow = 0;
    OVL2_DC0->selection->view.list.selectedRow = 0;
    for (i = 0; i < 4; i++) {
        if (i < pictureMenuState->pictureCount) {
            *(i + OVL2_DC0->selection->view.list.rowStatus) = c[pictureMenuState->pictureIds[i]];
            *(i + OVL2_DC0->selection->listRowKinds) = 2;
        } else {
            *(i + OVL2_DC0->selection->view.list.rowStatus) = 0;
            *(i + OVL2_DC0->selection->listRowKinds) = 0;
        }
    }
    setDrawSelectionByte(0x31, 0);
    pageArrowFrames = 0;
}

void updatePictureMenuSelection(void)
{
    int i;
    int flags;
    int busy;
    char *seen;

    busy = getCdRecoveryPhase();
    setActiveDrawSlotMask(0, 0xB);
    if (pageArrowFrames == 0) {
        flags = 0;
        if (pictureMenuState->pageIndex < (pictureMenuState->pictureCount - 1) / 4)
            flags = 2;
        if (pictureMenuState->pageIndex != 0)
            flags |= 1;
        setDrawSelectionByte(0x31, flags);
        OVL2_DC0->selection->view.list.pageArrow = 0;
    } else {
        pageArrowFrames--;
    }
    if (OVL2_CX->pressedOrRepeat & 2) {
        if (pictureMenuState->selectedRow + (pictureMenuState->pageIndex << 2) < pictureMenuState->pictureCount - 1) {
            if (pictureMenuState->selectedRow < 3) {
                pictureMenuState->selectedRow++;
                playGameSample(0x3D);
            } else {
                pictureMenuState->selectedRow = 0;
                pictureMenuState->pageIndex++;
                uploadPictureMenuPage(pictureMenuState->pageIndex);
                OVL2_DC0->selection->view.list.pageArrow = 2;
                pageArrowFrames = 0xC;
                playGameSample(0x3D);
            }
            uploadPictureMenuSelection(pictureMenuState->selectedRow);
        }
    }
    if (OVL2_CX->pressedOrRepeat & 1) {
        if (pictureMenuState->selectedRow != 0) {
            pictureMenuState->selectedRow--;
            playGameSample(0x3D);
            uploadPictureMenuSelection(pictureMenuState->selectedRow);
        } else if (pictureMenuState->pageIndex != 0) {
            pictureMenuState->selectedRow = 3;
            pictureMenuState->pageIndex--;
            uploadPictureMenuPage(pictureMenuState->pageIndex);
            OVL2_DC0->selection->view.list.pageArrow = 1;
            pageArrowFrames = 0xC;
            playGameSample(0x3D);
            uploadPictureMenuSelection(pictureMenuState->selectedRow);
        }
    }
    if (OVL2_CX->pressedOrRepeat & 0x200) {
        if (pictureMenuState->pageIndex < (pictureMenuState->pictureCount - 1) / 4) {
            pictureMenuState->pageIndex++;
            if ((pictureMenuState->pageIndex << 2) + pictureMenuState->selectedRow >= pictureMenuState->pictureCount)
                pictureMenuState->selectedRow = (pictureMenuState->pictureCount - 1) % 4;
            uploadPictureMenuPage(pictureMenuState->pageIndex);
            uploadPictureMenuSelection(pictureMenuState->selectedRow);
            playGameSample(0x3D);
            OVL2_DC0->selection->view.list.pageArrow = 2;
            pageArrowFrames = 0xC;
        }
    }
    if (OVL2_CX->pressedOrRepeat & 0x100) {
        if (pictureMenuState->pageIndex != 0) {
            pictureMenuState->pageIndex--;
            uploadPictureMenuPage(pictureMenuState->pageIndex);
            uploadPictureMenuSelection(pictureMenuState->selectedRow);
            playGameSample(0x3D);
            OVL2_DC0->selection->view.list.pageArrow = 1;
            pageArrowFrames = 0xC;
        }
    }
    if ((OVL2_CX->pressed & 0x10) && !(OVL2_CX->held & 0x2F)) {
        if (busy != 1) {
            setMenuRamp(1, 0, 0, 0);
            setMenuRamp(2, 0, 0, 0);
            setMenuRamp(3, 0, 0, 0);
            setMenuRamp(4, 0, 0, 0);
            setMenuRamp(5, 0, 0, 0);
            setDrawSelectionByte(0x30, 1);
            OVL2_GS->menuStep = 0;
            OVL2_GS->singlePictureId = pictureMenuState->pictureIds[pictureMenuState->selectedRow + (pictureMenuState->pageIndex << 2)];
            OVL2_GS->menuPhase = 4;
        }
    }
    if ((OVL2_CX->pressed & 0x20) && !(OVL2_CX->held & 0x5F)) {
        if (busy != 1) {
            OVL2_GS->menuPhase = 5;
            OVL2_GS->menuStep = 0;
        }
    }
    seen = (char *)OVL2_CX + 0xD98;
    OVL2_DC0->selection->view.list.selectedRow = pictureMenuState->selectedRow;
    for (i = 0; i < 4; i++) {
        if (i + (pictureMenuState->pageIndex << 2) < pictureMenuState->pictureCount) {
            *(i + OVL2_DC0->selection->view.list.rowStatus) = seen[pictureMenuState->pictureIds[i + (pictureMenuState->pageIndex << 2)]];
            *(i + OVL2_DC0->selection->listRowKinds) = 2;
        } else {
            *(i + OVL2_DC0->selection->view.list.rowStatus) = 0;
            *(i + OVL2_DC0->selection->listRowKinds) = 0;
        }
    }
}

int dispatchSinglePictureStep(void) {
    int (*fp)(void);
    fp = singlePictureBank.dispatch[OVL2_GS->menuStep];
    return fp();
}

void dispatchPictureMenuOpenDiscCheck(void)
{
    short i;

    i = OVL2_GS->menuStep;
    pictureDiscSteps[i]();
}

void dispatchPictureMenuCancelDiscCheck(void) {
    int *p;
    p = *(int **)&menuGraphics;
    stageDiscMaskSteps[((Ovl2Gs *)p)->menuStep]();
}

void reloadPictureMenu(void)
{
    if (OVL2_GS->loadStep == 3) {
        OVL2_DC0->selection->view.list.isPictureList = 1;
        OVL2_DC0->selection->view.list.pageArrow = 0;
        OVL2_DC0->selection->view.list.selectedRow = pictureMenuState->selectedRow;
        uploadPictureMenuPage(pictureMenuState->pageIndex);
        uploadPictureMenuSelection(pictureMenuState->selectedRow);
        OVL2_GS->menuPhase = 1;
        setActiveDrawSlotMask(0, 0xB);
        setMenuRamp(1, 1, 0, 0x78);
        setDrawSelectionByte(0x32, 1);
        OVL2_CX->pictureListIndex = 0;
        setDrawSelectionByte(1, OVL2_GS->menuChoice + 1);
    }
    menuLoadSteps[OVL2_GS->loadStep](0);
}

void idlePanelLoad(void) {
}

void queueResultsListRead(void)
{
    int r;

    displayScene->streamReadSlot = 0x7C;
    r = (int)allocResidentBytes(streamReadListSize(&displayScene->streamReadSlot, 1));
    OVL2_CX->assetReadPending = 1;
    enqueueStreamReadList(&displayScene->streamReadSlot, 1, r, clearAssetReadPending);
    OVL2_GS->loadStep++;
}

void waitForResultsListRead(void)
{
    if (OVL2_CX->assetReadPending != 1)
    {
        OVL2_GS->loadStep = 0;
    }
}

void queueRecordConfirmRead(void)
{
    int r;

    displayScene->streamReadSlot = 0x7D;
    r = (int)allocResidentBytes(streamReadListSize(&displayScene->streamReadSlot, 1));
    OVL2_CX->assetReadPending = 1;
    enqueueStreamReadList(&displayScene->streamReadSlot, 1, r, clearAssetReadPending);
    OVL2_GS->loadStep++;
}

void waitForRecordConfirmRead(void)
{
    if (OVL2_CX->assetReadPending != 1)
    {
        OVL2_GS->loadStep = 0;
    }
}

void *appendTexturedPanelQuad(int x, int y, Ovl2TexRect *s, int abr, void *buf)
{
    POLY_FT4 *p = buf;
    POLY_FT4 *q = p;
    int xx = x - 1, yy = y - 1;

    p++;
    setlen(q, 9);
    setcode(q, 0x2E);

    q->x0 = x;
    q->y0 = y;
    q->x1 = s->w + xx;
    q->y1 = y;
    q->x2 = x;
    q->y2 = s->h + yy;
    q->x3 = s->w + xx;
    q->y3 = s->h + yy;

    setUVWH(q, (s->x % 64) * 4, s->y % 256, (s16)s->w - 1, (s16)s->h - 1);
    q->r0 = 0x80;
    q->g0 = 0x80;
    q->b0 = 0x80;
    q->tpage = getTPage(0, abr, s->x, s->y);
    q->clut = 0x55A;
    addPrim(OVL2_GS->activeOrderingTable + 1, q);
    return p;
}

void resetControlMenuPage0(void)
{
    unsigned char *q;

    q = panelMenuState + 0x24;
    q[0x0] = 0x4;
    q[0x1] = 0x7;
    q[0x2] = 0x8;
    q[0x3] = 0xB;
    q[0x4] = 0xA;
    q[0x5] = 0x9;
    q[0x6] = 0x14;
    q[0x7] = 0x5;
    q[0x8] = 0x6;
    q[0x9] = 0xE;
    q[0xB] = 0xC;
    q[0xA] = 0x10;
    q[0xC] = 0xD;
    q[0xD] = 0x12;
    q[0xE] = 0x13;
    q = panelMenuState + 0x84;
    q[0x0] = 0x0;
    q[0x1] = 0x2;
    q[0x2] = 0x8;
    q[0x3] = 0xA;
    q = panelMenuState + 0x9C;
    q[0x0] = 0x1;
    q[0x1] = 0x0;
    q[0x2] = 0x0;
    q[0x3] = 0x0;
    panelMenuState[0xB5] = 1;
    panelMenuState[0xB4] = 1;
}

void resetControlMenuPage1(void)
{
    unsigned char *q;

    q = panelMenuState + 0x34;
    q[0x0] = 0x14;
    q[0x1] = 0xE;
    q[0x2] = 0x1;
    q[0x3] = 0x5;
    q[0x4] = 0x4;
    q[0x5] = 0x0;
    q[0x6] = 0x14;
    q[0x7] = 0x14;
    q[0x8] = 0xD;
    q[0x9] = 0x10;
    q[0xA] = 0x7;
    q[0xB] = 0xC;
    q[0xC] = 0x6;
    q[0xD] = 0x14;
    q[0xE] = 0x14;
    q = panelMenuState + 0x88;
    q[0x0] = 0xC;
    q[0x1] = 0xC;
    q[0x2] = 0xC;
    q[0x3] = 0x2;
    q = panelMenuState + 0xA0;
    q[0x0] = 0x0;
    q[0x1] = 0x0;
    q[0x2] = 0x0;
    q[0x3] = 0x0;
    panelMenuState[0xB5] = 1;
    panelMenuState[0xB4] = 1;
}

void resetControlMenuPage2(void)
{
    unsigned char *q;

    q = panelMenuState + 0x44;
    q[0] = 4;
    q[1] = 7;
    q[2] = 1;
    q[3] = 3;
    q[4] = 2;
    q[5] = 0;
    q[6] = 20;
    q[7] = 5;
    q[8] = 6;
    q[9] = 14;
    q[11] = 12;
    q[10] = 16;
    q[12] = 13;
    q[13] = 20;
    q[14] = 19;
    panelMenuState[0xB5] = 1;
    panelMenuState[0xB4] = 1;
}

void resetControlMenuPage3(void)
{
    unsigned char *q;

    q = panelMenuState + 0x54;
    q[0x0] = 0x14;
    q[0x1] = 0x14;
    q[0x2] = 0x8;
    q[0x3] = 0xB;
    q[0x4] = 0xA;
    q[0x5] = 0x9;
    q[0x6] = 0x14;
    q[0x7] = 0x14;
    q[0x8] = 0x14;
    q[0x9] = 0x10;
    q[0xB] = 0xE;
    q[0xA] = 0xD;
    q[0xC] = 0xC;
    q[0xD] = 0x14;
    q[0xE] = 0x13;
    q = panelMenuState + 0x90;
    q[0x0] = 0x6;
    q[0x1] = 0x4;
    q[0x2] = 0x0;
    q[0x3] = 0x2;
    q = panelMenuState + 0xA8;
    q[0x0] = 0x0;
    q[0x1] = 0x0;
    q[0x2] = 0x1;
    q[0x3] = 0x0;
    panelMenuState[0xB5] = 1;
    panelMenuState[0xB4] = 1;
}

int firstPadProfile(int a0)
{
    if (a0 & 1) return 0;
    if (a0 & 2) return 1;
    if (a0 & 4) return 2;
    if (a0 & 8) return 3;
    if (a0 & 0x10) return 4;
    if (a0 & 0x20) return 5;
    return -1;
}

extern u8 controlToMenu[], profileToMenu[], menuToControl[];
extern s16 controlMasks[], axisOrder[];
#define PAD_CONTEXT ((GameDisplayState *)gameDisplayState)
#define PROFILES (PAD_CONTEXT->profiles)
typedef struct { char pad[0x15]; u8 mode[6]; } MenuPads;

void loadControlMenu(void)
{
    int i, j, k, index;
    u8 *keys, *reverse;
    PadOptions *p;
    int flags;
    u8 *fill;

    index = firstPadProfile(PAD_CONTEXT->input.deviceKind);
    for (i = 0; i < 5; i++) {
        keys = panelMenuState + 0x24 + profileToMenu[i] * 16;
        for (fill = keys + 14, j = 14; j >= 0; j--, fill--)
            *fill = 20;
        for (j = 11; j < 31; j++) {
            for (k = 0; k < 15; k++) {
                if (controlMasks[k] & PROFILES[i].buttons[j])
                    keys[k] = controlToMenu[j - 11];
            }
        }
        p = &PROFILES[i].options;
        keys = panelMenuState + 0x84 + profileToMenu[i] * 4;
        reverse = panelMenuState + 0x9C + profileToMenu[i] * 4;
        for (fill = keys + 3, j = 3; j >= 0; j--, fill--)
            *fill = 12;
        for (j = 0; j < 6; j++) {
            for (k = 0; k < 4; k++) {
                if (axisOrder[k] == p->axis[j]) {
                    keys[k] = j * 2;
                    switch (j * 2) {
                    case 0:
                        if (p->flags & 4) reverse[k] = 0;
                        else reverse[k] = 1;
                        break;
                    case 6:
                        if (p->flags & 8) reverse[k] = 0;
                        else reverse[k] = 1;
                        break;
                    case 8:
                        if (p->flags & 16) reverse[k] = 1;
                        else reverse[k] = 0;
                        break;
                    }
                }
            }
        }
        if (p->flags & 2)
            ((MenuPads *)panelMenuState)->mode[profileToMenu[i]] = 0;
        else if (p->flags & 1)
            ((MenuPads *)panelMenuState)->mode[profileToMenu[i]] = 2;
        else
            ((MenuPads *)panelMenuState)->mode[profileToMenu[i]] = 1;
    }
    if (PAD_CONTEXT->input.flags & 4)
        panelMenuState[0x14] = 0;
    else
        panelMenuState[0x14] = 1;
    if (index >= 0) {
        p = &PROFILES[index].options;
        if (PAD_CONTEXT->input.deviceKind == 4)
            panelMenuState[0x1B] = p->values[0].sensitivity / 38U - 1;
        else
            panelMenuState[0x1B] = p->values[0].sensitivity / 16 - 1;
        flags = PROFILES[index].flags;
        if (flags & 8) panelMenuState[0xB4] = 1;
        else panelMenuState[0xB4] = 0;
        if (flags & 16) panelMenuState[0xB5] = 1;
        else panelMenuState[0xB5] = 0;
    }
}

void applyControlMenu(void)
{
    u8 empty, level;
    int i, j, index, action;
    u8 *keys, *reverse;
    PadOptions *p;
    int *flags;
    u8 *fill;
    u8 *value;
    PadProfile *profile;

    index = firstPadProfile(PAD_CONTEXT->input.deviceKind);
    for (i = 0; i < 5; i++) {
        keys = panelMenuState + 0x24 + profileToMenu[i] * 16;
        for (j = 11; j < 32; j++)
            PROFILES[i].buttons[j] = 0;
        for (j = 0; j < 15; j++) {
            if (menuToControl[keys[j]] != 31)
                PROFILES[i].buttons[menuToControl[keys[j]]] = controlMasks[j];
        }
        p = &PROFILES[i].options;
        keys = panelMenuState + 0x84 + profileToMenu[i] * 4;
        reverse = panelMenuState + 0x9C + profileToMenu[i] * 4;
        /* Descend within the profile, writing options.axis[5..0]. */
        empty = 0xFF;
        for (j = 5, fill = (u8 *)&PROFILES[i] + 0x45; j >= 0; j--, fill--)
            fill[0x12] = empty;
        for (j = 0; j < 4; j++) {
            action = keys[j] >> 1;
            if (action < 6) {
                p->axis[action] = axisOrder[j];
                switch (keys[j]) {
                case 0:
                    if (reverse[j] == 0) p->flags |= 4;
                    else p->flags &= ~4;
                    break;
                case 6:
                    if (reverse[j] == 0) p->flags |= 8;
                    else p->flags &= ~8;
                    break;
                case 8:
                    if (reverse[j] == 1) p->flags |= 16;
                    else p->flags &= ~16;
                    break;
                }
            }
        }
        p->flags &= ~3;
        switch (((MenuPads *)panelMenuState)->mode[profileToMenu[i]]) {
        case 0: p->flags |= 2; break;
        case 1: break;
        case 2: p->flags |= 1; break;
        }
    }
    PAD_CONTEXT->input.flags &= ~4;
    if (panelMenuState[0x14] == 0)
        PAD_CONTEXT->input.flags |= 4;
    if (index >= 0) {
        flags = &PROFILES[index].flags;
        if (panelMenuState[0xB4] == 1) *flags |= 8;
        else *flags &= ~8;
        if (panelMenuState[0xB5] == 1) *flags |= 16;
        else *flags &= ~16;
        profile = &PROFILES[index];
        /* Four sensitivity bytes at profile offsets 0x4F, 0x4B, 0x47, 0x43. */
        switch (panelMenuState[0x1B]) {
        case 0:
            if (PAD_CONTEXT->input.deviceKind == 4) {
                level = 38;
                for (j = 3, value = (u8 *)profile + 0x4C; j >= 0; j--, value -= 4)
                    value[3] = level;
            } else {
                level = 16;
                for (j = 3, value = (u8 *)profile + 0x4C; j >= 0; j--, value -= 4)
                    value[3] = level;
            }
            break;
        case 1:
            if (PAD_CONTEXT->input.deviceKind == 4) {
                level = 76;
                for (j = 3, value = (u8 *)profile + 0x4C; j >= 0; j--, value -= 4)
                    value[3] = level;
            } else {
                level = 32;
                for (j = 3, value = (u8 *)profile + 0x4C; j >= 0; j--, value -= 4)
                    value[3] = level;
            }
            break;
        case 2:
            if (PAD_CONTEXT->input.deviceKind == 4) {
                level = 114;
                for (j = 3, value = (u8 *)profile + 0x4C; j >= 0; j--, value -= 4)
                    value[3] = level;
            } else {
                level = 48;
                for (j = 3, value = (u8 *)profile + 0x4C; j >= 0; j--, value -= 4)
                    value[3] = level;
            }
            break;
        }
    }
}

void startPanelMenuOpening(void)
{
    unsigned char *p;

    uploadMenuTimBundle(*(int *)((char *)menuGraphics + 0x98));
    setActiveDrawSlotMask(0, 3);
    p = panelMenuState;
    if (p[5] == 0) {
        setActiveDrawSlotMask(2, 1);
        panelMenuState[1] = 1;
    } else {
        setActiveDrawSlotMask(2, 2);
        panelMenuState[1] = 4;
    }
    setMenuRamp(1, 1, 0, 0x28);
    setMenuRamp(2, 1, 0, 0x28);
    setDrawSelectionByte(1, 4);
    setDrawSelectionByte(5, panelMenuState[4]);
    setDrawSelectionByte(0x3E, 1);
}

void stepPanelMenuOpening(void)
{
    int r;

    if (getDrawSlotPhase(0, 1) == 0) {
        menuGraphics[0x69]++;
    }

    r = getMenuRampState(1);
    if (r == 2) {
        panelMenuState[1] = r;
    }
    setDrawSelectionByte(5, panelMenuState[4]);
}
