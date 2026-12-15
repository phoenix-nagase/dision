/* claude-sonnet-5-5, round 3 of 6: size differs: retail 792, built 784 (142 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char D_800104AC[];
extern void func_80081F94();
extern void func_800296B8();
extern void func_8008276C();
extern void func_800821EC();
extern void func_80029674();
extern void func_8002963C();

void func_80074560(int *o, int *s)
{
    int t;
    int h;
    unsigned u;
    int a;
    unsigned b;
    int v;

    switch (s[2]) {
    case 0:
        s[3] = 0;
        if (*(int *)((char *)D_800BCE60 + 0x24) & 4)
            s[2] = 1;
        else
            s[2] = 2;
        a = *(short *)((char *)s + 0x34);
        b = *(unsigned short *)((char *)s + 0x34);
        if (a == 0) {
            *(short *)((char *)s + 0x34) = b - 0x40 + (*(unsigned short *)((char *)D_800BCE60 + 0x24) & 0x7F);
        } else {
            if (a < 0) a = -a;
            if (a < 0x20)
                *(short *)((char *)s + 0x34) = b << 2;
        }
        func_80081F94(o + 2, o + 14);
        func_800296B8();
        func_8002DB4C(0x20);
        break;
    case 1:
        t = -0x1000;
        if ((s[4] & 0xF) == 0) {
            o[0xF] += (s[3] >> 5) * 669;
            t = -0x1000;
        }
        h = *(short *)((char *)o + 0x18);
        u = *(unsigned short *)((char *)o + 0x18);
        *(short *)((char *)o + 0x18) = u + (t - h) * 30 / 4096;
        v = *(short *)((char *)s + 0x34);
        v = v + v / 8;
        if (v > 0x200) v = 0x200;
        if (v < -0x200) v = -0x200;
        *(short *)((char *)s + 0x34) = v;
        *(unsigned short *)((char *)o + 0x1C) += v;
        break;
    case 2:
        t = -0x1000;
        if ((s[4] & 0xF) == 0) {
            o[0xF] += (s[3] >> 5) * 669;
            t = -0x1000;
        }
        h = *(short *)((char *)o + 0x18);
        u = *(unsigned short *)((char *)o + 0x18);
        *(short *)((char *)o + 0x18) = u + (t - h) * 15 / 4096;
        *(unsigned short *)((char *)o + 0x1C) +=
            ((short)*(unsigned short *)(D_800104AC + ((s[3] << 9) & 0x7E00))) >> 6;
        break;
    case 0x10:
        func_8008276C(o + 2, s[3]);
        o[0] &= 0xFFFEFFFF;
        break;
    }

    s[3] = s[3] + 1;
    if (s[2] & 3) {
        func_800821EC(o + 2, o + 14);
        func_80029674();
        if (s[4] & 0xF) {
            s[3] = 0;
            s[2] = 0x10;
            func_80081F94(o + 2, o + 14);
            func_8002963C();
            func_8002DB4C(0x22);
            o[14] = 0;
            o[15] = 0;
            o[16] = 0;
        }
    }
}
