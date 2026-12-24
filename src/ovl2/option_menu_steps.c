#include "common.h"

extern int func_800DBAEC(u8 *);
extern int handleOptionMenuInput(u8 *);
extern int applyOptionMenuValues(u8 *);

int (*optionMenuSteps[3])(u8 *) = {
    func_800DBAEC, handleOptionMenuInput, applyOptionMenuValues
};
