/* claude-sonnet-5-5, round 2 of 5: size differs: retail 564, built 572 (116 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BCF90;

void func_80081760(int *p, int *v)
{
    int s1, s2, s3, px, py, pz;
    int r, t;
    short *h;
    int *w;

    s1 = v[0];
    s2 = v[1];
    s3 = v[2];
    px = p[0] + s1;
    s1 = (-s1) >> 11;
    py = p[1] + s2;
    s2 = (-s2) >> 11;
    pz = p[2] + s3;
    s3 = (-s3) >> 11;

    h = (short *)func_8007FDB4((s32 *)(D_800BCF90 + 0x600), 3, 7);
    if (h) {
        w = (int *)h;
        r = rand();
        t = (r >> 8) | (r << 7);
        w[1] = px + ((r & 0xFF) - 0x80) * 512;
        h[8] = s1 - 0x80 + (t & 0xFF);
        h[9] = s2 - 0x100;
        w[2] = py + (((r >> 3) & 0xFF) - 0x80) * 512;
        w[3] = pz + (((r >> 6) & 0xFF) - 0x80) * 512;
        h[0xA] = s3 - 0x80 + ((t >> 7) & 0xFF);
        h[0xB] = 0x84;
        h[0xC] = 0x210;
        h[0] = 0;
        h[1] = (r & 0x1F) + 0x1E;
        h[0xD] = (t & 0x7F) + 0x78;
    }

    h = (short *)func_8007FDB4((s32 *)(D_800BCF90 + 0x1098), 10, 7);
    if (h) {
        w = (int *)h;
        r = rand();
        t = (r >> 8) | (r << 7);
        w[1] = px + ((r & 0xFF) - 0x80) * 512;
        h[8] = s1 - 0x40 + (t & 0x7F);
        h[9] = s2 - 0x100;
        w[2] = py + (((r >> 3) & 0xFF) - 0x80) * 512;
        w[3] = pz + (((r >> 6) & 0xFF) - 0x80) * 512;
        h[0xA] = s3 - 0x40 + ((t >> 7) & 0x7F);
        h[0xB] = 0x83;
        h[0xC] = 0x1604;
        h[0] = 0;
        h[1] = (r & 0xF) + 0x12;
        h[0xD] = (t & 0x3F) + 0x64;
    }
}
