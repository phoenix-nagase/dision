#include "common.h"
#include "vab.h"

void _SsVmKeyOffNow(int unused)
{
    int low, high;
    u16 ch = bootVoiceIndex;

    if (ch < 16) {
        low = 1 << ch;
        high = 0;
    } else {
        low = 0;
        high = 1 << (ch - 16);
    }
    soundVoices[ch].keyState = 0;
    soundVoices[ch].pitch = 0;
    soundVoices[ch].sample = 0;
    pendingKeyOffLow |= low;
    pendingKeyOffHigh |= high;
    pendingKeyOnLow &= ~pendingKeyOffLow;
    pendingKeyOnHigh &= ~pendingKeyOffHigh;
}
