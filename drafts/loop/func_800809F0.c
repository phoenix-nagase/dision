/* claude-sonnet-5-5, round 1 of 2: 14 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int func_80089E48(void *);
extern void func_800807A4(void *, void *, int, int);

void func_800809F0(void *a0, void *a1, void *a2, int a3)
{
    int *p;
    int w;
    int r;

    r = func_80089E48(a2);
    p = func_8007EEAC(0, a0, a1);
    *((u8 *)p + 2) = a3;
    w = p[4];
    w = (w & -0x1000) | (r & 0xFFF);
    w = w & 0xFF000FFF;
    w = w | (((r >> 16) & 0xFFF) << 12);
    p[4] = w;
    func_800807A4(a0, a1, r, w);
}
