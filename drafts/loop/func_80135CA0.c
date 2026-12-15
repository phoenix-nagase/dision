/* deepseek/deepseek-v4.1-flash-1214, round 3 of 6: 17 word(s) differ */
#include "common.h"

int func_80135CA0(u8 *p)
{
    int i;
    int j;
    int k;
    int count;
    int limit;
    int offset;
    u8 *ptr;

    for (i = 0, offset = 0; i < p[0xE9]; i++) {
        ptr = *(u8 **)(p + 0x20);
        count = 0;
        for (j = 0; j < 6; j++) {
            if (*ptr++ == i) {
                count++;
            }
        }
        limit = (*(u8 **)(p + 0x4))[offset + 2];
        ptr = *(u8 **)(p + 0x20);
        if (limit == 0) {
            limit = 1;
        }
        for (k = 0; k < 6; k++) {
            if (*ptr++ == i) {
                if (count < limit) {
                    p[k + 0x5D] = 0xFF;
                    count--;
                } else {
                    p[k + 0x5D] = i;
                }
            }
        }
        offset += 5;
    }
    p[0x46] = 0xFE;
    return 0;
}
