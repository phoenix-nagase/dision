/* claude-sonnet-5-5, round 2 of 5: 6 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

extern char *D_80112DB0;

void func_800ED7D4(void)
{
    char *base;
    unsigned short *s;
    unsigned short *r;
    unsigned short a3, a0, a2, t0;
    int off;

    base = D_80112DB0;
    s = *(unsigned short **)(base + 0x14);
    *(unsigned short **)(base + 0x14) = s + 8;
    off = (*(short *)s) * 0xA0 + 0x52C;
    r = (unsigned short *)(base + off);
    r[0] = 3;
    r[1] = s[1];
    a3 = r[8];
    a0 = r[10];
    a2 = r[11];
    r[2] = s[2];
    t0 = s[3];
    r[4] = a3;
    r[6] = a0;
    r[7] = a2;
    r[5] = r[9];
    r[3] = t0;
    r[8] = s[4];
    r[9] = s[5];
    r[10] = s[6];
    r[11] = s[7];
}
