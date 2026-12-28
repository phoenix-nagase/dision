#include "common.h"
#include "midi_track.h"
#include "region.h"

#ifndef REGION_INTERNATIONAL
u16 bootVoiceDefaults[8] = {0, 0, 0x1000, 0x3000, 0xBF, 0, 0, 0};
#endif
u16 bootSpuDefaults[16] = {0x3FFF, 0x3FFF};

/* Clear each row from the last slot back to the first. */
extern unsigned int soundInitRows[32][16];
extern void _SsVmInit(int);

void _SsInit(void)
{
    int i;
    int j;
    volatile unsigned short *dst;

#ifndef REGION_INTERNATIONAL
    dst = (volatile unsigned short *)0x1F801C00;
    for (i = 0; i < 0x18; i++) {
        for (j = 0; j < 8; j++) {
            *dst++ = bootVoiceDefaults[j];
        }
    }
#endif

    dst = (volatile unsigned short *)0x1F801D80;
    for (i = 0; i < 0x10; i++) {
        *dst++ = bootSpuDefaults[i];
    }

    _SsVmInit(0x18);

    for (j = 0; j < 0x20; j++) {
        for (i = 0xF; i >= 0; i--) {
            soundInitRows[j][i] = 0;
        }
    }

    soundTickRate = 0x3C;
    activeSequenceMask = 0;
    soundManagerBusy = 0;
}
