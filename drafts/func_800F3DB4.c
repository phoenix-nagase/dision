#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
extern char *D_80112E00;
extern void func_800A8680(int, int);
void func_800F3DB4(unsigned int *arg)
{
    char *b;
    char *a1;
    char *c;
    unsigned int *q;
    unsigned int *v;
    int hi = 0x8000;
    c = D_800BCE60;
    b = D_80112E00;
    *(char **)(b + 0x5DC0) = b + *(int *)(c + 4) * 12000;
    *(char **)(b + hi + 0xCA4) = b + (*(int *)(c + 4) * 6000 + 0x5DC4);
    *(char **)(b + hi + 0x28C8) = b + (*(int *)(c + 4) * 3600 + 0x8CA8);
    q = (unsigned int *)(b + *(int *)(c + 4) * 4);
    q = (unsigned int *)((char *)q + hi);
    v = *(unsigned int **)((char *)q + 0x28D4);
    *(int *)(b + hi + 0x28DC) = (int)v;
    *(int *)(b + hi + 0x28E0) = (int)v;
    func_800A8680((int)v, 1);
    a1 = D_80112E00 + hi;
    q = *(unsigned int **)(a1 + 0x28DC);
    *q = (*q & 0xFF000000) | (*arg & 0xFFFFFF);
    *arg = (*arg & 0xFF000000) | (*(unsigned int *)(a1 + 0x28DC) & 0xFFFFFF);
}
