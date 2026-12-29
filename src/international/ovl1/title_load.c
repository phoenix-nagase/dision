#include "ovl1/international_title.h"

extern s32 titleLoadingList[];

void pollTitleCardPorts(void)
{
    updateMenuCardPortPolling();
    titleLoad->port0 = getMenuCardPortStatus(0);
    titleLoad->port1 = getMenuCardPortStatus(1);
}

int openTitleCard(void)
{
    titleLoad->flags = 0;
    if (DISPLAY->menuModeFlags & 1)
        return 2;
    titleLoad->flags |= 1;
    enableMenuCardEvents();
    resetMenuCardPorts();
    return 1;
}

int waitTitleCard(void)
{
    if (titleLoad->port0 & 1)
        return 0;
    return 1;
}

int checkTitleCard(void)
{
    if (titleLoad->port0 & 16)
        return 1;
    return 4;
}

int readTitleCard(void)
{
    int status = stepMenuCardRead(0, 1);

    if (status == -1)
        return 4;
    if (status == 1 || status == 3)
        return 1;
    if (status == 0)
        return 0;
    if (status == 2)
        return 4;
    return 0;
}

int advanceTitleCard(void)
{
    return 1;
}

int applyTitleAccount(void)
{
    unpackMenuSaveAccount();
    return 1;
}

int finishTitleCard(void)
{
    if (titleLoad->flags & 1) {
        disableMenuCardEvents();
        titleLoad->flags &= ~1;
    }
    return 2;
}

int cancelTitleCard(void)
{
    if (titleLoad->flags & 1) {
        disableMenuCardEvents();
        titleLoad->flags &= ~1;
    }
    return 4;
}

int showTitleLoadingList(void)
{
    bindMenuDrawList(titleLoadingList);
    selectMenuDrawList(1);
    return 1;
}

int selectTitleList(void)
{
    selectMenuDrawList(titleLoad->list);
    return 1;
}

#define SLOT displayScene->streamReadSlot

int requestTitleAssets(void)
{
    int address;

    SLOT = 69;
    address = (int)allocResidentBytes(streamReadListSize(&SLOT, 1));
    DISPLAY->assetReadPending = 1;
    enqueueStreamReadList(&SLOT, 1, address, clearAssetReadPending);
    return 1;
}

int waitTitleAssets(void)
{
    return !DISPLAY->assetReadPending;
}

int initTitleAssets(void)
{
    s32 **data = relocateOffsetList((void *)SLOT);

    titleLoad->assets = data;
    titleFrame->text = data[1];
    titleFrame->rows = data[2];
    bindMenuLabels(data[2], data[1]);
    loadSampleBank(data[4]);
    setResidentArenaCursor((u32)data[4]);
#ifdef REGION_USA
    initMenuTimBatch(data[3], 0x18000, 10);
#else
    initMenuTimBatch(data[3], 0x10000, 10);
#endif
    return 1;
}

int uploadTitleTextures(void)
{
    if (stepMenuTimBatch() == 1) {
        setResidentArenaCursor((u32)titleLoad->assets[3]);
        return 1;
    }
    return 0;
}

int finishTitleLoad(void)
{
    return 2;
}

void setTitleList(int list)
{
    titleLoad->list = list;
}

void bindTitleList(void)
{
    bindMenuDrawList(titleLoad->assets[0]);
    selectMenuDrawList(1);
}

TitleStep titleCardSteps[] = {
    openTitleCard, waitTitleCard, checkTitleCard, readTitleCard,
    advanceTitleCard, applyTitleAccount, finishTitleCard, cancelTitleCard
};

TitleStep titleLoadSteps[] = {
    showTitleLoadingList, selectTitleList, requestTitleAssets, waitTitleAssets,
    initTitleAssets, uploadTitleTextures, finishTitleLoad
};
