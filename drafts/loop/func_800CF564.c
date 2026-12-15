/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 220, built 236 (59 word(s) differ word by word) */
#include "common.h"

extern char *D_80112DD0;
extern char *D_80112DC4;
void func_800ED000(int, int, int, int, int);

void func_800CF564(int arg)
{
    char *p;
    int v;
    int rem;
    int i;
    int off;

    p = D_80112DD0;
    v = *(int *)(p + 0x254);
    if (arg < v / 4) {
        rem = 4;
    } else {
        rem = v % 4;
    }
    if (rem > 0) {
        off = 0x154;
        for (i = 0; i < rem; i++) {
            p = D_80112DD0;
            if (i + arg * 4 < *(int *)(p + 0x254)) {
                int idx;
                int t;

                idx = *(unsigned char *)(p + (i + arg * 4) + 0x204);
                t = *(int *)(*(int *)(D_80112DC4 + 0x1D4) + idx * 4);
                func_800ED000(t, 0x3C0, off, 0x180, 6);
            }
            off += 0x12;
        }
    }
}
