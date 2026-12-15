/* z-ai/glm-5.3-flash, round 2 of 5: 6 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"

extern int D_800C6FD0[];
extern unsigned char D_800C70D0[];
extern int **D_800BCE5C;

void func_800458D0(void) {
    int i;
    int *p;
    int *q;
    unsigned char *c;

    for (i = 2; i < 0x40; i++) {
        p = D_800BCE5C[i];
        q = &D_800C6FD0[i + 2];
        if (!(*q & 4)) {
            c = &D_800C70D0[i];
            if (*c != 0) {
                *c = *c - 1;
                if ((*c & 0xFF) != 0)
                    continue;
            }
            *q = *q & ~4;
            *p = *p & ~0x4001;
        }
    }
}
