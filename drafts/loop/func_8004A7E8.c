/* claude-sonnet-5-5, round 2 of 5: size differs: retail 596, built 584 (111 word(s) differ word by word) */
#include "common.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int func_80044034(int);

void func_8004A7E8(int a)
{
    u8 *s1;
    u8 *s0;
    u8 *a3;
    int t;
    int v;
    int c;
    int w;

    s0 = (u8 *)((int *)D_800BCE5C)[a];
    s1 = (u8 *)D_800BCEC0 + a * 184;
    a3 = *(u8 **)((u8 *)D_800BCEF8 + a * 64 + 0x14);
    switch (s1[0x64]) {
    case 0:
        s1[0x61] = 0;
        if (func_80044034(a) == 0) {
            s1[0x61] = 9;
            *(int *)(s0 + 0x28) = 0;
            *(int *)(s0 + 0x24) = 0;
            *(int *)(s0 + 0x20) = 0;
            *(u16 *)(s1 + 0x84) = *(u16 *)(s1 + 0x7C);
            s1[0x64] = 1;
        }
        break;
    case 1:
        if (*(s16 *)(s1 + 0x84) == 0)
            s1[0x64] = 2;
        break;
    case 2:
        v = *(int *)(s0 + 0x38);
        w = v;
        if (w < 0)
            w = -w;
        if (w > 0xA000)
            *(int *)(s0 + 0x38) = v >> 1;
        v = *(int *)(s0 + 0x40);
        w = v;
        if (w < 0)
            w = -w;
        if (w > 0xA000)
            *(int *)(s0 + 0x40) = v >> 1;
        c = *(s16 *)(a3 + 0x1A) * 2;
        t = *(s16 *)(s1 + 0x78);
        if (t < c)
            c = t;
        *(u16 *)(s0 + 0x18) += c;
        *(u16 *)(s1 + 0x78) -= c;
        if ((*(u16 *)(s1 + 0x78) << 16) == 0)
            s1[0x64] = 3;
        break;
    case 3:
        s1[0x61] = 10;
        v = *(s16 *)(s0 + 0x18);
        c = *(u16 *)(s0 + 0x18);
        if (v > 0) {
            w = *(s16 *)(s0 + 0x1C);
            if (w < 0)
                w = -w;
            if (w < 0x1000) {
                if (*(s16 *)(a3 + 0x1A) < v)
                    *(u16 *)(s0 + 0x18) = c - *(u16 *)(a3 + 0x1A);
                goto done;
            }
        }
        v = *(s16 *)(s0 + 0x18);
        c = *(u16 *)(s0 + 0x18);
        if (!(v < -0xFFF))
            *(u16 *)(s0 + 0x18) = c - *(u16 *)(a3 + 0x1A);
    done:
        if (*(int *)(s0 + 0x28) >= *(int *)(a3 + 0xC)) {
            if (*(s16 *)(s1 + 0x7A) == 0) {
                if (func_80044034(a) != 0)
                    break;
            }
            s1[0x64] = 4;
        }
        break;
    case 4:
        s1[0x63] = 0xFF;
        break;
    default:
        s1[0x64] = 0;
        break;
    }
}
