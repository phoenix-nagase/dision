/* claude-sonnet-5-5, round 1 of 4: 85 word(s) differ (2 of them relocations to the wrong address) */
#include "common.h"

typedef struct PadCtx {
    char pad0[0x14];
    int (*f14)();
    int (*f18)();
    char pad1[0x30 - 0x1C];
    unsigned char *out;
    unsigned char b34;
    unsigned char b35;
    unsigned char pad36;
    unsigned char b37;
    char pad2[0x3C - 0x38];
    unsigned char *in;
    char pad3[0x44 - 0x40];
    unsigned char b44;
    unsigned char pad45;
    unsigned char b46;
    unsigned char b47;
    unsigned char pad48;
    unsigned char b49;
    unsigned char b4a;
    char pad4[0x50 - 0x4B];
    unsigned char b50;
    char pad5[0xE8 - 0x51];
    unsigned char bE8;
} PadCtx;

extern void (*D_800B4688)(PadCtx *);
extern int _padRecvAtLoadInfo(PadCtx *);

void func_8009E574(PadCtx *p)
{
    unsigned char c;
    unsigned char prev;
    int i;
    int r;

    c = *p->in;
    if ((c & 0xF0) == 0) {
        p->out[0] = 0xFF;
        p->out[1] = 0;
        p->bE8 = 0;
        p->b35 = 0;
        D_800B4688(p);
        return;
    }
    c >>= 4;
    prev = p->bE8;
    p->bE8 = c;
    if (c == 0xF) {
        p->bE8 = prev;
    } else {
        p->out[0] = 0;
        p->out[1] = *p->in;
        p->b35 = p->b44;
        for (i = 2; i < p->b44; i++)
            p->out[i] = p->in[i];
    }
    if (p->in[1] == 0 && ((p->b46 == 1 && p->f14 == 0) || p->b50 != 0)) {
        goto chk;
    }
    if (p->in[1] != 0 || p->b50 == 0) {
        goto chk2;
    }
chk:
    if (p->bE8 == prev)
        goto next;
chk2:
    D_800B4688(p);
next:
    p->b4a = 0;
    if (p->b46 == 0xFF)
        return;
    if (p->b46 != 0 && p->b37 == 0)
        return;
    if ((unsigned char)(p->b46 - 2) < 0xFC && *p->in != 0xF3) {
        D_800B4688(p);
        return;
    }
    switch (p->b46) {
    case 0:
        p->b49 = 1;
        p->b46 = p->b46 + 1;
        return;
    case 1:
        p->b47 = 0;
        p->b46 = p->b46 + 1;
        return;
    case 0xFE:
        p->b46 = 0xFF;
        return;
    default:
        if (p->f18)
            r = p->f18(p);
        else
            r = _padRecvAtLoadInfo(p);
        p->b46 = p->b46 + r;
    }
}
