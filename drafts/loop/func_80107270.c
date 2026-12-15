/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 232, built 228 (56 word(s) differ word by word) */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern int D_80112BF4;

void func_80107270(void)
{
    volatile int *p = (volatile int *)&D_80112BF4;
    char *volatile *pp = (char *volatile *)&D_800BCE48;
    unsigned char *r;
    int v;

    if ((*p = *p - 1) == 0) {
        r = D_80112DDC;
        r[1] = r[1] + 1;
    }
    v = *p * 143;
    (*pp)[0x10] = v / 32;
    v = *p * 135;
    (*pp)[0x11] = v / 32;
    v = *p * 99;
    (*pp)[0x12] = v / 32;
    *(int *)(*pp) |= 8;
}
