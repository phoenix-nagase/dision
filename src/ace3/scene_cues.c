#include "common.h"

#ifdef REGION_INTERNATIONAL
/* Use the types alone here. Declaring activeMissionId before the caption
 * state would move the common symbol to the beginning of this unit. */
#include "ace3/caption_types.h"

s16 scriptSavedHitPoints;
int activeCaption;
CaptionRange *captionRanges;
s32 radioStreamPhase;
RadioCueQueue *radioCueQueue;
int captionIndex;
CaptionStep *captionSteps;
u8 *captionText;
int captionStep;
s32 radioCueState;
u8 activeMissionId;
int captionElapsed;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(RadioCueQueue) == 0x18, "radio queue allocation");
_Static_assert(sizeof(CaptionRange) == 4, "caption range stride");
_Static_assert(sizeof(CaptionStep) == 4, "caption step stride");
#endif
#else
#include "ace3/structs.h"

/* Saved object field, cue phase and the tables used to play timed steps. */
s16 scriptSavedHitPoints;
s32 radioStreamPhase;
RadioCueQueue *radioCueQueue;
s32 radioCueCount;
s32 radioCueState;
RadioCueStep *radioCueSteps;
RadioScriptState *radioScriptState;
RadioCueEntry *radioCueDirectory;
#endif
