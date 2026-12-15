/* z-ai/glm-5.3-flash, round 5 of 7: 16 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern char D_8002362C[];

void func_80035578(void *a0, char *a1, int a2)
{
    if (a2 >= 0x1001)
        a2 = 0x1000;
    if (a2 < 0)
        a2 = 0;
    ((int *)a1)[1] = ((((a2 << 5) - a2) << 2) / 8192 << 8) | 0x62000000;
    ((short *)a1)[5] = 0xD8;
    ((short *)a1)[6] = 0x140;
    ((short *)a1)[4] = 0;
    ((short *)a1)[7] = 2;
    *(int *)a1 = *(int *)a0 | 0x3000000;
    a1 += 0x10;
    *(int *)a0 = ((unsigned)a1 << 8) >> 8;
    if (a2 < 0)
        a2 += 0x3F;
    func_8003563C(a0, a1, 0xE0, 0xD0, (a2 >> 7) << 8, D_8002362C);
}
