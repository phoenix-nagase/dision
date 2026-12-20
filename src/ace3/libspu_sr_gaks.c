#include "common.h"
#include "psyq/libspu.h"
#include "sdk_internal.h"

extern volatile unsigned short *D_800B47C4;
extern unsigned int D_800B4750;

int SpuRGetAllKeysStatus(int start, int end, char *status)
{
    int i, envelope;

    if (start < 0)
        start = 0;
    if (start >= 24)
        return -3;
    if (end >= 24)
        end = 23;
    if (end < 0)
        return -3;
    if (end < start)
        return -3;
    end++;
    for (i = start; i < end; i++) {
        /* FAKE(expr): non-volatile envx view matches the retail load order. */
        envelope = ((SpuVoiceRegs *)D_800B47C4)[i].envx;
        if (D_800B4750 & (1 << i)) {
            if (envelope != 0)
                status[i] = 1;
            else
                status[i] = 3;
        } else {
            if (envelope != 0)
                status[i] = 2;
            else
                status[i] = 0;
        }
    }
    return 0;
}

void SpuGetAllKeysStatus(char *out)
{
    int n = 0x18;
    int i = 0;
    int one = 1;
    int three = 3;
    int two = 2;
    u8 *p = (u8 *)out;
    int test;
    int h;

    for (; i < n; i++, p++) {
        /* FAKE(expr): same non-volatile voice view as the range query. */
        h = ((SpuVoiceRegs *)D_800B47C4)[i].envx;
        test = D_800B4750 & (one << i);

        if (test) {
            if (h)
                *p = one;
            else
                *p = three;
        } else {
            if (h)
                *p = two;
            else
                *p = 0;
        }
    }
}
