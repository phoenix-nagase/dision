#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libgpu.h"

extern GameSampleDescriptor gameSampleDescriptors[];
int findPooledVoiceBySample(int);
s32 func_8002DBE0(s32 id)
{
    int c = *(u8 *)&gameSampleDescriptors[id];

    if (c != 0xFF || (c = findPooledVoiceBySample(id)) != 0xFF || (c = reservePooledVoice()) != 0xFF) {
        initGameVoice(id, c);
        return c;
    }
    return 0xFF;
}
