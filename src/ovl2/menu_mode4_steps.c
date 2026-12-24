#include "common.h"
#include "ovl2/menu_modes.h"

extern void func_800F6CB4(void);

void (*menuMode4Steps[1])(void) = {func_800F6CB4};
