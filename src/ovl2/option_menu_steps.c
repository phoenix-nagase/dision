#include "common.h"

extern int initOptionMenu(u8 *);
extern int handleOptionMenuInput(u8 *);
extern int applyOptionMenuValues(u8 *);

int (*optionMenuSteps[3])(u8 *) = {
    initOptionMenu, handleOptionMenuInput, applyOptionMenuValues
};
