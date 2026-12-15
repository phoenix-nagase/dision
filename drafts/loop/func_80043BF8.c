/* claude-sonnet-5-5, round 2 of 5: size differs: retail 532, built 568 (87 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int *D_800BCFE0;
extern char *D_800BCFE4;
extern unsigned short D_800104AC[];
extern void func_80043EFC();

void func_80043BF8(Unk80063E4C *arg0)
{
    Unk800BCE4C *p = *D_800BCE5C;
    int s0 = p->f18.vz;
    int s1;
    int a;
    unsigned char *q;

    if (s0 >= 0x1C8) {
        func_80043EFC(2, 0x50, 0x78);
        func_80043EFC(3, 0xF0, 0x78);
    }
    if (s0 < -0x1C7) {
        func_80043EFC(3, 0x50, 0x78);
        func_80043EFC(2, 0xF0, 0x78);
    }
    s1 = 0x71C - (unsigned short)p->f18.vx;
    s0 = (short)s1;
    if (s0 >= 0xE4) {
        func_80043EFC(2, 0xA0, 0x3C);
    }
    if (s0 < -0xE3) {
        func_80043EFC(3, 0xA0, 0xB4);
    }
    a = (short)D_800104AC[(-s0) & 0x3FFF] >> 8;
    q = (unsigned char *)(D_800BCFE4 + (D_800BCFE0[3] << 4) + 0xC00);
    if ((unsigned short)(s1 + 0xE3) < 0x1C7) {
        q[4] = 0;
        q[5] = 0x80;
    } else {
        q[4] = 0x80;
        q[5] = 0;
    }
    q[6] = 0;
    *(short *)(q + 8) = 0x8C;
    *(short *)(q + 0xA) = a + 0x78;
    *(short *)(q + 0xC) = 0xB4;
    *(short *)(q + 0xE) = a + 0x78;
    q += 0x10;
    D_800BCFE0[3] = D_800BCFE0[3] + 1;
    q[4] = 0;
    q[5] = 0x40;
    q[6] = 0;
    *(short *)(q + 8) = 0x8C;
    *(short *)(q + 0xA) = 0x78;
    *(short *)(q + 0xC) = 0xB4;
    *(short *)(q + 0xE) = 0x78;
    D_800BCFE0[3] = D_800BCFE0[3] + 1;
    q += 0x10;
    q[4] = 0;
    q[5] = 0x20;
    q[6] = 0;
    *(short *)(q + 8) = 0x8C;
    *(short *)(q + 0xA) = 0x73;
    *(short *)(q + 0xC) = 0xB4;
    *(short *)(q + 0xE) = 0x73;
    D_800BCFE0[3] = D_800BCFE0[3] + 1;
    q += 0x10;
    q[4] = 0;
    q[5] = 0x20;
    q[6] = 0;
    *(short *)(q + 8) = 0x8C;
    *(short *)(q + 0xA) = 0x7D;
    *(short *)(q + 0xC) = 0xB4;
    *(short *)(q + 0xE) = 0x7D;
    D_800BCFE0[3] = D_800BCFE0[3] + 1;
}
