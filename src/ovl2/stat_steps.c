#include "common.h"

extern void beginStatPanelBrowsing(void);
extern void handleStatPanelBrowseInput(void);
extern void finishStatPanelBrowseTransition(void);
extern void waitForLoadoutCards(void);
extern void handleLoadoutConfirmation(void);
extern void finishLoadoutTransition(void);
extern void initStatPanel(void);
extern void runStatPanel(void);

/* The panel's own state is the first halfword at menuPicker. */
void (*statPanelSteps[6])(void) = {
    beginStatPanelBrowsing, handleStatPanelBrowseInput, finishStatPanelBrowseTransition,
    waitForLoadoutCards, handleLoadoutConfirmation, finishLoadoutTransition
};

/* The outer dispatcher selects this pair with menu index 2. */
void (*statPanelHandlers[2])(void) = {
    initStatPanel, runStatPanel
};
