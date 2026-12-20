#include "common.h"

extern int func_800FB4F0(void);
extern int func_800FB574(void);
extern int func_800FB58C(void);
extern int func_800FB6E8(void);
extern int func_800FB7A4(void);
extern int func_800FB7F4(void);
extern int func_800FB948(void);
extern int func_800FB9C4(void);
extern int func_800FBA30(void);
extern int func_800FBB74(void);
extern int func_800FBBE0(void);
extern int func_800FBC0C(void);

/* Both state machines index by the byte at +0x7D. The shared six steps
   occupy slots 0..5 in the first table and 3..8 in the second. */
int (*D_80111710[])(void) = {
    func_800FB6E8, func_800FB7A4, func_800FB7F4, func_800FB948,
    func_800FB9C4, func_800FBA30, func_800FBBE0, func_800FBC0C,
};

int (*D_80111730[])(void) = {
    func_800FB4F0, func_800FB574, func_800FB58C, func_800FB6E8,
    func_800FB7A4, func_800FB7F4, func_800FB948, func_800FB9C4,
    func_800FBA30, func_800FBB74,
};
