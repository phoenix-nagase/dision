#include "common.h"

extern void func_800DE718(void);
extern void func_800DE73C(void);

void (*menuPhases5[2])(void) = {func_800DE718, func_800DE73C};
