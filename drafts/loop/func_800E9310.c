/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 168, built 164 (34 word(s) differ word by word) */
#include "common.h"

extern void *D_80112DF8;
extern void *D_80112DC0;
extern int func_800E4DB0(char);
extern void func_800DEDF0(int, int);
extern void func_800E25D4(void);

void func_800E9310(void)
{
    unsigned char *p = *(unsigned char * volatile *)&D_80112DF8;
    int r = func_800E4DB0(p[4]);

    if (r == -1)
        return;

    if (r < 2)
    {
        p = *(unsigned char * volatile *)&D_80112DF8;
        p[1] = p[1] + 1;
        *(unsigned char *)(*(int *)((char *)D_80112DC0 + 0x5C) + 1) = 0x38;
        func_800DEDF0(1, 0xC01);
        func_800E25D4();
    }
    else
    {
        p = *(unsigned char * volatile *)&D_80112DF8;
        p[1] = p[1] + 2;
    }
}
