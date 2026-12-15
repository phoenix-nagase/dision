/* claude-sonnet-5-5, round 5 of 7: size differs: retail 412, built 472 (117 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_8006305C(int *c)
{
    int *m = (int *)c[2];
    int *p = (int *)c[1];
    int n = m[0];
    int i;
    int *src = m + 8;

    for (i = 0; i < n; i++, src += 8) {
        unsigned w = src[-6];
        unsigned a = w & 0xFF;
        unsigned b = (w >> 8) & 0xFF;
        unsigned e = w >> 16;
        int z;
        int s;
        int *slot;
        gte_ldsxy3(c[4 + a], c[4 + b], c[4 + e]);
        gte_nclip();
        gte_stopz(&z);
        if (z > 0) {
            gte_ldsz3(((short *)((char *)c + 0x2A4))[a],
                      ((short *)((char *)c + 0x2A4))[e],
                      ((short *)((char *)c + 0x2A4))[b]);
            gte_avsz3();
            gte_stotz(&s);
            z = (s >> (c[3] + 10)) + 4 - *(short *)((char *)c + 0x3F6);
            if ((unsigned)(z + 0x4B) < 0x98) {
                slot = (int *)(c[0xFE] + ((z >> 2) << 2));
                *p = *slot | 0x09000000;
                *slot = (int)p & 0xFFFFFF;
                gte_stsxy3_gt3(p);
                gte_ldrgb(&src[-5]);
                gte_ldrgb3(&src[-5], &src[-4], &src[-3]);
                gte_dpct();
                p[3] = src[-2];
                p[6] = src[-1];
                p[9] = src[0];
                p += 10;
            }
        }
    }
    c[1] = (int)p;
}
