#include "common.h"
#include "ovl2/menu_modes.h"

extern void startPanelMenuOpening(void);
extern void stepPanelMenuOpening(void);
extern void func_800D2568(void);
extern void func_800D2BCC(void);
extern void func_800D2D74(void);
extern void stepThreeWayChoice(void);
extern int func_800D2FA8(void);
extern void func_800D3088(void);
extern int func_800D8CA8(void);

MenuMode0Steps menuMode0Steps = {
    startPanelMenuOpening, stepPanelMenuOpening, func_800D2568, func_800D2BCC,
    func_800D2D74, stepThreeWayChoice, func_800D2FA8
};

MenuMode1Steps menuMode1Steps = {func_800D3088, func_800D8CA8};
