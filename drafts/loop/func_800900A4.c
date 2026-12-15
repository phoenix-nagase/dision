/* z-ai/glm-5.3-flash, round 4 of 7: 26 word(s) differ */
#include "common.h"

extern char D_800BCE50[];

typedef struct { char d[20]; } S20;

void func_800900A4(void *a0)
{
    char *p = *(char **)D_800BCE50;

    *(S20 *)((char *)a0 + 8) = *(S20 *)(p + 0x7C);
    *(int *)((char *)a0 + 0x18) = *(int *)(p + 0x8C);
}
