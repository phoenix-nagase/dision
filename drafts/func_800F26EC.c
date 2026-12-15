#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
extern short *D_80112DB0;
struct S_8010B400 { short pad0; short f; short pad4; unsigned char b6, b7; };
extern struct S_8010B400 D_8010B400[];
extern char D_8010B368[];
extern void func_800FEE68(int);
int func_800F26EC(void)
{
    char *p = (char *)D_80112DC4;
    char *c;
    *(short *)(*(char **)(p + 0x16C) + 0xBE) = 1;
    p[0x7E] = 0;
    *(short *)(p + 0x84) = 6;
    *(short *)(p + 0x86) = 0;
    *(int *)(p + 0xE0) = 0;
    if (*(int *)((char *)D_80112DB0 + 0xC) != 0 && D_8010B400[**(short **)((char *)D_80112DB0 + 0x189C)].b6 == 0xA) {
        *(int *)((char *)D_80112DC4 + 0x11C) = 1;
        c = D_800BCE60;
        c[0x95E]++;
        *(short *)(c + 0x954) = 2;
        D_800BCE60[0x3A8] = D_8010B368[**(short **)((char *)D_80112DB0 + 0x189C) - 8];
        func_800FEE68(**(short **)((char *)D_80112DB0 + 0x189C));
        return 0;
    }
    D_800BCE60[0x95E] = 0;
    c = D_800BCE60;
    *(int *)(c + 0x96C) &= -0x41;
    func_80027538((int)D_80112DB0);
    func_800DEDF0(0, 0x8000);
}
