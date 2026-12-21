#include "common.h"
#include "psyq/libspu.h"

extern int spuEnvironment;
extern volatile int spuRequestMask;
extern volatile unsigned int spuPendingKeys;
extern unsigned int D_80194864;
extern volatile unsigned short *D_801948D8;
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
            D_801948D8[0xC4] = v_lo;
            D_801948D8[0xC5] = v_hi;
            D_80194864 |= voice_bit;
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
            D_801948D8[0xC6] = v_lo;
            D_801948D8[0xC7] = v_hi;
            D_80194864 &= ~voice_bit;
        }
        break;
    }
}
