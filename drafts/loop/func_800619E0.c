/* claude-sonnet-5-5, round 3 of 6: size differs: retail 604, built 632 (153 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern u32 *func_8006258C(u32 *s, int *c);

void func_800619E0(int *c)
{
    u32 *ot = (u32 *)c[0];
    u32 *p = (u32 *)c[1];
    int *m = (int *)c[2];
    int n = m[0];
    int i;
    char *v = (char *)c + 0x20;
    u32 *f = (u32 *)(m + 1);
    u32 *s = (u32 *)((char *)c + 0x234);

    for (i = 0; i < n; i++, f += 9) {
        u32 idx = f[4];
        int *a = (int *)(v + ((idx & 0xFF) << 4));
        int *b = (int *)(v + (((idx >> 8) & 0xFF) << 4));
        int *d = (int *)(v + (((idx >> 16) & 0xFF) << 4));
        int *e = (int *)(v + ((idx >> 24) << 4));
        int z = b[1];
        int zz;
        int r;
        short ax = a[0], ay = a[0] >> 16;
        short bx = b[0], by = b[0] >> 16;
        short dx = d[0], dy = d[0] >> 16;
        zz = a[1];
        if (z < zz)
            z = zz;
        zz = e[1];
        if (zz < d[1])
            zz = d[1];
        if (zz < z)
            zz = z;
        r = (ax * (by - dy)) + (bx * (dy - ay)) + (dx * (ay - by));
        if (r != 0) {
            if ((unsigned)(zz - 0x79) < 0x777F) {
                int k = zz >> 3;
                if (k >= 0x38F) {
                    u32 *o = ot + k;
                    p[2] = a[0];
                    p[0] = *o | 0x09000000;
                    *o = (u32)p & 0xFFFFFF;
                    p[7] = f[7];
                    p[3] = f[5];
                    p[5] = f[6];
                    p[9] = f[7] >> 16;
                    p += 10;
                } else {
                    c[0x264 / 4] = k;
                    s[0] = f[0];
                    s[2] = f[2];
                    s[3] = f[3];
                    s[5] = f[5];
                    s[6] = f[6];
                    s[7] = f[7];
                    s[8] = s[9] = s[10] = s[11] =
                        (f[8] & 0xFFFFFF) | 0x3C000000;
                    c[1] = (int)p;
                    p = func_8006258C(s, c);
                }
            }
        }
    }
    c[1] = (int)p;
}
