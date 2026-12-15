/* deepseek/deepseek-v4.1-flash-1214, round 6 of 7: 12 word(s) differ */
#include "common.h"

extern u8 *volatile D_800B47C4;
extern volatile int D_800B4750;

void SpuGetAllKeysStatus(char *status)
{
    int n = 24;
    int i;
    int mask;
    int key;

    for (i = 0; i < n; i++) {
        key = *(u16 *)((i << 4) + D_800B47C4 + 0xC);
        mask = 1 << i;
        if (D_800B4750 & mask) {
            if (key)
                status[i] = 1;
            else
                status[i] = 3;
        } else {
            if (key)
                status[i] = 2;
            else
                status[i] = 0;
        }
    }
}
