/* claude-sonnet-5-5, round 5 of 7: size differs: retail 244, built 252 (63 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BD0B0;

void func_8007CEB0(void)
{
    int *p;
    int mask;
    int i;
    int a;
    int one = 1;

    p = (int *)(D_800BD0B0 + 0x12128);
    mask = *(int *)(D_800BD0B0 + 0x12124);
    for (i = 0; i < 0x20; i++, p += 0x142) {
        if (mask & (one << i)) {
            a = p[1];
            while (a < p[0]) {
                p[2 + (a & 0x1F)] = p[2 + (a & 0x1F)] + 1;
                p[0x22 + (a & 0x1F)] = p[0x22 + (a & 0x1F)] - 1;
                a = a + 1;
            }
            if (p[0x22 + (p[1] & 0x1F)] < 0) {
                p[1] = p[1] + 1;
            }
            if (!(p[1] < p[0])) {
                mask = mask & ~(one << i);
            }
        }
    }
    *(int *)(D_800BD0B0 + 0x12124) = mask;
}
