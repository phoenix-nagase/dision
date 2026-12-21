#include "common.h"
#include "ace3/structs.h"

s32 func_8002BDC4(StreamCommand *);
s32 func_8002BDCC(StreamCommand *);
s32 stepStreamRead(StreamCommand *);
s32 func_8002BEE4(StreamCommand *);
s32 stepStreamPlayback(StreamCommand *);
s32 func_8002C2E4(StreamCommand *);
s32 stepStreamMode(StreamCommand *);

s32 (*streamHandlers[7])(StreamCommand *) = {
    func_8002BDC4, func_8002BDCC, stepStreamRead, func_8002BEE4,
    stepStreamPlayback, func_8002C2E4, stepStreamMode
};
