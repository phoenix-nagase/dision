#include "common.h"
#include "psyq/libspu.h"

extern int spuEnvironment;
extern volatile int spuRequestMask;
extern volatile unsigned int spuPendingKeys;
extern unsigned int D_800B4750;
extern volatile unsigned short *D_800B47C4;
extern volatile unsigned short spuRequests[10];

/* Buffered writes cancel overlapping bits in the opposite request. */
void SpuSetKey(int on_off, unsigned int voice_bit)
{
    unsigned short v_lo;
    unsigned short v_hi;

    voice_bit &= 0xFFFFFF;
    v_lo = voice_bit;
    v_hi = voice_bit >> 16;
    switch (on_off) {
    case 1:
        if (spuEnvironment & 1) {
            spuRequests[0] = v_lo;
            spuRequests[1] = v_hi;
            spuRequestMask |= 1;
            spuPendingKeys |= voice_bit;
            if (spuRequests[2] & v_lo)
                spuRequests[2] &= ~v_lo;
            if (spuRequests[3] & v_hi)
                spuRequests[3] &= ~v_hi;
        } else {
            D_800B47C4[0xC4] = v_lo;
            D_800B47C4[0xC5] = v_hi;
            D_800B4750 |= voice_bit;
        }
        break;
    case 0:
        if (spuEnvironment & 1) {
            spuRequests[2] = v_lo;
            spuRequests[3] = v_hi;
            spuRequestMask |= 1;
            spuPendingKeys &= ~voice_bit;
            if (spuRequests[0] & v_lo)
                spuRequests[0] &= ~v_lo;
            if (spuRequests[1] & v_hi)
                spuRequests[1] &= ~v_hi;
        } else {
            D_800B47C4[0xC6] = v_lo;
            D_800B47C4[0xC7] = v_hi;
            D_800B4750 &= ~voice_bit;
        }
        break;
    }
}
