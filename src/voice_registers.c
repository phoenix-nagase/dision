#include "common.h"
#include "vab.h"

/* Eight halfwords per voice. The last two are cleared with the rest,
   but the flush path only consumes the first six. */
u16 voiceRegisters[SOUND_VOICES][8];

/* _SsVmFlush calls this when soundVoices[voice].f1E is nonzero. */
void (*D_801CEA90)(int voice);

u32 zeroEnvelopeIndex;
