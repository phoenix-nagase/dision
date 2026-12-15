/* claude-sonnet-5-5, round 2 of 5: size differs: retail 784, built 788 (87 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void func_8003B7B0(int a, int b, int c, int d, void *e, int f);

#define ADD(p) \
    *(u32 *)(p) = (*(u32 *)(p) & 0xFF000000) | (*(u32 *)arg1 & 0xFFFFFF); \
    *(u32 *)arg1 = (*(u32 *)arg1 & 0xFF000000) | ((u32)(p) & 0xFFFFFF)

void func_8005D998(s32 *arg0, u_long *arg1, void *arg2)
{
    u8 *base = (u8 *)arg2;
    u8 *p = (u8 *)arg2;
    int i = 0;
    int t;
    int v;

    p[4] = ((u8 *)arg0)[0x20];
    p[5] = ((u8 *)arg0)[0x21];
    p[6] = ((u8 *)arg0)[0x22];
    ADD(p);
    p += 0x14;
    t = arg0[5] - arg0[4];
    if (arg0[5] > 0) {
        do {
            if (i < arg0[6] || i < t) {
                p[4] = ((u8 *)arg0)[0x20] >> 2;
                p[5] = ((u8 *)arg0)[0x21] >> 2;
                p[6] = ((u8 *)arg0)[0x22] >> 2;
            } else {
                p[4] = ((u8 *)arg0)[0x20];
                p[5] = ((u8 *)arg0)[0x21];
                p[6] = ((u8 *)arg0)[0x22];
            }
            i++;
            ADD(p);
            p += 0x14;
        } while (i < arg0[5]);
    }
    if (arg0[4] >= 100) {
        p = base + 0x8C;
        func_8003B7B0(1, 0xED, 0xC8, 1, p, *(s16 *)((u8 *)arg0 + 0x24));
        ADD(p);
    }
    if (arg0[4] >= 10) {
        p = base + 0xA0;
        v = arg0[4] / 10;
        func_8003B7B0(v - v / 10 * 10, 0xF3, 0xC8, 1, p, *(s16 *)((u8 *)arg0 + 0x24));
        ADD(p);
    }
    p = base + 0xB4;
    v = arg0[4];
    func_8003B7B0(v - v / 10 * 10, 0xFB, 0xC8, 1, p, *(s16 *)((u8 *)arg0 + 0x24));
    ADD(p);
}
