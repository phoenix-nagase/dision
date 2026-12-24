#include "common.h"
#include "ovl2/menu_modes.h"

extern void menuMode4NoOp(void);

void (*menuMode4Steps[1])(void) = {menuMode4NoOp};
