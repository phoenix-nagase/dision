#include "common.h"

extern void drawScriptNoOp(void);
extern void func_800E1B48(void);
extern void func_800E1F54(void);
extern void drawBank0Slot15NoOp(void);
extern void drawBank1Slot0NoOp(void);
extern void drawBank1Slot4NoOp(void);

void (*drawBank0Callbacks[])(void) = {
    drawScriptNoOp, func_800E1B48, drawScriptNoOp, drawScriptNoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    func_800E1F54, drawScriptNoOp, drawScriptNoOp, drawBank0Slot15NoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
};

void (*drawBank1Callbacks[])(void) = {
    drawBank1Slot0NoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    drawBank1Slot4NoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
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
