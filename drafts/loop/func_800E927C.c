/* z-ai/glm-5.3-flash, round 2 of 5: 9 word(s) differ */
#include "common.h"

extern void *D_80112DF8;

void func_800E927C(void)
{
    unsigned char *p;
    int r;

    p = *(unsigned char * volatile *)&D_80112DF8;
    r = func_800E267C(p[4]);
    if (r == 5) {
        p = *(unsigned char * volatile *)&D_80112DF8;
        p[0] = 0xB;
        p = *(unsigned char * volatile *)&D_80112DF8;
        p[1] = 0;
    } else if (r == 2 || r == 6) {
        p = *(unsigned char * volatile *)&D_80112DF8;
        p[0] = 1;
        p = *(unsigned char * volatile *)&D_80112DF8;
        p[1] = 0;
    } else if (r != 0) {
        p = *(unsigned char * volatile *)&D_80112DF8;
        p[1] = p[1] + 1;
    }
}
