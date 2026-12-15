/* claude-sonnet-5-5, round 2 of 2: 31 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

void func_8003563C(unsigned *ot, unsigned *p, int x, int y, unsigned a4, unsigned char *s)
{
    int c;
    unsigned *q;

    c = *s++;
    while (c != 0) {
        c -= 0x20;
        if (c != 0) {
            q = p;
            q[1] = a4 | 0x76000000;
            q[3] = ((c & 0xF) * 8 + 0x80) | ((c >> 4) * 0x800 + 0x4700) | 0x7F980000;
            ((short *)q)[4] = x;
            ((short *)q)[5] = y;
            *p = *ot | 0x3000000;
            *ot = ((unsigned)p << 8) >> 8;
            p += 4;
            if (c == 0x2D || c == 0x37)
                x += 1;
            if (c == 0x3B || c == 0x3D)
                x -= 4;
            if ((unsigned)(c - 0x1A) < 2)
                x -= 5;
        }
        x += 8;
        c = *s++;
    }
    func_800346C0(ot, p, 0x36);
}
