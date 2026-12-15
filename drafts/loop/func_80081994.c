/* claude-sonnet-5-5, round 2 of 5: size differs: retail 564, built 568 (105 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BCF90;

void func_80081994(s32 *a, s32 *b)
{
    int s2, s3, s4, s5, s6, s7;
    int r;
    s16 *h;
    s32 *w;
    Unk800BCF90_33C0 *p;

    s2 = b[0];
    s3 = b[1];
    s5 = a[0] - s2;
    s2 = -s2 >> 7;
    s6 = a[1] - s3;
    s3 = -s3 >> 7;
    s4 = b[2];
    s7 = a[2] - s4;
    s4 = -s4 >> 7;
    r = rand();
    p = func_8007FDB4((s32 *)(D_800BCF90 + 0x1098), 10, 7);
    if (p != 0) {
        h = (s16 *)p;
        w = (s32 *)p;
        w[1] = s5 + (((r & 0xFF) - 0x80) << 8);
        w[2] = s6 + ((((r >> 3) & 0xFF) - 0x80) << 8);
        w[3] = s7 + ((((r >> 6) & 0xFF) - 0x80) << 8);
        h[1] = 0x1E + (r & 0xF);
        r = (r >> 8) | (r << 7);
        h[0] = 0;
        h[8] = s2 - 0x80 + (r & 0xFF);
        h[9] = s3 - 0xC0;
        h[10] = s4 - 0x80 + ((r >> 7) & 0xFF);
        h[11] = 0x86;
        h[12] = 0x1804;
        h[13] = (r & 0xFF) + 0xC8;
    }
    if (r & 1) {
        p = func_8007FDB4((s32 *)(D_800BCF90 + 0x600), 3, 7);
        if (p != 0) {
            h = (s16 *)p;
            w = (s32 *)p;
            r = rand();
            w[1] = s5 + (((r & 0xFF) - 0x80) << 8);
            w[2] = s6 + ((((r >> 3) & 0xFF) - 0x80) << 8);
            w[3] = s7 + ((((r >> 6) & 0xFF) - 0x80) << 8);
            h[1] = 0x32 + (r & 0x1F);
            r = (r >> 8) | (r << 7);
            h[0] = -1;
            h[8] = s2 - 0x40 + (r & 0x7F);
            h[9] = s3 - 0xC0;
            h[10] = s4 - 0x40 + ((r >> 7) & 0x7F);
            h[11] = 0x87;
            h[12] = 0x210;
            h[13] = (r & 0x7F) + 0xC8;
        }
    }
}
