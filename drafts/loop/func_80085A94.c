/* claude-sonnet-5-5, round 1 of 4: size differs: retail 504, built 508 (98 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct {
    int *ot;
    unsigned char *next;
    unsigned flag;
    int pad0;
    int f10;
    short s14;
    short s16;
    int f18;
    int f1c;
} Ctx83;

typedef struct {
    int w0;
    short s4;
    short s6;
} Arg83;

extern void func_8008591C(Ctx83 *c, unsigned char *p);

void func_80085A94(Ctx83 *c, Arg83 *a, int *vp)
{
    int v = *vp;
    unsigned char *p = c->next;
    int d = v >> 16;
    int s, t, u, w;
    unsigned fl;

    if (d == 0)
        d = 1;
    s = (short)v;
    t = s * 10 / d;
    w = a->w0;
    u = a->s6;
    c->f18 = 0;
    c->f1c = w;
    c->s16 = u;
    t = t + 6;
    c->s14 = u;
    if (u < 8)
        c->f10 = 0;
    func_8008591C(c, p);
    u = u < 17;
    p[0x15] = ((t >> 2) * 64) >> u;
    p[0xD] = ((t >> 2) * 64) >> u;
    p[0x1C] = ((t & 3) * 64) >> u;
    p[0xC] = ((t & 3) * 64) >> u;
    p[0x24] = (((t & 3) * 64 + 64) >> u) - 1;
    p[0x14] = (((t & 3) * 64 + 64) >> u) - 1;
    p[0x25] = (((t >> 2) * 64 + 64) >> u) - 1;
    p[0x1D] = (((t >> 2) * 64 + 64) >> u) - 1;
    fl = c->flag;
    *(unsigned *)(p + 4) = 0x2E838383;
    if (fl) {
        *(short *)(p + 0xE) = 0x4016;
        *(short *)(p + 0x16) = ((fl & 3) << 5) | 0x17;
    } else {
        *(short *)(p + 0xE) = 0x4056;
        *(short *)(p + 0x16) = 0x17;
    }
    if (!(fl & 1)) {
        *(unsigned *)(p + 0x28) = 0xE1000220;
        *(unsigned *)p = c->ot[a->s4] | 0x0A000000;
        c->ot[a->s4] = (unsigned)p & 0xFFFFFF;
        c->next = p + 0x2C;
    } else {
        *(unsigned *)p = c->ot[a->s4] | 0x09000000;
        c->ot[a->s4] = (unsigned)p & 0xFFFFFF;
        c->next = p + 0x28;
    }
}
