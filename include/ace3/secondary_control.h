#ifndef ACE3_SECONDARY_CONTROL_H
#define ACE3_SECONDARY_CONTROL_H

#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libpress.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/stdio.h"

extern VoiceSourceMotion sourceAudio;
extern VECTOR particleZeroVelocity;
extern unsigned char actorPairStarts[];
extern unsigned char actorTripleStarts[];

/* GCC needs tentative definitions here for GP-relative accesses. */
SecondaryObjectBinding *secondaryObjectBindings;

#endif
