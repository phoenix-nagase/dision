#include "common.h"

extern void func_800CF854(void);
extern void func_800CF9A8(void);
extern void func_800CFF5C(void);
extern void func_800D0034(void);
extern void func_800D013C(void);
extern void func_800D04F4(void);

void (*D_80109D78[])(void) = {
    func_800CF854, func_800CF9A8, func_800CFF5C,
    func_800D0034, func_800D013C, func_800D04F4,
};
