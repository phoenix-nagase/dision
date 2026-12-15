/* claude-sonnet-5-5, round 1 of 4: size differs: retail 468, built 476 (97 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BCF90;

void func_8008158C(s32 *a, s32 *b)
{
    s32 bx = b[0], by = b[1], bz = b[2];
    s32 x = a[0] + bx;
    s32 y = a[1] + by;
    s32 z = a[2] + bz;
    int r;
    char *p;
    char *q;

    r = rand();
    p = (char *)func_8007FDB4((s32 *)(D_800BCF90 + 0x600), 3, 7);
    if (p != 0) {
        *(s16 *)(p + 0) = -1;
        *(s16 *)(p + 2) = (r & 7) + 9;
        *(s32 *)(p + 4) = x + (((r & 0xFF) - 0x80) << 9);
        *(s32 *)(p + 8) = y + ((((r >> 3) & 0xFF) - 0x80) << 9);
        *(s32 *)(p + 0xC) = z + ((((r >> 6) & 0xFF) - 0x80) << 9);
        *(s16 *)(p + 0x18) = 0x100;
        *(s16 *)(p + 0x16) = 0;
        *(s16 *)(p + 0x1A) = (r & 0x3F) + 0x5A;
    }
    if (r & 1) {
        q = (char *)func_8007FDB4((s32 *)(D_800BCF90 + 0x1098), 10, 7);
        if (q != 0) {
            *(s16 *)(q + 0) = 0;
            *(s16 *)(q + 2) = (r & 7) + 0x10;
            *(s32 *)(q + 4) = x;
            *(s32 *)(q + 8) = y;
            *(s32 *)(q + 0xC) = z;
            r = rand();
            *(s16 *)(q + 0x10) = (bx >> 8) - 0x40 + (r & 0x7F);
            *(s16 *)(q + 0x12) = (by >> 8) - 0x40 + ((r >> 3) & 0x7F);
            *(s16 *)(q + 0x14) = (bz >> 8) - 0x40 + ((r >> 6) & 0x7F);
            if (r & 1) {
                *(s16 *)(q + 0x16) = 0x8D;
                *(s16 *)(q + 0x18) = 0x1504;
                *(s16 *)(q + 0x1A) = (r & 0x3F) + 0x96;
            } else {
                *(s16 *)(q + 0x16) = 0x18C;
                *(s16 *)(q + 0x18) = 0;
                *(s16 *)(q + 0x1A) = (r & 7) + 0x14;
            }
        }
    }
}
