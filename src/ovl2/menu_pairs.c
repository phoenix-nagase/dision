#include "common.h"
#include "ovl2/functions.h"

/* The dispatcher at 0x80109814 selects these banks by menu state. */
extern void initMenuChoice(void);
extern void selectInitialViewerBank(void);
extern void dispatchMenuViewerStep(void);
extern void initDetailMenu(void);
extern void dispatchDetailMenuStep(void);

void (*menuChoicePhases[2])(void) = {initMenuChoice, dispatchMenuChoiceAndLoad};
void (*menuPhases1[2])(void) = {selectInitialViewerBank, dispatchMenuViewerStep};
void (*menuPhases2[2])(void) = {initDetailMenu, dispatchDetailMenuStep};
