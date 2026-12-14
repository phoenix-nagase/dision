/* z-ai/glm-5.3-flash, round 5 of 7: 6 word(s) differ */
#include "common.h"
#include "ovl1/structs.h"

extern int func_800DA714(int a, int b, int c, int d, int e);
extern char *D_800DD9DC;

int func_800DA7A8(int a0)
{
    char *p;
    int t;

    p = *(char **)(D_800DD9DC + 0x20) + a0 * 12;
    t = *(unsigned short *)(p + 8);
    return func_800DA714(a0, 2, *(short *)(p + 4), *(short *)(p + 6), (short)-t);
}
