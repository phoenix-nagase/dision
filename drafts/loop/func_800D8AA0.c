/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 80, built 72 (20 word(s) differ word by word) */
#include "common.h"
#include "ovl1/structs.h"

extern int *D_800DDA58;
int func_8002877C(int *buf, int a, int *b);
int func_800D8980(int *buf);

void func_800D8AA0(int a, int b, int c, int d)
{
    int buf[128];

    (void)&a;
    (void)&b;
    (void)&c;
    (void)&d;

    func_8002877C(buf, a, &b);
    *(D_800DDA58 + 4) = func_800D8980(buf);
}
