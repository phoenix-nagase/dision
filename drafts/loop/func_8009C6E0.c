/* claude-sonnet-5-5, round 1 of 2: 5 word(s) differ */
#include "common.h"

struct PadP {
    char pad[0x3C];
    char *p;
};
extern int (*D_800B469C)(struct PadP *);
extern int D_800B4704;
extern int _padSioRW(struct PadP *, int);

void func_8009C6E0(struct PadP *a)
{
    D_800B4704 = D_800B469C(a);
    *a->p = 0;
    _padSioRW(a, -2);
}
