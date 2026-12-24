#include "common.h"
#include "ovl2/menu_modes.h"

extern void startPanelMenuOpening(void);
extern void stepPanelMenuOpening(void);
extern void handlePanelMenuInput(void);
extern void finishPanelMenuSelection(void);
extern void stepThreeWayChoiceOpening(void);
extern void stepThreeWayChoice(void);
extern int finishThreeWayChoice(void);
extern void initControlMenu(void);
extern int stepControlMenu(void);

MenuMode0Steps menuMode0Steps = {
    startPanelMenuOpening, stepPanelMenuOpening, handlePanelMenuInput, finishPanelMenuSelection,
    stepThreeWayChoiceOpening, stepThreeWayChoice, finishThreeWayChoice
};

MenuMode1Steps menuMode1Steps = {initControlMenu, stepControlMenu};
