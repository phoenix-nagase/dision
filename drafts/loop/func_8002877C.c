/* z-ai/glm-5.3-flash, round 4 of 7: 8 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern int func_80028074(int, int, void *, int, int);

void func_8002877C(int a, int b, int c)
{
    int x;
    int r;

    r = func_80028074(b, c, &x, a, a);
    *(char *)(a + r) = 0;
}
