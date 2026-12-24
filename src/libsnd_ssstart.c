#include "common.h"
#include "sound_tick.h"

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libsnd_ssstart", func_8012D718);

extern void func_8012D718(int);

void SsStart(void)
{
    func_8012D718(1);
}

void SsStart2(void)
{
    func_8012D718(0);
}

void runChainedSoundTick(void)
{
    if (soundTickCallbacks[1])
        soundTickCallbacks[1]();
    soundTickCallbacks[0]();
}

void runHalfRateSoundTick(void)
{
    if (soundTickPhase == 0) {
        soundTickPhase = 1;
    } else {
        soundTickPhase = 0;
        soundTickCallbacks[0]();
    }
}
