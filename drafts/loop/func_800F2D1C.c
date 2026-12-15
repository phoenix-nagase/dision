/* z-ai/glm-5.3-flash, round 7 of 7: 2 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern int func_8002CB58(int);
extern void func_8002DB4C(int);
extern char D_8010B400[];

void func_800F2D1C(void)
{
    short i;

    i = *(short *)((char *)D_80112DC4 + 0x124);
    if (func_8002CB58(*(short *)(D_8010B400 + i * 8 + 2)) == 1)
    {
        func_800DEDF0(0, 0);
        func_80027538(*(int *)((char *)D_80112DC4 + 0x28));
        func_8002DB4C(0x3C);
        *(char *)((char *)D_80112DC4 + 0x7D) = 2;
        *(short *)((char *)D_80112DC4 + 0x86) = 0;
    }
    else
    {
        *(unsigned short *)((char *)D_80112DC4 + 0x86) =
            *(unsigned short *)((char *)D_80112DC4 + 0x86) + 1;
    }
}
