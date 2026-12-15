/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: size differs: retail 212, built 200 (39 word(s) differ word by word) */
#include "common.h"

extern unsigned short *D_800B47C4;
extern unsigned int D_800B4750;

int SpuRGetAllKeysStatus(int start, int end, u8 *status)
{
    int i;
    int key;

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
        key = D_800B47C4[i * 8 + 6];
        if (D_800B4750 & (1 << i)) {
            if (key != 0)
                status[i] = 1;
            else
                status[i] = 3;
        } else {
            if (key != 0)
                status[i] = 2;
            else
                status[i] = 0;
        }
    }
    return 0;
}
