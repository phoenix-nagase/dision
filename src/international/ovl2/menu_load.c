#include "common.h"
#include "ovl2/variables.h"
#include "ace3/resident.h"
#include "ace3/offset_list.h"
#include "ovl2/international_menu.h"

typedef struct {
    s32 **mission, **common;
    int list, frame;
    int total, completed, origin, missionSize;
} MenuLoad;

extern MenuLoad *menuLoad;
extern s32 menuLoadingList[];
extern int menuMissionFile(int);
extern void requestStreamReset(void *, void (*)(s32));
extern void copyMenuCardIcons(s32 *, s32 *);
extern void bindMenuLabels(s32 *, s32 *);
extern void loadSampleBank(void *);
extern void initMenuTrailVoices(void);
extern void readMenuTrailPalette(void);

/* Each image is followed by its palette. Widths count VRAM words. */
RECT menuBackupRects[3][2] = {
    {{512, 0, 64, 154}, {768, 500, 256, 1}},
    {{477, 212, 13, 10}, {384, 13, 16, 1}},
    {{448, 220, 26, 8}, {416, 50, 16, 1}}
};

#define DISPLAY ((GameDisplayState *)gameDisplayState)
#define SLOT displayScene->streamReadSlot

void setMenuLoadList(int list)
{
    menuLoad->list = list;
}

void bindCommonMenuList(void)
{
    bindMenuDrawList(menuLoad->common[3]);
    selectMenuDrawList(1);
}

void getMenuLoadProgress(int *total, int *done)
{
    *total = menuLoad->total;
    *done = menuLoad->completed;
    if (*total < *done)
        *done = *total;
}

void saveMenuTextures(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        menuFrame->images[i] = allocResidentBytes((menuBackupRects[i][0].w * 2) * menuBackupRects[i][0].h);
        menuFrame->palettes[i] = allocResidentBytes((menuBackupRects[i][1].w * 2) * menuBackupRects[i][1].h);
        StoreImage(&menuBackupRects[i][0], menuFrame->images[i]);
        StoreImage(&menuBackupRects[i][1], menuFrame->palettes[i]);
    }
    DrawSync(0);
    menuFrame->arenaMark = allocResidentBytes(4);
}

int bindMenuLoadingList(void)
{
    bindMenuDrawList(menuLoadingList);
    selectMenuDrawList(1);
    return 1;
}

int startMenuLoadAnimation(void)
{
    selectMenuDrawList(menuLoad->list);
    /* The PSX call reserves v0 as for an implicit int. No result is read. */
    ((int (*)(int, int))setMenuEntryValue)(1, 0);
    menuLoad->frame = 0;
    return 2;
}

int measureMenuLoad(void)
{
    menuLoad->completed = 0;
    SLOT = menuMissionFile(DISPLAY->missionSlot);
    menuLoad->total = streamReadListSize(&SLOT, 1);
    SLOT = 0x48;
    menuLoad->total += streamReadListSize(&SLOT, 1);
    return 2;
}

int requestMissionMenuAssets(void)
{
    int address;

    requestStreamReset(0, 0);
    SLOT = menuMissionFile(DISPLAY->missionSlot);
    menuLoad->missionSize = streamReadListSize(&SLOT, 1);
    address = (int)allocResidentBytes(menuLoad->missionSize);
    DISPLAY->assetReadPending = 1;
    enqueueStreamReadList(&SLOT, 1, address, clearAssetReadPending);
    menuLoad->origin = address;
    return 1;
}

int pollMissionMenuAssets(void)
{
    u32 position;

    getStreamReadProgress(&position);
    menuLoad->completed = position - menuLoad->origin;
    return !DISPLAY->assetReadPending;
}

int initMissionMenuAssets(void)
{
    s32 **data = relocateOffsetList((void *)SLOT);

    menuLoad->mission = data;
    menuFrame->briefingHeights = menuLoad->mission[0];
    menuFrame->briefingCommands = menuLoad->mission[1];
    menuFrame->resultText = menuLoad->mission[2];
    if (*menuLoad->mission[3])
        menuFrame->briefingUnitNames = relocateOffsetList(menuLoad->mission[3]);
    else
        menuFrame->briefingUnitNames = 0;
#ifdef REGION_USA
    initMenuTimBatch(data[4], 0x18000, 10);
#else
    initMenuTimBatch(data[4], 0x10000, 10);
#endif
    return 1;
}

int uploadMissionMenuAssets(void)
{
    if (stepMenuTimBatch() == 1) {
        setResidentArenaCursor((u32)menuLoad->mission[4]);
        return 2;
    }
    return 0;
}

int requestCommonMenuAssets(void)
{
    int address;

    requestStreamReset(0, 0);
    SLOT = 0x48;
    address = (int)allocResidentBytes(streamReadListSize(&SLOT, 1));
    DISPLAY->assetReadPending = 1;
    enqueueStreamReadList(&SLOT, 1, address, clearAssetReadPending);
    /* Carry the first read into the second progress count. */
    menuLoad->origin = address - menuLoad->completed;
    return 1;
}

int pollCommonMenuAssets(void)
{
    u32 position;

    getStreamReadProgress(&position);
    menuLoad->completed = position - menuLoad->origin;
    return !DISPLAY->assetReadPending;
}

int initCommonMenuAssets(void)
{
    s32 **data = relocateOffsetList((void *)SLOT);

    menuLoad->common = data;
    copyMenuCardIcons(data[12], data[11]);
    menuFrame->f200A0 = relocateOffsetList(data[6]);
    menuFrame->f200A4 = relocateOffsetList(data[0]);
    menuFrame->f200AC = relocateOffsetList(data[1]);
    menuFrame->f200B0 = relocateOffsetList(data[2]);
    menuFrame->f200C0 = data[4];
    menuFrame->f200C4 = data[5];
    menuFrame->f200B4 = data[7];
    bindMenuLabels(data[8], data[7]);
    initMenuTimBatch(data[10], 0x10000, 10);
    return 1;
}

int uploadCommonMenuAssets(void)
{
    if (stepMenuTimBatch() == 1) {
        setResidentArenaCursor((u32)menuLoad->common[10]);
        loadSampleBank(menuLoad->common[9]);
        setResidentArenaCursor((u32)menuLoad->common[9]);
        initMenuTrailVoices();
        readMenuTrailPalette();
        return 1;
    }
    return 0;
}

int stepMenuLoadAnimation(void)
{
    setMenuEntryValue(1, menuLoad->frame);
    if (menuLoad->frame < 10) {
        menuLoad->frame++;
        return 0;
    }
    return 2;
}

int finishMenuLoad(void)
{
    return 4;
}
