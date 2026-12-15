/* claude-sonnet-5-5, round 6 of 7: 83 word(s) differ */
#include "common.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern short D_800104AC[];

void func_8004AA3C(int a0)
{
    char **a1 = (char **)D_800BCE5C + a0;
    char *t2 = (char *)D_800BCEC0 + a0 * 0xB8;
    char *a3;
    int t1, t3, t0, v;

    a3 = *a1;
    t1 = 0x1C20;
    if (*(short *)((char *)D_800BCE60 + 0x38C) == 0x1A) {
        t1 = 0xA8C;
        t3 = 0x5000;
    } else {
        t3 = 0x4000;
    }
    *(unsigned char *)(t2 + 0x61) = 9;
    switch (*(unsigned char *)(t2 + 0x64)) {
    case 0:
        *(int *)(a3 + 8) = 0xFDBE0000;
        *(int *)(a3 + 0x10) = 0xF15CC000;
        *(short *)(a3 + 0x18) = 0;
        *(short *)(a3 + 0x1A) = 0;
        *(short *)(a3 + 0x1C) = 0x400;
        *(int *)(a3 + 0x38) = 0;
        *(int *)(a3 + 0x3C) = 0;
        *(int *)(a3 + 0x40) = 0;
        *(int *)(a3 + 0x20) = 0;
        *(int *)(a3 + 0x24) = 0;
        *(int *)(a3 + 0x28) = 0;
        *(int *)(a3 + 0xC) = 0xFF59A000 - t3 * t1;
        *(unsigned char *)(t2 + 0x64) = 1;
        break;
    case 1: {
        int ang = (*(short *)(t2 + 0x66) << 15) / t1;
        t0 = ang & 0x3FFF;
        *(int *)(a3 + 8) = 0xFDBE0000 - (D_800104AC[t0] << 11);
        *(int *)(a3 + 0x10) = 0xF35CC000 - (D_800104AC[t0 + 0x1000] << 11);
        v = *(short *)(t2 + 0x66);
        if (v == t1) {
            *(int *)(a3 + 0xC) = 0xFF59A000;
            *(unsigned char *)(t2 + 0x64) = 2;
        } else {
            *(int *)(a3 + 0xC) = 0xFF59A000 - t3 * (t1 - v);
        }
        *(short *)(a3 + 0x1A) = t0 - 0x1000;
        t0 = t1 - *(short *)(t2 + 0x66);
        if (t0 < *(short *)(a3 + 0x1C))
            *(short *)(a3 + 0x1C) = t0;
        break;
    }
    case 2: {
        int c;
        t0 = 0x130 - (*(short *)(t2 + 0x66) - t1);
        c = *(int *)(a3 + 0xC);
        *(int *)(a3 + 8) -= t0 << 9;
        if (c > (int)0xFFB9A000)
            *(int *)(a3 + 0xC) = 0xFFB9A000;
        else if (c < (int)0xFFB9A000)
            *(int *)(a3 + 0xC) = c + 0x8000;
        *(int *)(a3 + 0x10) = 0xF15CC000;
        if (t0 == 0)
            *(unsigned char *)(t2 + 0x64) = 3;
        break;
    }
    case 3:
        break;
    default:
        *(unsigned char *)(t2 + 0x64) = 0;
        break;
    }
}
