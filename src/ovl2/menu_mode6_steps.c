#include "common.h"
#include "ovl2/menu_modes.h"

extern void func_800DCB5C(void);
extern void func_800DCBE0(void);
extern void func_800DCC80(void);
extern int func_800DCDC4(void);

MenuMode6Steps menuMode6Steps = {
    func_800DCB5C, func_800DCBE0, func_800DCC80, func_800DCDC4
};
