#include "ovl2/menu_banks.h"

extern void func_800FD958(void);
extern void func_800FD9CC(void);
extern void func_800FDE78(void);
extern void func_800FDF38(void);
extern void func_800FDF64(void);
extern void func_800FE0D4(void);
extern void selectPageEntry(void);
extern void updateRecordDiscPrompt(void);

void (*recordPageSteps[8])(void) = {
    func_800FD958, func_800FD9CC, func_800FDE78, func_800FDF38,
    func_800FDF64, func_800FE0D4, selectPageEntry, updateRecordDiscPrompt
};

extern void initRecordPage(void);
extern int advanceRecordViewerStep(void);
extern void updateRecordViewer(void);

RecordViewerSteps recordViewerSteps = {
    initRecordPage, advanceRecordViewerStep, updateRecordViewer
};
