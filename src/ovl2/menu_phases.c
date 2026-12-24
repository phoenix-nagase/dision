#include "common.h"
#include "ovl2/functions.h"
#include "ovl2/menu_phases.h"

extern int func_800D09E8(void);
extern void func_800D0C34(void);
extern void func_800D12E0(void);
extern void func_800D1258(void);
extern void func_800D129C(void);
extern int func_800DE188(void);
extern void func_800DE3CC(void);
extern void func_800DE4BC(void);
extern void func_800DE540(void);

MenuPhases3 menuPhases3 = {
    func_800D09E8, func_800D0C34, func_800D1214,
    func_800D12E0, func_800D1258, func_800D129C
};

MenuPhases4 menuPhases4 = {
    func_800DE188, func_800DE3CC, func_800DE4BC, func_800DE540
};
