/* claude-sonnet-5-5, round 3 of 6: 10 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_8007E6D8(Unk800BD0B8_818 *a, Unk800BD0B8_818 *b)
{
    int *src = (int *)a;
    int *dst = (int *)b;
    int w = src[0];

    if (~w & 0x4000) {
        dst[0] = w;
        return;
    } else {
        int t1 = src[1];
        int t2, t3, t4;
        dst[0] = w;
        dst[1] = t1;
        t2 = src[2];
        t3 = src[3];
        t4 = src[4];
        dst[2] = t2;
        dst[3] = t3;
        dst[4] = t4;
    }
}
