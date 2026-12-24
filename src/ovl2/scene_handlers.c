#include "common.h"
#include "ovl2/functions.h"

/* The resident scene descriptor at 0x800B0164 selects this table
   while overlay 2 occupies the shared slot. */
extern int initOverlay2Scene(void);
extern int runDebriefFrame(void);
extern int initGroundLoadNotices(void);
extern int showGroundLoadNotices(void);
extern int stepGroundLoadingScreen(void);
extern int func_800FD634(void);
extern int func_800FD698(void);
extern int stepMenuSceneEntry(void);
extern int runMenuSceneFrame(void);

int (*overlay2SceneHandlers[9])(void) = {
    initOverlay2Scene, runDebriefFrame, initGroundLoadNotices,
    showGroundLoadNotices, stepGroundLoadingScreen, func_800FD634,
    func_800FD698, stepMenuSceneEntry, runMenuSceneFrame,
};
