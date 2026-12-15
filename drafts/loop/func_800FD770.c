/* z-ai/glm-5.3-flash, round 4 of 7: 8 word(s) differ */
#include "common.h"

extern char *D_80112DC4;
extern char *D_80112E1C;
extern int func_800ED000(int, int, int, int, int);

int func_800FD770(int idx, int base)
{
    char *q;
    char *p;
    unsigned char t;
    int a;

    q = D_80112DC4;
    p = D_80112E1C + idx * 4 + base;
    t = *(unsigned char *)(p + 6);
    a = *(int *)(q + 0x1D4);
    return func_800ED000(*(int *)(a + t * 4),
                         0x3C0, 0x154, 0x180, 6);
}
