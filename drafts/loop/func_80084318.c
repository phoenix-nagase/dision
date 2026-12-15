/* claude-sonnet-5-5, round 1 of 4: size differs: retail 348, built 312 (86 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int rand(void);

unsigned char *func_80084318(unsigned char *p, int clut, int xy, int wh)
{
    int x0 = (short)xy;
    int y0 = xy >> 16;
    int w0 = (short)wh;
    int h0 = wh >> 16;
    int col = 0x30;
    int y, w, x;
    int r;

    for (y = y0, h0 = h0; h0 > 0; h0 -= 0x30, y += 0x30) {
        x = x0;
        for (w = w0; w > 0; w -= 0x20, x += 0x20) {
            *(unsigned *)p = 0x04000000 | (((unsigned)p + 0x14) & 0xFFFFFF);
            *(int *)(p + 4) = col;
            *(short *)(p + 8) = x;
            *(short *)(p + 10) = y;
            r = rand();
            if (clut == 0x4696)
                r &= 0x7C7E;
            else
                r &= 0x7E7F;
            *(short *)(p + 12) = r;
            *(short *)(p + 14) = clut;
            *(short *)(p + 16) = (w < 0x20) ? w : 0x20;
            *(short *)(p + 18) = (h0 < 0x30) ? h0 : 0x30;
            p += 0x14;
        }
    }
    return p;
}
