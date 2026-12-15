/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 56, built 52 (13 word(s) differ word by word) */
#include "common.h"

extern char D_8010B1B8[];
extern char *D_80112DF0;

int func_800E435C(unsigned char c)
{
    char *p = *(char **)&D_80112DF0;
    char *q = *(char **)(p + 0x2FC);
    unsigned char b = *(unsigned char *)(q + 0x112);
    return *(int *)(D_8010B1B8 + (b << 2));
}
