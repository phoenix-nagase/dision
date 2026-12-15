/* z-ai/glm-5.3-flash, round 4 of 7: 6 word(s) differ */
#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern unsigned char *D_80112E1C;
extern int func_800ED000(int, int, int, int, int);

void func_800FD8F4(int arg)
{
    unsigned char *p;
    int *q;
    int r;

    p = D_80112E1C;
    q = D_80112DC4;
    r = p[arg + p[5] * 4 + 6];
    func_800ED000(((int *)q[0x77])[r], 0x3C0, 0x100, 0x300, 1);
}
