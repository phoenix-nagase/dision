/* z-ai/glm-5.3-flash, round 3 of 6: 53 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void *D_800BD0B0;

void func_8007BF30(void)
{
    int *base;
    int *cnt;
    int *p;
    u32 flags;
    u32 bit;
    int i;
    int j;
    int v;

    p = (int *)D_800BD0B0;
    flags = *(u32 *)p;
    bit = 1;
    base = p + 1;
    cnt = p + 2;
    for (i = 0; i < 0x20; i++) {
        if (flags & bit) {
            for (j = *cnt; j < *base; j++) {
                v = j & 0x1F;
                base[v + 2]++;
                base[v + 0x22]--;
            }
            v = *cnt;
            if (base[(v & 0x1F) + 0x22] >= 0) {
                *cnt = v + 1;
            }
            if (*cnt < *base) {
                flags &= ~bit;
            }
        }
        cnt += 0x242;
        base += 0x242;
    }
    *(u32 *)p = flags;
}
