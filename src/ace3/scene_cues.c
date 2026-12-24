#include "common.h"
#include "ace3/structs.h"

/* Saved object field, cue phase and the tables used to play timed steps. */
s16 D_800BD018;
s32 radioStreamPhase;
RadioCueQueue *radioCueQueue;
s32 radioCueCount;
s32 radioCueState;
RadioCueStep *radioCueSteps;
RadioScriptState *radioScriptState;
RadioCueEntry *radioCueDirectory;
