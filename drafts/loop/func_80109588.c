/* z-ai/glm-5.3-flash, round 5 of 7: 16 word(s) differ */
#include "common.h"

typedef struct { char pad_[0x10]; void *f10; } T1;
typedef struct { char pad_[0xC]; u32 fC; } T3;
typedef struct { char pad_[8]; T3 *f8; } T2;
typedef struct { char pad_[0x128]; int f128; int f12C; } T4;
typedef struct { char pad_[1]; char f1; } T5;

extern T1 *D_800BCE54;
extern T2 *D_80112DC4;
extern T4 *D_800BCE60;
extern T5 *D_80112DDC;
extern void func_800A8680(void *, int);
extern void func_801085F8(int);
extern void func_80108874(int);

void func_80109588(void)
{
    u32 mask;
    u32 hi;
    T1 *p;
    T2 *q;
    u32 *tag;
    u32 c;
    T3 *r;
    u32 t;

    func_800A8680(D_800BCE54->f10, 0x40);
    mask = 0xFFFFFF;
    hi = 0xFF000000;
    p = D_800BCE54;
    q = D_80112DC4;
    tag = (u32 *)p->f10;
    c = q->f8->fC;
    *tag = (*tag & hi) | (c & mask);
    r = q->f8;
    t = ((u32)p->f10 + 0xFC) & mask;
    r->fC = (r->fC & hi) | t;
    if ((D_800BCE60->f12C & 0x20) && !(D_800BCE60->f128 & 0x5F)) {
        D_80112DDC->f1 = 6;
        return;
    }
    func_801085F8(1);
    func_80108874(0);
}
