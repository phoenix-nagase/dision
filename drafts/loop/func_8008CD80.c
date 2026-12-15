/* claude-sonnet-5-5, round 4 of 7: size differs: retail 380, built 428 (102 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int D_800B7104[];
extern int func_80086948();
extern int gte_rtps_sz(int xy, int z);
extern int gte_get_sz(void);
extern int gte_get_xy(void);
extern int gte_get_c1(void);
extern int gte_get_c2(void);
extern void gte_set_c(int a, int b, int c);

int func_8008CD80(char *p, int sh, int d)
{
    int x, y, z, sn, cs, a, b, zz, sz, t, r;
    int c1, c2;

    x = *(short *)(p + 0x20) << sh;
    z = *(short *)(p + 0x24) << sh;
    y = *(short *)(p + 0x22) << sh;
    sz = gte_rtps_sz((x & 0xFFFF) | (y << 16), z);
    t = *(int *)(p + 0x2C);
    zz = *(int *)(p + 0x28);
    t = D_800B7104[t & 0xFFF];
    zz = zz << sh;
    cs = t >> 16;
    sn = (t << 16) >> 16;
    a = (sn * zz) >> 12;
    b = (cs * zz) >> 12;
    r = d * zz;
    *(short *)(p + 0x38) = zz;
    sz = gte_get_sz();
    t = sz >> sh;
    if ((unsigned)(t - 0x1F) < 0x77D9) {
        r = r / sz;
        if (r >= 3) {
            *(int *)(p + 0x54) = gte_get_xy();
            *(int *)(p + 0x50) = t >> 3;
            *(short *)(p + 0x34) = a;
            *(short *)(p + 0x3C) = -a;
            *(short *)(p + 0x40) = b;
            *(short *)(p + 0x30) = b;
            *(short *)(p + 0x3E) = 0;
            *(short *)(p + 0x3A) = 0;
            *(short *)(p + 0x36) = 0;
            *(short *)(p + 0x32) = 0;
            c1 = gte_get_c1();
            c2 = gte_get_c2();
            func_80086948(p + 0x30);
            gte_set_c(c1, c2, sz);
            return r;
        }
    }
    return 0;
}
