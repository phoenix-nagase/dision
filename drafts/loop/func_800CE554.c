/* claude-sonnet-5-5, round 1 of 4: size differs: retail 692, built 644 (171 word(s) differ word by word) */
#include "common.h"
#include "ovl4/functions.h"

extern int *D_800D1544;
extern int D_800CD6D4[];

unsigned char *func_800CE554(unsigned int *ot, unsigned char *p, int x, int y, unsigned int col)
{
    unsigned char *base = (unsigned char *)D_800D1544;
    unsigned char *text = base + 4;
    int tbl[4];
    int ty, tx, c, i;
    unsigned char *q;

    for (ty = y; ty < y + 0x190; ty += 0x10) {
        for (tx = x; tx < x + 0x108; tx += 6) {
            c = *text++;
            if (c > 0x20) {
                c -= 0x20;
                *(unsigned int *)(p + 4) = col | 0x66000000;
                *(unsigned int *)(p + 0xC) = ((c & 0xF) << 3) | ((c >> 4) << 12) | 0x18580000;
                *(unsigned short *)(p + 8) = tx;
                *(unsigned short *)(p + 0xA) = ty;
                *(unsigned int *)(p + 0x10) = 0x100006;
                *(unsigned int *)p = *ot | 0x4000000;
                *ot = ((unsigned int)p << 8) >> 8;
                p += 0x14;
            }
        }
    }
    D_800D1544 = D_800D1544;
    ((unsigned char *)D_800D1544)[0x453]++;
    if (((unsigned char *)D_800D1544)[0x452]) {
        unsigned char *b = (unsigned char *)D_800D1544;
        for (i = 0; i < 4; i++)
            tbl[i] = D_800CD6D4[i];
        c = 0x20;
        if (b[0x452] == 1) {
            if (b[0x453] & 0x10)
                c = 0x20;
            else
                c = 0x7F;
        } else if (b[0x452] == 2) {
            c = tbl[(b[0x453] >> 3) & 3];
        }
        b = (unsigned char *)D_800D1544;
        c -= 0x20;
        ty = y + b[0x451] * 16;
        tx = x + b[0x450] * 6;
        if (c != 0) {
            *(unsigned int *)(p + 4) = col | 0x66000000;
            *(unsigned int *)(p + 0xC) = ((c & 0xF) << 3) | ((c >> 4) << 12) | 0x18580000;
            *(unsigned short *)(p + 8) = tx;
            *(unsigned short *)(p + 0xA) = ty;
            *(unsigned int *)(p + 0x10) = 0x100006;
            *(unsigned int *)p = *ot | 0x4000000;
            *ot = ((unsigned int)p << 8) >> 8;
            p += 0x14;
        }
    }
    q = p;
    q[3] = 1;
    *(unsigned int *)(q + 4) = 0xE1000006;
    *(unsigned int *)q = (*(unsigned int *)q & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((unsigned int)q & 0xFFFFFF);
    return q + 8;
}
