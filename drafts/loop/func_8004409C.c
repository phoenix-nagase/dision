/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 236, built 260 (64 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern char *D_800BCE5C;
extern char *D_800BCEF8;
extern char *D_800BCEC0;

int func_8004409C(int i)
{
    short *p;
    short *c;
    short *q;
    int v;
    int lim;
    unsigned u;

    p = *(short **)(D_800BCE5C + i * 4);
    c = *(short **)(D_800BCEF8 + i * 64 + 0x14);
    q = (short *)(D_800BCEC0 + i * 184);
    q[0x42] = 0;
    q[0x41] = 0;
    q[0x40] = 0;

    v = p[0xE];
    u = *(unsigned short *)&p[0xE];
    if (v != 0) {
        v = -v;
        lim = c[0xC];
        if (lim < v)
            v = lim;
        lim = c[0xE];
        if (v < -lim)
            v = -lim;
        u = u + v;
        p[0xE] = u;
        return 1;
    }

    v = p[0xC];
    u = *(unsigned short *)&p[0xC];
    if (v == 0)
        return 0;
    v = -v;
    lim = c[0xD];
    if (lim < v)
        v = lim;
    lim = c[0xE];
    if (v < -lim)
        v = -lim;
    u = u + v;
    p[0xC] = u;
    return 1;
}
