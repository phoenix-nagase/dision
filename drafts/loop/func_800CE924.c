/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 192, built 184 (36 word(s) differ word by word) */
#include "common.h"

typedef struct {
    char pad0[0x28];
    int f28;
    char pad1[0x1C6 - 0x2C];
    short f1C6;
    char pad2[0x1D4 - 0x1C8];
    int f1D4;
    int f1D8;
    int f1DC;
} S_80112DC4;

extern char D_800BCE60[];
extern char *D_800BCE50;
extern char *D_80112DC4;
extern void *func_80027338(int);
extern void func_800ECDA8(int);
extern void func_80027538(int);

void func_800CE924(void)
{
    char *p;
    char *s0;
    S_80112DC4 *q;
    int a0;

    if (*(int *)(D_800BCE60 + 0x44) == 1)
        return;

    p = D_800BCE50;
    a0 = *(int *)(p + 0x60);
    q = (S_80112DC4 *)D_80112DC4;
    q->f28 = a0;
    s0 = func_80027338(a0);

    func_800ECDA8(*(int *)(s0 + 0xC));
    func_80027538(*(int *)(s0 + 0xC));

    q = (S_80112DC4 *)D_80112DC4;
    q->f1D4 = (int)func_80027338(*(int *)(s0 + 0x0));

    q = (S_80112DC4 *)D_80112DC4;
    q->f1D8 = (int)func_80027338(*(int *)(s0 + 0x4));

    q = (S_80112DC4 *)D_80112DC4;
    q->f1DC = (int)func_80027338(*(int *)(s0 + 0x8));

    q->f1C6 = 3;
}
