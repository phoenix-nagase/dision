#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
extern int *(*D_8010AEC4[])(int *, int, int);
extern void (**D_8010B060[])(void);
extern void func_800E08D4(int);
void func_800E22E4(int a, int b)
{
    int *p;
    int e;

    e = *(int *)((char *)D_80112DC4 + 8);
    p = (*(int ***)((int)D_80112DC4 + (b << 2) + 0x160))[a];
    if (b == 0) {
        func_800E08D4(a);
    }
    while (*p != -1) {
        p = D_8010AEC4[*p](p + 1, e, a * 12 + D_80112DC4[0x16C / 4 + b]);
    }
    D_8010B060[b][a]();
}
