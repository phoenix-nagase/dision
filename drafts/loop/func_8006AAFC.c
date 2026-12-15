/* z-ai/glm-5.3-flash, round 3 of 6: 19 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int *D_800BCE5C;
extern void func_80068454(int, int, unsigned short);

void func_8006AAFC(void *arg)
{
    char *p = arg;
    int a1;
    int q;

    if (*(int *)(p + 0x00) & 1)
        return;

    a1 = *(int *)(D_800BCE5C[*(int *)(p + 0x70) & 0x3F]);
    if ((a1 & 0x4200) != 0x4200)
        return;

    if (a1 & (*(int *)(p + 0x6C) & 0x1C0))
        return;

    q = *(int *)(p + 0x9C) / *(int *)(p + 0xA0);
    func_80068454(q, a1, *(unsigned short *)(p + 0x1A));
}
