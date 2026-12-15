/* z-ai/glm-5.3-flash, round 4 of 7: 23 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int D_800BCE5C[];
extern char D_800C6630[];
extern char D_800B0964[];

void func_8002F70C(int a0, int a1)
{
    int *p;
    unsigned short v;
    char *q;

    p = (int *)D_800BCE5C[a1];
    v = *(unsigned short *)((char *)p + 0x48);
    q = D_800C6630 + a0 * 92;
    if (v < 0x30) {
        *(int *)(q + 4) = D_800B0964[v & 0x3F];
    }
}
