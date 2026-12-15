/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 196, built 204 (42 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern char D_80010430[];
extern char D_80010464[];
extern char *D_800BCBB4;
extern char D_800BCBA8[];

int func_8002BBE0(void *arg)
{
    unsigned char *p = arg;
    unsigned char *q = p;
    unsigned char n;
    int i;

    n = p[2];
    if (n == 0)
        return 0;
    i = 0;
    for (;;)
    {
        if (p[0] == 2)
        {
            p[0] = 0;
            p += *(int *)D_800BCBB4 * 4;
            i++;
            if (i < n)
                continue;
            return 0;
        }
        printf(D_80010430, i, q, q[0], q[1], q[2]);
        printf(D_80010464, *(int *)(D_800BCBB4 + 0x2C));
        CdControlB(9, 0, D_800BCBA8 + 0x28);
        StopCallback();
        return 1;
    }
}
