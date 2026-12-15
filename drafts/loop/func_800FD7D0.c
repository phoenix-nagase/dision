/* claude-sonnet-5-5, round 1 of 4: size differs: retail 292, built 300 (67 word(s) differ word by word) */
#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern unsigned char *D_80112E1C;

int func_800FD7D0(int a0)
{
    int i;
    int n;
    int t;
    int q;
    int x;

    i = 0;
    do {
        *(unsigned char *)(*(int *)((char *)D_80112DC0 + 0x5C) + i + 0x35) = 0;
        i++;
    } while (i < 4);

    t = *(short *)(D_80112E1C + 0x42);
    q = t / 4;
    n = 4;
    if (a0 >= q) {
        n = (short)(t - q * 4);
    }

    x = 0x154;
    for (i = 0; i < n; i++) {
        func_800ED000(
            *(int *)(*(int *)((char *)D_80112DC4 + 0x1D4) + D_80112E1C[a0 * 4 + i + 6] * 4),
            0x3C0, x, 0x180, 6);
        *(unsigned char *)(*(int *)((char *)D_80112DC0 + 0x5C) + i + 0x35) = 2;
        x += 0x12;
    }
}
