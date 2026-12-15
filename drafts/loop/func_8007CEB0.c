/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 244, built 256 (62 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int * volatile D_800BD0B0;

void func_8007CEB0(void)
{
    int ptr;
    int p;
    int mask;
    int i;
    int a;
    int v;
    int *q;

    ptr = (int)D_800BD0B0;
    p = ptr + 0x12128;
    mask = *(int *)(ptr + 0x12124);
    for (i = 0; i < 0x20; i++) {
        if (mask & (1 << i)) {
            a = *(int *)(p + 4);
            while (a < *(int *)p) {
                q = (int *)(p + (a & 0x1F) * 4);
                q[2] = q[2] + 1;
                q[0x22] = q[0x22] - 1;
                a = a + 1;
            }
            v = *(int *)(p + 4);
            if (*(int *)(p + (v & 0x1F) * 4 + 0x88) >= 0) {
                *(int *)(p + 4) = v + 1;
            }
            if (*(int *)(p + 4) < *(int *)p) {
                mask = mask & ~(1 << i);
            }
        }
        i = i + 1;
        p = p + 0x508;
    }
    *(int *)((int)D_800BD0B0 + 0x12124) = mask;
}
