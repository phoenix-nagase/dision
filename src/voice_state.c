#include "common.h"
#include "vab.h"

SoundVoice soundVoices[SOUND_VOICES];
u8 voiceDirty[SOUND_VOICES];

/* _SsVmFlush calls this when soundVoices[voice].f2A is nonzero. */
void (*D_801CE908)(int voice);
