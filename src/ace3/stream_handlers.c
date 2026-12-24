#include "common.h"
#include "ace3/structs.h"

s32 stepStreamNoOp(StreamCommand *);
s32 stepStreamReset(StreamCommand *);
s32 stepStreamRead(StreamCommand *);
s32 stepStreamTrackList(StreamCommand *);
s32 stepStreamPlayback(StreamCommand *);
s32 stepStreamFadeOut(StreamCommand *);
s32 stepStreamMode(StreamCommand *);

s32 (*streamHandlers[7])(StreamCommand *) = {
    stepStreamNoOp, stepStreamReset, stepStreamRead, stepStreamTrackList,
    stepStreamPlayback, stepStreamFadeOut, stepStreamMode
};
