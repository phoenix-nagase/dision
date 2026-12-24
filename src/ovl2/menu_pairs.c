#include "common.h"
#include "ovl2/functions.h"

/* The dispatcher at 0x80109814 selects these banks by menu state. */
extern void func_800CF364(void);
extern void selectInitialViewerBank(void);
extern void dispatchMenuViewerStep(void);
extern void func_800D0588(void);
extern void func_800D07C0(void);

void (*menuChoicePhases[2])(void) = {func_800CF364, func_800CF494};
void (*menuPhases1[2])(void) = {selectInitialViewerBank, dispatchMenuViewerStep};
void (*menuPhases2[2])(void) = {func_800D0588, func_800D07C0};
