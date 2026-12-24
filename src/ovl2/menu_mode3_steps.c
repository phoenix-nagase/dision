#include "common.h"
#include "ovl2/menu_modes.h"

extern void initSettingsMenu(void);
extern int stepSettingsMenuOpening(void);
extern void handleSettingsMenuInput(void);
extern void finishSettingsMenuSelection(void);
extern void updatePanelSoundOptions(void);
extern void drawColorRamps(void);
extern int updatePanelScreenPosition(void);
extern void stepOptionMenu(void);

MenuMode3Steps menuMode3Steps = {
    initSettingsMenu, stepSettingsMenuOpening, handleSettingsMenuInput, finishSettingsMenuSelection,
    updatePanelSoundOptions, drawColorRamps, updatePanelScreenPosition, stepOptionMenu
};
