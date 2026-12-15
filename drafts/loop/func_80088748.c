/* claude-sonnet-5-5, round 1 of 4: size differs: retail 544, built 552 (97 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void func_8008775C();
extern void func_8008762C();
extern int D_800BCF90;

void func_80088748(int a, int *p)
{
    int i, s4, s3, s7, s1, r, v1, a0, a2, k;
    char *q;

    if (a == 0x50 && (*(int *)D_800BCE54 & 2)) {
        func_8002F460(0x18, p + 1, 1);
    }
    if ((unsigned)(a - 0x50) < 0x10) {
        k = a - 0x50;
        i = 0;
        s4 = k * 225 << 11;
        s1 = p[3];
        s3 = p[1] - s4;
        s7 = p[2] + 0x3E8000;
        for (; i < 4; i++) {
            q = (char *)func_8007FDB4((s32 *)(D_800BCF90 + 0x600), 3, 7);
            if (q == 0)
                break;
            r = rand();
            *(short *)(q + 0) = -1;
            *(short *)(q + 2) = (r & 0xF) + 0x14;
            *(int *)(q + 0xC) = s1 + (((r >> 6) & 0xFF) - 0x80 << 11);
            *(short *)(q + 0x18) = 0x130;
            *(int *)(q + 4) = s3 + (((r & 0xFF) - 0x80) << 11);
            *(int *)(q + 8) = s7;
            *(short *)(q + 0x16) = 0;
            *(short *)(q + 0x1A) = (r & 0xFF) + 0x140;
            if (i == 1)
                s3 += s4 << i;
            if (i & 1)
                s1 += 0x5DC000;
            else
                s1 += 0xFFA24000;
        }
    }
    if (a < 0x50) {
        r = rand();
        v1 = p[2] + a * 3 * 0x4000;
        a0 = p[1];
        a2 = p[3];
        if (r & 1)
            a2 += 0xFFA24000;
        a0 += ((r & 0xFFF) - 0x800) << 11;
        if (r & 2) {
            func_8008775C(a0, v1);
        } else if (a & 3) {
            func_8008762C(a0, v1);
        } else {
            func_800873E0(a0, v1 + r, a2);
        }
    }
}
