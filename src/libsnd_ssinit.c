#include "common.h"

u16 bootVoiceDefaults[8] = {0, 0, 0x1000, 0x3000, 0xBF, 0, 0, 0};
u16 bootSpuDefaults[16] = {0x3FFF, 0x3FFF};

/* Clear each row from the last slot back to the first. */
extern unsigned int soundInitRows[32][16];
extern int D_801CDB44;
extern u32 D_801CDB40;
extern int D_801CDB3C;
extern void _SsVmInit(int);

void _SsInit(void)
{
    int i;
    int j;
    volatile unsigned short *dst;

    dst = (volatile unsigned short *)0x1F801C00;
    for (i = 0; i < 0x18; i++) {
        for (j = 0; j < 8; j++) {
            *dst++ = bootVoiceDefaults[j];
        }
    }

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

    D_801CDB44 = 0x3C;
    D_801CDB40 = 0;
    D_801CDB3C = 0;
}
