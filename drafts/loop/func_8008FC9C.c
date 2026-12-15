/* claude-sonnet-5-5, round 3 of 6: size differs: retail 784, built 732 (192 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int rsin(int a);
extern Unk800BCE60 *D_800BCE60;

int func_8008FC9C(void *ot, char *p, int a)
{
    unsigned *s2;
    unsigned char *s0;
    unsigned char *t;
    unsigned s4;
    unsigned col;
    int i;
    int v;

    if (a < 0) {
        return (int)p;
    }
    if (a > 0x1000) {
        a = 0x1000;
    }
    if (a < 0x800) {
        v = 0x1000 - (rsin(a >> 1) >> 1);
    } else {
        v = rsin(a >> 1) >> 1;
    }
    col = v;
    s4 = (*(int *)((char *)D_800BCE60 + 4) == 0) << 8;
    s0 = (unsigned char *)p + 0x1C;
    s2 = (unsigned *)(p + 0xC);
    *(unsigned *)p = ((unsigned)s2 & 0xFFFFFF) | 0x2000000;
    *(unsigned *)(p + 4) = 0xE6000001;
    *(unsigned *)(p + 8) = 0xE1000340;
    s2[0] = ((unsigned)s0 & 0xFFFFFF) | 0x3000000;
    s2[2] = 0;
    s2[3] = 0xF00140;
    if (a < 0x1000) {
        s2[1] = col;
    } else {
        s2[1] = 0x60000000;
    }
    t = s0;
    if (a & 0xFFF) {
        col = 0x1000 - rsin(a >> 1);
        t = s0 + 0xA0;
        for (i = 0; i < 4; i++) {
            *(unsigned *)s0 = (((unsigned)s0 + 0x28) & 0xFFFFFF) | 0x9000000;
            *(short *)(s0 + 0x16) = (i & 2) | 0x120 | (s4 >> 4);
            if (i & 2) {
                *(short *)(s0 + 0x18) = 0xA0;
                *(short *)(s0 + 0x8) = 0xA0;
                *(short *)(s0 + 0x20) = 0x140;
                *(short *)(s0 + 0x10) = 0x140;
            } else {
                *(short *)(s0 + 0x18) = 0;
                *(short *)(s0 + 0x8) = 0;
                *(short *)(s0 + 0x20) = 0xA0;
                *(short *)(s0 + 0x10) = 0xA0;
            }
            if (i & 1) {
                *(short *)(s0 + 0x12) = 0x78;
                *(short *)(s0 + 0xA) = 0x78;
                *(short *)(s0 + 0x22) = 0xF0;
                *(short *)(s0 + 0x1A) = 0xF0;
            } else {
                *(short *)(s0 + 0x12) = 0;
                *(short *)(s0 + 0xA) = 0;
                *(short *)(s0 + 0x22) = 0x78;
                *(short *)(s0 + 0x1A) = 0x78;
            }
            s0 += 0x28;
        }
        s0 = (unsigned char *)s2 + 0x10;
        *(unsigned *)(s0 + 0x7C) = col;
        *(unsigned *)(s0 + 0x54) = col;
        *(unsigned *)(s0 + 0x2C) = col;
        *(unsigned *)(s0 + 0x4) = col;
        *(short *)(s0 + 0xC) = 0x203;
        *(short *)(s0 + 0x14) = 0x3A1;
        *(short *)(s0 + 0x1C) = 0x7905;
        *(short *)(s0 + 0x24) = 0x79A1;
        *(short *)(s0 + 0x34) = 0x7705;
        *(short *)(s0 + 0x3C) = 0x77A1;
        *(short *)(s0 + 0x44) = -0x11FD;
        *(short *)(s0 + 0x4C) = -0x125F;
        *(short *)(s0 + 0x5C) = 0x31F;
        *(short *)(s0 + 0x64) = 0x2BD;
        *(short *)(s0 + 0x6C) = 0x791F;
        *(short *)(s0 + 0x74) = 0x79BB;
        *(short *)(s0 + 0x84) = 0x771F;
        *(short *)(s0 + 0x8C) = 0x77BB;
        *(short *)(s0 + 0x94) = -0x12E1;
        *(short *)(s0 + 0x9C) = -0x1143;
    }
    *(unsigned *)t = (((unsigned)t + 0xC) & 0xFFFFFF) | 0x2000000;
    *(unsigned *)(t + 4) = 0xE6000000;
    *(unsigned *)(t + 8) = 0xE1000220;
    *(unsigned *)ot = (*(unsigned *)ot & 0xFF000000) | ((unsigned)p & 0xFFFFFF);
    return 0;
}
