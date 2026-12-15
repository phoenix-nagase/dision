/* z-ai/glm-5.3-flash, round 2 of 5: 5 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern int **D_800BCE5C;

void func_80038E58(void) {
    int i;
    int **p;

    i = 0;
    p = D_800BCE5C;
    for (; i < 0x40; i++) {
        **p &= 0xFFFEFFFF;
        p++;
    }
}
