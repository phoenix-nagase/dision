/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 104, built 112 (23 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern char D_800BCEFC[];
extern char D_800BCE4C[];

void func_80052060(int idx)
{
    char *p;
    char *q;

    p = *(char **)(D_800BCEFC + idx * 40 + 0x14);
    if (*(unsigned char *)p == 6) {
        q = *(char **)(D_800BCE4C + idx * 4);
        if (q[0x58] == 0) {
            func_80051F88(idx);
        }
    }
}
