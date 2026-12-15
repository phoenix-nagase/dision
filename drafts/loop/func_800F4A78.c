/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 104, built 108 (26 word(s) differ word by word) */
#include "common.h"

extern int *D_80112E00;
extern int func_800ADEF8(void);
extern void func_800F46E4(int, int, int);

void func_800F4A78(int arg)
{
    int *p;

    p = *(int * volatile *)&D_80112E00; /* global re-read after the call: volatile access */
    p = (int *)((int)p + 0x8000);
    *(int *)((char *)p + 0x28D0) = func_800ADEF8();

    p = *(int * volatile *)&D_80112E00;
    p = (int *)((int)p + 0x8000);
    func_800F46E4(*(short *)((char *)p + 0x28E4),
                  *(short *)((char *)p + 0x28E6),
                  arg);
}
