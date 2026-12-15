/* claude-sonnet-5-5, round 1 of 2: size differs: retail 104, built 108 (18 word(s) differ word by word) */
#include "common.h"

extern int *D_800B46E4;
extern void (*D_800B46AC)(void);

int func_8009BA54(void)
{
    int *p = D_800B46E4;

    if (!(p[1] & 1)) return 0;
    if (!(p[0] & 1)) return 0;
    if (D_800B46AC) D_800B46AC();
    return 1;
}
