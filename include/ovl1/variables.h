#ifndef OVL1_VARIABLES_H
#define OVL1_VARIABLES_H

/* Globals of overlay 1 (ACE.BPB entry 1), by address. */

#include "structs.h"

extern GameDisplayState *gameDisplayState;
extern Ovl1Handler *menuGroups[8];
extern Ovl1Handler *menuPages[20];
extern Ovl1Handler *secondaryMenuPages[12];
extern u8 menuStageDiscMask[];
extern TitleMenuState *titleMenuState;
extern MenuDrawContext *menuDrawContext;
extern char saveClock[12];
extern CardHeader *cardHeader;
extern TitleCardState *cardState;

#endif /* OVL1_VARIABLES_H */
