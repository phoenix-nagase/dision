/* claude-sonnet-5-5, round 2 of 5: size differs: retail 304, built 312 (77 word(s) differ word by word) */
#include "common.h"
#include "ace3/functions.h"

extern int **D_800BCE5C;
extern char *D_800BCEF8;
extern int *D_800C6ED0[];

void func_80045768(void)
{
    int i;
    int **p = (int **)((char *)D_800BCE5C + 8);
    char *q = D_800BCEF8 + 0x80;
    int **o = (int **)&D_800C6ED0[2];
    int *a;

    for (i = 2; i < 0x40; i++, p++, q += 0x40, o++) {
        a = *o;
        if ((~**p & 0xC000) != 0)
            continue;
        if (a == 0)
            continue;
        if (a[0] & 0x40) {
            short s = *(short *)((char *)a + 0x1E);
            if (s < 0x7FFF)
                *(short *)((char *)a + 0x1E) = s + 1;
        } else {
            *(short *)((char *)a + 0x1E) = 0;
        }
        if (a[0] & 0x8) {
            short s = *(short *)((char *)a + 0x1C);
            if (s < 0x7FFF)
                *(short *)((char *)a + 0x1C) = s + 1;
        } else {
            *(short *)((char *)a + 0x1C) = 0;
        }
        if (i < 0x20) {
            if (a[0] & 0x4) {
                short t = *(short *)((char *)a + 0x1A) + 1;
                *(short *)((char *)a + 0x1A) = t;
                if (!(t < *(short *)(*(char **)(q + 0x18) + 0xC)))
                    a[0] |= 0x2000000;
            } else {
                *(short *)((char *)a + 0x1A) = 0;
            }
        }
    }
}
