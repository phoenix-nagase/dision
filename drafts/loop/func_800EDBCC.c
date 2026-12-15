/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 180, built 176 (44 word(s) differ word by word) */
#include "common.h"

typedef struct {
    unsigned char pad[0x10];
    int f10;
    void *f14;
} St_800EDBCC;

typedef struct {
    unsigned short f0;
    short f2;
} Sf_800EDBCC;

extern St_800EDBCC *D_80112DB0;
extern void (*D_8010B980[])(short);

void func_800EDBCC(void)
{
    St_800EDBCC **pp = &D_80112DB0;
    St_800EDBCC *p;
    Sf_800EDBCC *t;
    short a;
    unsigned short s;

    p = *pp;
    t = p->f14;
    a = t->f2;
    s = t->f0;
    for (;;)
    {
        if (p->f10 < a)
            break;
        (*D_8010B980[(short)s])(a);
        if (s == 0)
            break;
        p = *pp;
        t = p->f14;
        a = t->f2;
        s = t->f0;
    }
}
