#include "common.h"

extern unsigned long _SpuGetAnyVoice(int low, int high);

unsigned long SpuGetReverbVoice(void)
{
    return _SpuGetAnyVoice(0xCC, 0xCD);
}
