#ifndef ACE3_SOUND_STREAM_H
#define ACE3_SOUND_STREAM_H

#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libspu.h"
#include "psyq/libpress.h"
#include "psyq/libgte.h"
#include "psyq/inline_c.h"

#include "psyq/libcd.h"
#include "psyq/stdio.h"

extern SpuCommonAttr gameSpuCommon;
extern VECTOR slotOrigin;
extern short audioPitchCurve[512];
extern SpuReverbDepth gameReverb;
extern InputLayout inputLayouts[11];
extern InputRect inputSpriteRects[30];
extern QueuedSound queuedSounds[32];
extern const char cdFreeRingError[];
extern const char cdRingCursor[16];

s32 submitCdIndexEntry(u32 *entry, s32 destinationAddress, s32 ringSize, void (*done)(s32), s32 flags);
int requestCdStreamPause(int requested);
int getDiscStatus(void);
int getCdRequestFlags(void);
int getCdStreamTicks(void);
s32 *getBusyStreamSlot(void);

#endif
