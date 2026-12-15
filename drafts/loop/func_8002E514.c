/* claude-opus-5-5, round 2 of 2: size differs: retail 160, built 156 (39 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libspu.h"

extern Unk800C5A10 D_800C5A10[];

#define func_8002E514 func_8002E514_def

int func_8002E514(int a0, int a1)
{
    unsigned char *p;
    unsigned char *q;
    unsigned short t;

    if (a1 == 0xFF) {
        return;
    }
    p = (unsigned char *)&D_800C5830[a1];
    p[1] = 1;
    p[3] = 1;
    p[2] = 0x10;
    q = (unsigned char *)&D_800C5A10[a0];
    p[0] = a0;
    t = *(unsigned short *)(q + 4);
    *(unsigned short *)(p + 4) = t;
    *(unsigned short *)(p + 8) = t;
    t = *(unsigned short *)(q + 6);
    *(unsigned short *)(p + 6) = t;
    *(unsigned short *)(p + 0xA) = t;
    t = *(unsigned short *)(q + 8);
    p[0x10] = 0x80;
    p[0x11] = 0x80;
    *(unsigned short *)(p + 0x12) = 0;
    *(unsigned short *)(p + 0xC) = t;
    *(unsigned short *)(p + 0xE) = t;
    return a1;
}
