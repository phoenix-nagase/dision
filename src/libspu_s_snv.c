#include "common.h"

extern int _SpuSetAnyVoice(int, int, int, int);

int SpuSetNoiseVoice(int on_off, int voice)
{
    return _SpuSetAnyVoice(on_off, voice, 0xCA, 0xCB);
}
