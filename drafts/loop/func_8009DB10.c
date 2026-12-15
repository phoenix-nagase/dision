/* claude-sonnet-5-5, round 1 of 2: 6 word(s) differ */
#include "common.h"

int func_8009DB10(unsigned char *a0)
{
    int i, j, cnt, lim;
    unsigned char *p;
    unsigned char *o;
    unsigned char *tbl;

    for (i = 0; i < a0[0xE9]; i++) {
        cnt = 0;
        p = *(unsigned char **)(a0 + 0x20);
        j = 5;
        do {
            if (*p++ == i) cnt++;
            j--;
        } while (j >= 0);
        tbl = *(unsigned char **)(a0 + 4);
        lim = tbl[i * 5 + 2];
        p = *(unsigned char **)(a0 + 0x20);
        if (lim == 0) lim = 1;
        o = a0;
        for (j = 0; j < 6; j++, o++) {
            if (*p++ == i) {
                if (cnt < lim) {
                    o[0x5D] = 0xFF;
                    cnt--;
                } else {
                    o[0x5D] = i;
                }
            }
        }
    }
    a0[0x46] = 0xFE;
    return 0;
}
