/* z-ai/glm-5.3-flash, round 1 of 4: 8 word(s) differ */
#include "common.h"

extern void *func_8007ED9C(int, void *, void *);
extern void *func_80082A3C(void *, void *);

void func_80082B54(void *a0, void *a1, char a2)
{
    void *p;

    func_8007ED9C(7, a0, a1);
    p = func_80082A3C(a0, a1);
    *(char *)((char *)p + 2) = a2;
}
