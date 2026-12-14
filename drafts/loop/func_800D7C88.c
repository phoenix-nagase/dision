/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 76, built 72 (19 word(s) differ word by word) */
#include "common.h"
#include "ovl1/structs.h"

extern char *D_800DDA58[];

void func_800D7C88(int arg)
{
    char *p;

    if ((short)arg == -1) {
        p = *D_800DDA58;
        p[0x40] = 0;
        p = *D_800DDA58;
        p[0x41] = 0;
    } else {
        p = *D_800DDA58;
        p[0x40] = 1;
        p = *D_800DDA58;
        p[0x41] = arg;
    }
}
