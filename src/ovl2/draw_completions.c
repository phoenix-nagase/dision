#include "common.h"

extern void drawScriptNoOp(void);
extern void func_800E1B48(void);
extern void func_800E1F54(void);
extern void func_800E1F6C(void);
extern void func_800E1F84(void);
extern void func_800E1F8C(void);

void (*drawBank0Callbacks[])(void) = {
    drawScriptNoOp, func_800E1B48, drawScriptNoOp, drawScriptNoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    func_800E1F54, drawScriptNoOp, drawScriptNoOp, func_800E1F6C,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
};

void (*drawBank1Callbacks[])(void) = {
    func_800E1F84, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    func_800E1F8C, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
};

void (*drawBank2Callbacks[])(void) = {
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
};

void (**ovl2Completions[])(void) = {
    drawBank0Callbacks, drawBank1Callbacks, drawBank2Callbacks,
};
