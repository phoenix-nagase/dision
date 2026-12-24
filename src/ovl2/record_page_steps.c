#include "ovl2/menu_banks.h"

extern void showRecordPage(void);
extern void handleRecordPageInput(void);
extern void applyRecordPageAction(void);
extern void showRecordDifficultyMenu(void);
extern void handleRecordDifficultyInput(void);
extern void applyRecordDifficultyAction(void);
extern void selectPageEntry(void);
extern void updateRecordDiscPrompt(void);

void (*recordPageSteps[8])(void) = {
    showRecordPage, handleRecordPageInput, applyRecordPageAction, showRecordDifficultyMenu,
    handleRecordDifficultyInput, applyRecordDifficultyAction, selectPageEntry, updateRecordDiscPrompt
};

extern void initRecordPage(void);
extern int advanceRecordViewerStep(void);
extern void updateRecordViewer(void);

RecordViewerSteps recordViewerSteps = {
    initRecordPage, advanceRecordViewerStep, updateRecordViewer
};
