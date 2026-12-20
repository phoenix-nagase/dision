#include "common.h"

extern void func_800F29E8(void);
extern void func_800F2A8C(void);
extern void func_800F2B6C(void);
extern void func_800F2C34(void);
extern void func_800F2D1C(void);
extern void func_800F2DC0(void);
extern void func_800F2EB0(void);
extern void func_800F3020(void);
extern void func_800F3064(void);
extern void func_800F30D4(void);

void (*D_8010B9F0[])(void) = {
    func_800F29E8, func_800F2A8C, func_800F2B6C, func_800F2C34,
    func_800F2D1C, func_800F2DC0,
};

void (*D_8010BA08[])(void) = {
    func_800F2EB0, func_800F3020, func_800F3064, func_800F30D4,
};
