#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern int func_800ADD48(void);

void func_801009AC(void *arg)
{
    int i, j;
    int t;
    int *e;

    i = 0;
    j = 0;
    for (; i < 0x30; i++) {
        *(short *)(i * 2 + *(int *)((char *)arg + 0xDC)) = func_800ADD48() % 64;
        t = func_800A61C8(func_800ADD48() & 0xFFF);
        t = t * (func_800ADD48() % 1536);
        e = (int *)(j + *(int *)((char *)arg + 0xE0));
        if (t < 0)
            t += 0xFFF;
        *e = t >> 12;
        t = func_800A60F8(func_800ADD48() & 0xFFF);
        t = t * (func_800ADD48() % 1536);
        e = (int *)(j + *(int *)((char *)arg + 0xE0));
        if (t < 0)
            t += 0xFFF;
        e[1] = t >> 12;
        *(int *)(j + *(int *)((char *)arg + 0xE0) + 8) = func_800ADD48() % 1562;
        e = (int *)(j + *(int *)((char *)arg + 0xE0));
        if (*e < 0)
            *e -= 0x180;
        else
            *e += 0x180;
        e = (int *)(j + *(int *)((char *)arg + 0xE0));
        if (e[1] < 0)
            e[1] -= 0x180;
        else
            e[1] += 0x180;
        j += 0x10;
    }
}
