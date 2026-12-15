#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern void func_80100FDC(int, void *);

void func_80101570(void *arg)
{
    int i, a, s, c, off;

    *(int *)((char *)arg + 0xF0) = func_80027410(0xC);
    *(int *)((char *)arg + 0xF4) = func_80027410(0xC);
    *(int *)((char *)arg + 0xF8) = func_80027410(0x28);
    for (i = 0; i < 3; i++) {
        *(int *)(i * 4 + *(int *)((char *)arg + 0xF0)) = func_80027410(0x78);
        *(int *)(i * 4 + *(int *)((char *)arg + 0xF4)) = func_80027410(0xF0);
        func_80100FDC(i, arg);
    }
    a = -0x200;
    *(int *)*(int *)((char *)arg + 0xF8) = 0;
    *(int *)(*(int *)((char *)arg + 0xF8) + 4) = 0;
    for (i = 1; i < 5; i++) {
        s = func_800A61C8(a);
        c = func_800A60F8(a);
        *(int *)(i * 8 + *(int *)((char *)arg + 0xF8)) = ((s / 32) & 0xFFFF) | ((c / 32) << 16);
        *(int *)(i * 8 + *(int *)((char *)arg + 0xF8) + 4) = 0;
        a += 0x400;
    }
    *(int *)((char *)arg + 0xFC) = 0;
    *(int *)((char *)arg + 0x100) = 0x200;
}
