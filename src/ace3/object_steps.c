#include "common.h"
#include "ace3/structs.h"

SteeringStep *objectSteps[16];
u8 displayNameUpper[16];
VoiceSourceMotion objectAudio;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(objectSteps) == 64, "step pointers");
_Static_assert(sizeof(SteeringStep) == 32, "step stride");
_Static_assert(sizeof(VoiceSourceMotion) == 12, "spatial audio");
#endif
