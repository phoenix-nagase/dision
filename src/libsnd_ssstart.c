#include "common.h"
#include "psyq/libapi.h"
#include "sound_tick.h"

void runChainedSoundTick(void);
void runHalfRateSoundTick(void);

void startSoundTick(int first)
{
    int timer;
    u16 period;
    int i;

    /* The SDK spins briefly before installing the clock. */
    for (i = 999; i >= 0; i--)
        ;
    timer = 0xF2000002;
    period = 0x44E8;
    soundTickMode.flags.vsync = 0;
    soundTickMode.flags.halfRate = 0;
    soundTickMode.flags.interrupt = 6;
    soundTickMode.callbacks[1] = 0;

    switch (soundTickMode.mode) {
    case 0:
        soundTickMode.flags.interrupt = 0x7F;
        return;
    case 2:
        break;
    case 5:
        soundTickMode.flags.interrupt = 0;
        if (!first) {
            soundTickMode.flags.vsync = 1;
        } else {
            timer = 0xF2000003;
            period = 1;
        }
        break;
    case 3:
        period = 0x89D0;
        break;
    default:
        if (soundTickMode.external)
            return;
        if (soundTickMode.mode < 70) {
            period = 0x204CC0 / soundTickMode.mode;
            soundTickMode.flags.halfRate++;
        } else {
            period = 0x409980 / soundTickMode.mode;
        }
    }
    if (soundTickMode.flags.vsync) {
        EnterCriticalSection();
        VSyncCallback(soundTickMode.callbacks[0]);
    } else {
        EnterCriticalSection();
        ResetRCnt(timer);
        SetRCnt(timer, period, 0x1000);
        if (!soundTickMode.flags.interrupt) {
            /* FAKE(asm): the channel goes directly into a0. */
            register int slot __asm__("$4") = 0;
            InterruptHandler none;
            /* FAKE(asm): keep a1 independent of the zero in a0. */
            __asm__ volatile("" : "=r"(slot) : "0"(slot));
            none = 0;
            soundTickMode.callbacks[1] = InterruptCallback(slot, none);
            InterruptCallback(soundTickMode.flags.interrupt, runChainedSoundTick);
        } else if (soundTickMode.flags.halfRate) {
            InterruptCallback(soundTickMode.flags.interrupt, runHalfRateSoundTick);
        } else {
            InterruptCallback(soundTickMode.flags.interrupt, soundTickMode.callbacks[0]);
        }
    }
    ExitCriticalSection();
}

void SsStart(void)
{
    startSoundTick(1);
}

void SsStart2(void)
{
    startSoundTick(0);
}

void runChainedSoundTick(void)
{
    if (soundTickMode.callbacks[1])
        soundTickMode.callbacks[1]();
    soundTickMode.callbacks[0]();
}

void runHalfRateSoundTick(void)
{
    if (soundTickPhase == 0) {
        soundTickPhase = 1;
    } else {
        soundTickPhase = 0;
        soundTickMode.callbacks[0]();
    }
}
