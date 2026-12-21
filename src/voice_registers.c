#include "common.h"
#include "vab.h"

/* Eight halfwords per voice. The last two are cleared with the rest,
   but the flush path only consumes the first six. */
u16 voiceRegisters[SOUND_VOICES][8];
