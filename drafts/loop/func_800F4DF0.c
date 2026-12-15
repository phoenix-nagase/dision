/* claude-sonnet-5-5, round 3 of 6: size differs: retail 552, built 560 (125 word(s) differ word by word) */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

extern unsigned char *D_80112E04;
extern unsigned char *D_80112E08;

unsigned char *func_800F4DF0(unsigned char *p)
{
    int i;
    int k = 2;
    int c = 0x80;
    int h = *(short *)(D_80112E04 + 2);
    unsigned char *t0 = D_80112E08 + (h / 4) * 2;
    int b0 = t0[0xC];
    int b1 = t0[0xD];
    unsigned char *q = p - 0x14;
    unsigned char *s;
    unsigned *ot;

    for (i = 0; i < 40; i++) {
        int n = *(short *)(D_80112E04 + 2) / 4 - i;
        unsigned char *t;
        if (n <= 0)
            goto next;
        t = D_80112E08;
        if (n < *(short *)(t + 8)) {
            unsigned char *a = t + n * 2;
            int x0 = a[0xC] - b0 + 0x53;
            int y0 = (b1 - a[0xD]) * 2 + 0xC0;
            unsigned char *b = t + (n - 1) * 2;
            int x1 = b[0xC] - b0 + 0x53;
            q += 0x14;
            q[3] = 4;
            q[7] = 0x52;
            q[4] = c;
            q[5] = c;
            q[6] = c;
            q[0xC] = 0x80 - k;
            q[0xD] = 0x80 - k;
            q[0xE] = 0x80 - k;
            *(short *)(q + 8) = x0;
            *(short *)(q + 0xA) = y0;
            *(short *)(q + 0x10) = x1;
            *(short *)(q + 0x12) = (b1 - b[0xD]) * 2 + 0xC0;
            ot = *(unsigned **)(D_80112DC4 + 2);
            *(unsigned *)q = (*(unsigned *)q & 0xFF000000) | (*ot & 0xFFFFFF);
            ot = *(unsigned **)(D_80112DC4 + 2);
            *ot = (*ot & 0xFF000000) | ((unsigned)p & 0xFFFFFF);
            p += 0x14;
        }
    next:
        k += 2;
        c -= 2;
    }
    s = p;
    p += 0xC;
    func_800AC7F8(s, 0, 0, 0x20, 0);
    ot = *(unsigned **)(D_80112DC4 + 2);
    *(unsigned *)s = (*(unsigned *)s & 0xFF000000) | (*ot & 0xFFFFFF);
    ot = *(unsigned **)(D_80112DC4 + 2);
    *ot = (*ot & 0xFF000000) | ((unsigned)s & 0xFFFFFF);
    return p;
}
