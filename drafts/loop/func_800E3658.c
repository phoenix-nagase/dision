/* z-ai/glm-5.3-flash, round 3 of 6: 11 word(s) differ */
#include "common.h"

extern void func_800ADEA8();
extern char D_80112DF0[];
extern char *D_800BCE60;

void func_800E3658(int arg)
{
    int *v1;

    if (arg == -1) {
        v1 = *(int **)D_80112DF0;
        *(short *)((char *)v1[0xBE] + 0x16) = 0;
        func_800ADEA8((char *)v1[0xBE] + 8, (char *)D_800BCE60 + 0x948);
    } else if (arg < 3) {
        v1 = *(int **)D_80112DF0;
        *(short *)((char *)v1[0xBB + arg] + 0x16) = 0;
        func_800ADEA8((char *)v1[0xBB + arg] + 8, (char *)D_800BCE60 + 0x948);
    }
}
