#include "common.h"

extern void drawScriptNoOp(void);
extern void drawMenuChoicePointers(void);
extern void drawBank0Slot12NoOp(void);
extern void drawBank0Slot15NoOp(void);
extern void drawBank1Slot0NoOp(void);
extern void drawBank1Slot4NoOp(void);

void (*drawBank0Callbacks[])(void) = {
    drawScriptNoOp, drawMenuChoicePointers, drawScriptNoOp, drawScriptNoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    drawScriptNoOp, drawScriptNoOp, drawScriptNoOp, drawScriptNoOp,
    drawBank0Slot12NoOp, drawScriptNoOp, drawScriptNoOp, drawBank0Slot15NoOp,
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
