#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/map_steps.h"

extern void beginMapIntro(void);
extern void stepMapIntro(void);
extern void initMapDrawBuffers(void);
extern void startMapPlaybackCountdown(void);
extern int stepMapPlayback(void);
extern void beginMapExit(void);
extern void stepMapExit(void);
extern int initMapScreen(void);
extern void updateMapScreen(void);

/* Preserve the two provisional integer returns. The dispatchers ignore them. */
MapStep mapIntroSteps[2] = {beginMapIntro, stepMapIntro};
MapMiddle mapMiddleSteps = {initMapDrawBuffers, startMapPlaybackCountdown, stepMapPlayback};
MapStep mapExitSteps[2] = {beginMapExit, stepMapExit};

/* The bytes at +0x9D4 and +0x9D5 select a phase and a step within it. */
MapPhases mapPhaseSteps = {mapIntroSteps, &mapMiddleSteps, mapExitSteps};

MapScreenSteps mapScreenSteps = {initMapScreen, updateMapScreen};

extern void beginMenuFadeOut(void);
extern void waitForMenuEffectFade(void);
extern void stepMenuColorFade(void);
extern void finishMenuFadeOut(void);

int menuFadeFrames = 0;
MapStep menuFadeSteps[4] = {
    beginMenuFadeOut, waitForMenuEffectFade, stepMenuColorFade, finishMenuFadeOut
};

/* The list dispatcher follows immediately after these 48 records. */
PreviewEntry previewEntries[48] = {
    {0x1A0, 2, 0, 0},
    {0x1A1, 2, 0, 0},
    {0x1A2, 2, 69, 0},
    {0x1A3, 2, 70, 0},
    {0x1A4, 2, 97, 0},
    {0x1A5, 2, 71, 0},
    {0x1A6, 2, 72, 0},
    {0x1A7, 2, 98, 0},
    {0x1A8, 2, 73, 0},
    {0x1A9, 2, 74, 0},
    {0x1AA, 2, 75, 0},
    {0x1AB, 2, 0, 0},
    {0x1AC, 2, 0, 0},
    {0x1AD, 2, 0, 0},
    {0x1AE, 2, 0, 0},
    {0x1AF, 2, 0, 0},
    {0x1B0, 2, 0, 0},
    {0x1B1, 2, 76, 0},
    {0x1B2, 2, 77, 0},
    {0x1B3, 2, 78, 0},
    {0x1B4, 2, 79, 0},
    {0x1B5, 2, 80, 0},
    {0x1B6, 2, 81, 0},
    {0x1B7, 2, 82, 0},
    {0x1B8, 2, 99, 0},
    {0x1B9, 2, 83, 0},
    {0x1BA, 2, 0, 0},
    {0x1BB, 2, 0, 0},
    {0x1BC, 2, 84, 0},
    {0x1BD, 2, 85, 0},
    {0x1BE, 2, 86, 0},
    {0x1BF, 2, 100, 0},
    {0x1C0, 2, 87, 0},
    {0x1C1, 2, 88, 0},
    {0x1C2, 2, 101, 0},
    {0x1C3, 2, 89, 0},
    {0x1C4, 2, 102, 0},
    {0x1C5, 2, 90, 0},
    {0x1CA, 2, 91, 0},
    {0x1C6, 2, 0, 0},
    {0x1C7, 2, 0, 0},
    {0x1C8, 2, 0, 0},
    {0x1C9, 2, 0, 0},
    {0x1CB, 2, 92, 0},
    {0x1CC, 2, 93, 0},
    {0x1CD, 2, 94, 0},
    {0x1CE, 2, 95, 0},
    {0x1CF, 2, 0, 0},
};

extern void initPreviewList(void);
extern void waitForPreviewListModel(void);
extern void updatePreviewList(void);
extern void finishPreviewListExit(void);
extern void installPreviewSelection(void);
extern void updateInteractivePreview(void);
extern void restorePreviewList(void);

MapStep previewSteps[7] = {
    initPreviewList, waitForPreviewListModel, updatePreviewList, finishPreviewListExit,
    installPreviewSelection, updateInteractivePreview, restorePreviewList
};
