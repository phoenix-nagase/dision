/* z-ai/glm-5.3-flash, round 2 of 5: 4 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern char D_80010094[];

int func_80027478(unsigned int size)
{
    volatile int *p;
    unsigned int words;
    unsigned int sum;

    words = (size + 3) >> 2;
    p = (volatile int *)D_800BCE60;
    sum = p[7] + words * 4;
    if (0x801FB700 < sum) {
        printf(D_80010094, sum + 0x7FE04900, words * 4);
        return 0;
    }
    return p[7];
}
