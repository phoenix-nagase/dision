/* claude-sonnet-5-5, round 1 of 4: size differs: retail 744, built 764 (171 word(s) differ word by word) */
#include "common.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern u8 *D_800BCEB4;

void func_80048758(s32 a0)
{
    u8 *base = (u8 *)D_800BCE60;
    u8 *a3 = base + 0x3B8;
    u8 *a2 = (u8 *)((s32 *)D_800BCE5C)[a0];
    u8 *a1 = base + 0x748 + a3[0xA] * 8;
    int v;
    int t;

    a1[0] = a2[0x48];
    if ((~D_800C6FD0[a0] & 0x800) != 0)
        return;
    if (*(s16 *)(a2 + 0x48) == 0x2D) {
        int k;
        D_800BCEB4[0x3C]++;
        k = *(s16 *)(base + 0x38C);
        if (D_800BCEB4[0x3C] < 4)
            return;
        if (k != 0x11 && k != 0x1F && k != 0x26 && k != 0x2E && k != 0x34)
            return;
    }
    if ((~*(s32 *)a2 & 0x80) == 0) {
        t = a1[0];
        if (t == 0x30)
            v = 0x72;
        else if (t == 0x31)
            v = 0x73;
        else if (t < 0x31)
            goto skip;
        else if (D_800C6FD0[a0] & 0x400)
            v = 0x70;
        else
            v = 0x71;
        a1[0] = v;
    }
skip:
    if (*(s16 *)(*(u8 **)&D_800BCE60 + 0x38C) == 0x21 && *(s16 *)(a2 + 0x48) == 0x1B)
        goto l980;
    if (D_800C6FD0[a0] & 0x100) {
        if ((*(s32 *)(a2 + 0x50) & 0x3F) == 0) {
            a1[1] = 4;
            goto l954;
        }
        goto l984;
    }
    if (*(s32 *)a2 & 0x100) {
        a1[1] = 3;
        if ((*(s32 *)(a2 + 0x50) & 0x3F) == 0)
            D_800BCEB4[0xB]++;
        goto l9a0;
    }
    if ((*(s32 *)(a2 + 0x50) & 0x3F) == 0) {
        a1[1] = 0;
l954:
        D_800BCEB4[0x2E]++;
        goto l9a0;
    }
    if (*(s32 *)a2 & 0x40) {
        a1[1] = 2;
        goto l9a0;
    }
l980:
l984:
    a1[1] = 1;
    D_800BCEB4[0x2D]++;
l9a0:
    a1[6] = a0;
    t = ((*(s32 *)(a2 + 8) >> 12) + 0x40000) >> 11;
    if (t < 0)
        t = 0;
    if (t >= 0x100)
        t = 0xFF;
    a1[4] = t;
    t = ((*(s32 *)(a2 + 0x10) >> 12) + 0x40000) >> 11;
    if (t < 0)
        t = 0;
    if (t >= 0x100)
        t = 0xFF;
    a1[5] = t;
    *(u16 *)(a1 + 2) = *(u16 *)(a3 + 2) / 60;
    a3[0xA]++;
}
