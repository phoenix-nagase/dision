/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 192, built 188 (42 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"

extern void *D_800DD9D0;
extern int func_800D6604(unsigned char a, int b);
extern int func_800DA9A8(int a, int b);
extern void func_800DA49C(int a);

void func_800D23CC(void)
{
    int r;

    r = func_800D6604(*(unsigned char *)((char *)D_800DD9D0 + 0x5A), 1);
    switch (r) {
    case -1:
        func_800DA9A8(1, 0xE);
        *(unsigned short *)((char *)D_800DD9D0 + 0x4E) += 2;
        func_800DA49C(6);
        break;
    case 2:
        func_800DA9A8(1, 8);
        *(unsigned short *)((char *)D_800DD9D0 + 0x4E) += 2;
        func_800DA49C(6);
        break;
    case 1:
        *(unsigned short *)((char *)D_800DD9D0 + 0x4E) += 1;
        break;
    }
}
