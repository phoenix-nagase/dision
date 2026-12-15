/* z-ai/glm-5.3-flash, round 4 of 7: 4 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern unsigned char * volatile D_80112DF8;

void func_800E7498(void)
{
    volatile unsigned char *p;

    func_800DEDF0(1, 0xC01);
    func_800DECA8(1, 0xB);
    func_800DECA8(1, 0);
    func_800DECA8(1, 0xA);
    func_800DEE08(1, 1, 0, 0x14);
    *(volatile unsigned char *)(D_80112DF8 + 3) = 0;
    *(volatile unsigned char *)(D_80112DF8 + 8) = 1;
    /* the pointer at D_80112DC0 is re-read each time; it is not declared
       volatile itself, so go through a cast */
    *(volatile unsigned char *)(*(int *)D_80112DC0 + 0x5C + 8) = 0;
    *(volatile unsigned char *)(*(int *)D_80112DC0 + 0x5C + 0x1E) = 0;
    p = D_80112DF8;
    p[1] = p[1] + 1;
}
