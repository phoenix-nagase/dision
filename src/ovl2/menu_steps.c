#include "common.h"

extern void func_800D1410(void);
extern void func_800D1418(void);
extern void func_800D14A0(void);
extern void func_800D14D0(void);
extern void func_800D1558(void);

void (*D_8010AC6C[])(void) = {
    func_800D1410, func_800D1418, func_800D14A0, func_800D14D0,
    func_800D1558,
};
