/* claude-sonnet-5-5, round 4 of 7: 104 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
} Unk80033814Arg;

typedef struct {
    char pad0[4];
    s32 f4;
    s32 f8;
    char padC[8];
    s32 f14;
    char pad18[4];
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
} Unk80033814Src;

extern Unk80033814Src *D_800BD098;
extern s32 D_800BD0A0;
extern char *D_800BD094;
extern void *memset(void *, int, int);
extern void func_8003A0B4(void *);

void func_80033814(void)
{
    Unk80033814Arg a;
    Unk80033814Arg *ap;
    s32 buf[2];
    s32 *bp;
    Unk80033814Src *s;
    Unk800BCE4C **t;
    s32 *p;
    s32 v;
    s32 x;
    s32 y;
    u32 w;

    bp = buf;
    memset(bp, 0, 8);
    t = D_800BCE5C;
    s = D_800BD098;
    v = (t[0]->f4E << 12) / s->f14;
    p = (s32 *)D_800BCE54->f28;
    ap = &a;
    ap->f18 = v;
    if (v > 0x1000)
        ap->f18 = 0x1000;
    if (ap->f18 < 0)
        ap->f18 = 0;
    a.f0 = s->f24;
    x = s->f4;
    ap->f24 = x;
    y = s->f20;
    ap->f28 = y;
    if (x > 6)
        ap->f24 = 6;
    if (y > 6)
        ap->f28 = 6;
    ap->f1C = s->f1C;
    ap->f10 = (s32)p + 0xB4;
    ap->f34 = (s32)p;
    ap->f38 = D_800BD0A0;
    ap->f20 = s->f8;
    ap->f2C = s->f28;
    ap->f30 = s->f2C;
    w = *(u32 *)p;
    if (w & 0x100) {
        s32 *r;
        w &= 0x3F;
        r = (s32 *)t[w];
        ap->f4 = (s32)r + 8;
        ap->f8 = (s32)r + 0x18;
        if ((s32)w < 2) {
            char *q = D_800BD094;
            ap->fC = (s32)(q + 0x38);
            ap->f14 = *(s32 *)(q + 0x48);
        } else {
            ap->fC = (s32)bp;
            ap->f14 = *(s32 *)((char *)t[w] + 0x28);
        }
    } else {
        ap->f4 = (s32)p + 4;
        ap->f8 = (s32)p + 0x14;
        ap->fC = (s32)bp;
        ap->f14 = 0;
    }
    func_8003A0B4(ap);
}
