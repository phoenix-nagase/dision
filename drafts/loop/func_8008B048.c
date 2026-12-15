/* claude-sonnet-5-5, round 2 of 5: size differs: retail 304, built 264 (63 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern unsigned short D_800B7104[];
extern void (*D_800B4400[])(void *, void *);
extern char *D_800BCF90;

void func_8008B048(unsigned *a0)
{
    unsigned m = a0[0];
    char *s2;
    char *p;
    int i;
    unsigned short *src;
    unsigned short *dst;
    unsigned v;

    if (m == 0) return;
    s2 = (char *)0x1F80001C;
    src = D_800B7104;
    dst = (unsigned short *)s2;
    for (i = 0; i < 32; i++) {
        unsigned short t = *src;
        dst[0x12] = t;
        if (i < 9)
            *(unsigned short *)(s2 + 0x40 + i * 2 + 0x24) = t;
        src += 0x100;
        dst++;
    }
    if (*(unsigned *)(D_800BCF90 + 0x5C8) & 4)
        v = 0xE6000001;
    else
        v = 0xE6000000;
    *(unsigned *)(s2 + 0x78) = v;
    p = (char *)(a0 + 1);
    while (m) {
        if (m & 1) {
            unsigned idx = *(short *)(p + 0x14);
            if (idx < 3)
                D_800B4400[idx](p, s2);
        }
        m >>= 1;
        p += 0x18;
    }
}
