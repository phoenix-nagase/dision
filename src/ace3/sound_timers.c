#include "common.h"
#include "psyq/libspu.h"
#include "ace3/structs.h"

SoundTimer soundTimers[8];
QueuedSound queuedSounds[32];
SpuReverbDepth gameReverb;
