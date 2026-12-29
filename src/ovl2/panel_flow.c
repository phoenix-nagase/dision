#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/menu_modes.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "ace3/offset_list.h"
#include "ovl2/panel.h"

extern u8 recordSelectionIds[20];
extern void (*menuLoadSteps[14])(int);
extern u8 panelOrder0[], panelOrder1[], panelOrder2[], panelOrder3[];
extern Ovl2GLine3 panelLines0[], panelLines1[], panelLines2[], panelLines3[];

void finishRecordConfirmSetup(unsigned char *context)
{
    int *s0;
    int t;
    int **pp;

    resetDrawSlotOffset(2, 0x16);
    setActiveDrawSlotMask(2, 0x400000);
    pp = &menuGraphics;
    if (OVL2_CX->assetReadPending == 1)
        return;
    t = displayScene->streamReadSlot;
    (*pp)[10] = t;
    s0 = (int *)relocateOffsetList((void *)t);
    uploadMenuTimBundle(s0[2]);
    setResidentArenaCursor(s0[2]);
    t = (int)relocateOffsetList((void *)s0[0]);
    (*pp)[0x75] = t;
    t = (int)relocateOffsetList((void *)s0[1]);
    (*pp)[0x77] = t;
    panelMenuState[1]++;
}

void handleRecordConfirmInput(unsigned char *context)
{
    if (OVL2_CX->pressed & 0x10) {
        if ((OVL2_CX->held & 0x2F) == 0) {
            *(int *)((char *)menuGraphics + 0x11C) = 1;
            gameDisplayState[0x95F] = 1;
            gameDisplayState[0x3A8] = recordSelectionIds[0];
        }
    }
    if (OVL2_CX->pressed & 0x20) {
        if ((OVL2_CX->held & 0x5F) == 0) {
            initDrawSlotMotion(0, 1);
            panelMenuState[0] = 0;
            panelMenuState[1] = 0;
            ((MenuMapGraphics *)menuGraphics)->viewerBank = 0;
            ((MenuMapGraphics *)menuGraphics)->menuStep = 0;
            gameDisplayState[0x95F] = 0;
            setResidentArenaCursor(*(int *)((char *)menuGraphics + 0x28));
            OVL2_CX->pressed = 0;
        }
    }
    stageScene->f4 = 0;
}

int initPanelMenu(void)
{
    int *p;

    OVL2_GS->menuInitTicks = OVL2_GS->menuInitTicks + 1;
    if (OVL2_GS->menuInitTicks < 2) {
        return 0;
    }
    {
        OVL2_GS->menuInitTicks = 0;
        OVL2_DD->controlPage = 0;
        panelMenuState[0] = 0;
        panelMenuState[1] = 0;
        panelMenuState[4] = 0;
        panelMenuState[5] = 0;
        panelMenuState[6] = 0;
        panelMenuState[2] = 0;
        OVL2_DD->optionMenuStep = 0;
        OVL2_DD->bindingEditorActive = 0;
        OVL2_DD->buttonView = 0;
        OVL2_DD->resetSelected = 0;
        OVL2_DD->axisRow = 0;
        OVL2_DD->buttonRow = 0;
        OVL2_DD->axisAction = 0;
        OVL2_DD->buttonAction = 0;
        OVL2_DD->axisEditStep = 0;
        OVL2_DD->buttonEditStep = 0;
        retractMenuPathSprites();
        OVL2_DD->buttonRowOrder[0] = panelOrder0;
        OVL2_DD->buttonRowOrder[1] = panelOrder1;
        OVL2_DD->buttonRowOrder[2] = panelOrder2;
        OVL2_DD->buttonRowOrder[3] = panelOrder3;
        OVL2_DD->buttonLines[0] = panelLines0;
        OVL2_DD->buttonLines[1] = panelLines1;
        OVL2_DD->buttonLines[2] = panelLines2;
        OVL2_DD->pageReloadPending = 0;
        OVL2_DD->buttonLines[3] = panelLines3;
        if (OVL2_DD->controlPage < 4) {
            uploadMenuTim(((int *)menuGraphics[0x1BC / 4])[OVL2_DD->controlPage]);
        }
        resetControlMenuPage0();
        resetControlMenuPage1();
        resetControlMenuPage2();
        resetControlMenuPage3();
        OVL2_GS->animationTick = 0;
        OVL2_GS->menuPhase = 1;
        OVL2_GS->loadStep = 0;
        p = (int *)relocateOffsetList((void *)displayScene->streamReadSlot);
        OVL2_GS->panelResources = p;
        setDrawScriptBank(relocateOffsetList((void *)p[1]), 0x16, 2);
        OVL2_GS->f98 = OVL2_GS->panelResources[2];
        OVL2_GS->fA0 = OVL2_GS->panelResources[4];
        OVL2_GS->fA4 = OVL2_GS->panelResources[5];
        OVL2_GS->fA8 = OVL2_GS->panelResources[6];
    }
}

extern void (*panelLoadSteps[])(void);

void updatePanelMenu(void)
{
    OVL2_DD->packetCursor = (void *)OVL2_GS->packetCursor;
    ((MenuModeDispatch const *)menuModeBanks[panelMenuState[0]])[panelMenuState[1]](panelMenuState);
    if (panelMenuState[2] == 1) {
        OVL2_GS->menuBank = 0;
        OVL2_GS->menuPhase = 0;
        OVL2_GS->choiceStep = 0;
        OVL2_GS->loadStep = 0;
        setResidentArenaCursor((int)panelMenuState);
    }
    panelLoadSteps[OVL2_GS->loadStep]();
    OVL2_GS->packetCursor = (int)OVL2_DD->packetCursor;
}

void startPanelMenuReload(void)
{
    OVL2_GS->menuPhase = OVL2_GS->menuPhase + 1;
    displayControl->clearR = 0x8F;
    displayControl->clearG = 0x87;
    displayControl->clearB = 0x53;
    displayControl->requestFlags |= 8;
    setMenuTrailState(2);
    OVL2_GS->loadStep = 0xA;
}

void reloadPanelMenuForRecordConfirm(void)
{
    menuLoadSteps[OVL2_GS->loadStep](0);
    if (OVL2_GS->loadStep == 3) {
        panelMenuState[0] = 9;
        panelMenuState[1] = 0;
        OVL2_DD->controlPage = 0;
        panelMenuState[4] = 0;
        panelMenuState[5] = 0;
        panelMenuState[6] = 0;
        panelMenuState[2] = 0;
        OVL2_DD->bindingEditorActive = 0;
        OVL2_DD->buttonView = 0;
        OVL2_DD->resetSelected = 0;
        OVL2_DD->axisRow = 0;
        OVL2_DD->buttonRow = 0;
        OVL2_DD->axisAction = 0;
        OVL2_DD->buttonAction = 0;
        OVL2_DD->axisEditStep = 0;
        OVL2_DD->buttonEditStep = 0;
        retractMenuPathSprites();
        OVL2_DD->buttonRowOrder[0] = panelOrder0;
        OVL2_DD->buttonRowOrder[1] = panelOrder1;
        OVL2_DD->buttonRowOrder[2] = panelOrder2;
        OVL2_DD->buttonRowOrder[3] = panelOrder3;
        OVL2_DD->buttonLines[0] = panelLines0;
        OVL2_DD->buttonLines[1] = panelLines1;
        OVL2_DD->buttonLines[2] = panelLines2;
        OVL2_DD->pageReloadPending = 0;
        OVL2_DD->buttonLines[3] = panelLines3;
        if (OVL2_DD->controlPage < 4) {
            uploadMenuTim(((int *)menuGraphics[0x1BC / 4])[OVL2_DD->controlPage]);
        }
        resetControlMenuPage0();
        resetControlMenuPage1();
        resetControlMenuPage2();
        resetControlMenuPage3();
        OVL2_GS->animationTick = 0;
        OVL2_GS->menuPhase = 1;
    }
}
