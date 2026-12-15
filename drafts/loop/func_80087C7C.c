/* claude-sonnet-5-5, round 1 of 4: size differs: retail 612, built 620 (143 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int D_800BCF90;

void func_80087C7C(int x, int y, int z) {
    int i;
    int s2;
    int y1;
    int y2;
    int r;
    s16 *p;

    s2 = -0x180;
    y1 = y;
    for (i = 0; i < 3; i++) {
        p = (s16 *)func_8007FDB4((s32 *)(D_800BCF90 + 0x600), 3, 7);
        if (p == 0) return;
        r = rand();
        p[0] = -1;
        p[1] = i + 0x2A;
        *(s32 *)(p + 2) = x + (((r & 0xFF) - 0x80) << 13);
        *(s32 *)(p + 4) = y1 + ((((r >> 3) & 0xFF) - 0x80) << 13);
        *(s32 *)(p + 6) = z + ((((r >> 6) & 0xFF) - 0x80) << 13);
        r = rand();
        p[8] = (r & 0xFF) - 0x80;
        p[9] = (s2 - 0x80) + ((r >> 3) & 0xFF);
        p[10] = ((r >> 6) & 0xFF) - 0x80;
        p[11] = 0x86;
        p[12] = 0x210;
        p[13] = (r & 0xFF) + 0x384;
        s2 -= 0x64;
        y1 -= 0x100000;
    }
    s2 = -0x154;
    y2 = y + 0x1F4000;
    for (i = 0; i < 9; i++) {
        p = (s16 *)func_8007FDB4((s32 *)(D_800BCF90 + 0x600), 3, 7);
        if (p == 0) return;
        r = rand();
        p[0] = -1;
        p[1] = i * 2 + (r & 7) + 0x18;
        *(s32 *)(p + 2) = x + (((r & 0xFF) - 0x80) << 14);
        *(s32 *)(p + 4) = y2 + ((((r >> 3) & 0xFF) - 0x80) << 14);
        *(s32 *)(p + 6) = z + ((((r >> 6) & 0xFF) - 0x80) << 14);
        r = rand();
        p[9] = s2;
        s2 = s2 - 0x62 - (r & 7);
        y2 -= 0x50000;
        p[8] = ((r & 0xFF) - 0x80) * 2;
        p[10] = (((r >> 7) & 0xFF) - 0x80) * 2;
        p[11] = 0x85;
        p[12] = 0x100;
        p[13] = i * 128 + (((r >> 2) & 0x7F) + 0x1F0);
    }
}
