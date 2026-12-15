/* deepseek/deepseek-v4.1-flash-1214, round 4 of 7: 1 word(s) differ */
#include "common.h"

int func_8009DB10(u8 *arg0) {
    int i;
    int j;
    int count;
    int limit;
    int offset;
    int ff;
    int v;
    u8 *p;

    if (arg0[0xE9] == 0) {
        goto end;
    }
    i = 0;
    ff = 0xFF;
    offset = 0;
    for (;;) {
        p = *(u8 **)(arg0 + 0x20);
        count = 0;
        for (j = 5; j >= 0; j--) {
            if (*p++ == i) {
                count++;
            }
        }
        limit = *(u8 *)(offset + (int)*(u8 **)(arg0 + 4) + 2);
        p = *(u8 **)(arg0 + 0x20);
        if (limit == 0) {
            limit = 1;
        }
        for (j = 0; j < 6; j++) {
            if (*p++ == i) {
                if (count < limit) {
                    arg0[0x5D + j] = ff;
                    count--;
                } else {
                    arg0[0x5D + j] = i;
                }
            }
        }
        v = arg0[0xE9];
        i++;
        if (i < v) {
            offset += 5;
            continue;
        }
        break;
    }
end:
    arg0[0x46] = 0xFE;
    return 0;
}
