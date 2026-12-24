#include "common.h"
#include "ovl2/menu_modes.h"

extern void func_800DA4F4(void);
extern int func_800DA5EC(void);
extern void func_800DA66C(void);
extern void func_800DA870(void);
extern void func_800DAA6C(void);
extern void drawColorRamps(void);
extern int func_800DB714(void);
extern void stepOptionMenu(void);

MenuMode3Steps menuMode3Steps = {
    func_800DA4F4, func_800DA5EC, func_800DA66C, func_800DA870,
    func_800DAA6C, drawColorRamps, func_800DB714, stepOptionMenu
};
