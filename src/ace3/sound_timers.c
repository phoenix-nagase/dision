#include "common.h"
#include "psyq/libspu.h"
#include "ace3/structs.h"

SoundTimer soundTimers[8];
Unk6570 queuedSounds[32];
SpuReverbDepth gameReverb;
