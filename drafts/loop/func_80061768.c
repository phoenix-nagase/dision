/* claude-sonnet-5-5, round 3 of 6: size differs: retail 632, built 356 (153 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void func_80061C3C(void *);
extern void func_800619E0(void *);

void func_80061768(int *a0, int *a1, int *a2)
{
    int *s2 = a0;
    int *s3 = a1;
    char *s0 = (char *)a2;
    unsigned flags;

    while (flags = s2[2], (~flags & 0x200000) != 0) {
        int *s1 = (int *)s3[flags & 0x1FF];
        int t6 = (flags >> 16) & 0x1F;
        int *t3 = (int *)(s0 + 0x20);
        int t5;

        if (flags & 0x400000) {
            int v0 = *(int *)(s0 + 0xC);
            int v1 = *(int *)(s0 + 0x10);
            *(int *)(s0 + 0x10) = v0;
            *(int *)(s0 + 0xC) = v1;
        }
        t5 = t3[12];
        flags = flags ^ (flags & (flags << 16));
        if (flags & 0x8000000) {
            t3[0] = t5;
        }
        if (flags & 0x2000000) {
            t5 = *(int *)(*(int *)(s0 + 0xC) + t6 * 4 - 4);
            t3[0] = t5;
        }
        if (flags & 0x4000000) {
            t5 = *(int *)(*(int *)(s0 + 0xC) + t6 * 4);
            t3[4] = t5;
        }
        *(int *)(*(int *)(s0 + 0x10) + t6 * 4) = t3[12];
        *(int *)(s0 + 0x230) = s1[1] + 4;
        *(int *)(s0 + 8) = s1[4];
        func_80061C3C(s0);
        *(int *)(s0 + 8) = s1[3];
        func_800619E0(s0);
        s2 += 3;
    }
}
