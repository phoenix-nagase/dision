/* z-ai/glm-5.3-flash, round 4 of 7: 15 word(s) differ */
#include "common.h"

extern char D_800BCF90[];
extern short *func_8007FDB4();

void func_80083764(int *a)
{
    int x = a[0];
    int y = a[1] + 0xFFF10000;
    int z = a[2];
    short *p;
    int r;
    int h;
    int i = 0;
    int v = 0xDC;

    while (i < 2) {
        p = func_8007FDB4(D_800BCF90 + 0x1098, 10, 7);
        if (p == 0)
            break;
        r = rand();
        h = v + (r & 0x7F);
        v = v + 0x50;
        *(short *)(p + 1) = ((r & 3) + 0x1E) + i;
        i = i + 1;
        *(short *)(p + 0xB) = 0x18D;
        *(short *)(p + 0xC) = 0x1E00;
        *(short *)(p + 0) = 0;
        *(int *)(p + 2) = x;
        *(int *)(p + 4) = y;
        *(int *)(p + 6) = z;
        *(short *)(p + 8) = 0;
        *(short *)(p + 9) = 0;
        *(short *)(p + 0xA) = 0;
        *(short *)(p + 0xD) = h;
    }
}
