/* claude-sonnet-5-5, round 4 of 7: size differs: retail 504, built 412 (123 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void func_800830DC(void *, void *, int, int);

void func_800831D0(int *a0, SVECTOR *a1, int a2, int a3)
{
    int buf[16];
    int *v1 = buf + 4;
    int *v2 = buf + 8;
    int *out = buf + 12;
    int *r;
    int x, y, z;
    int *m = (int *)0x1F800000;

    func_80030778(a1, (MATRIX *)0x1F800000);
    x = a0[0];
    y = a0[1];
    z = a0[2];
    v1[0] = (m[0] << 12) + x;
    v1[1] = (m[1] << 12) + y;
    v1[2] = (m[2] << 12) + z;
    v2[0] = (m[3] << 12) + x;
    v2[1] = (m[4] << 12) + y;
    v2[2] = (m[5] << 12) + z;
    if (a3 == 1) {
        x += m[6] << 12;
        y += m[7] << 12;
        z += m[8] << 12;
    }
    r = out;
    if (func_8009A800((VECTOR *)v1, (VECTOR *)v2, (VECTOR *)out, 0x1F800000) > 0x7FFFFFFE) {
        r = v2;
    }
    if (*(int *)D_800BCE54 & 2) {
        func_800830DC(v1, r, a2, a3);
    }
    if (a3 == 1) {
        v1[0] = x;
        v1[1] = y;
        v1[2] = z;
    }
    func_80083054(v1, r, a2, a3);
}
