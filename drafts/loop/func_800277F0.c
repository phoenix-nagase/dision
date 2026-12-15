/* z-ai/glm-5.3-flash, round 7 of 7: 2 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern char D_80010124[];
extern int func_80027608();

struct S16 { char d[16]; };

int func_800277F0(int a0, int a1, int value, int n)
{
    struct S16 digits;
    int pad[2];
    char buf[8];
    char *p;
    int t;
    int i;

    digits = *(struct S16 *)D_80010124;
    t = value;
    if (n >= 10)
        return -1;
    p = buf;
    *p = 0;
    if (n > 0) {
        i = 0;
        do {
            *--p = digits.d[t & 0xF];
            t >>= 4;
            i++;
        } while (i < n);
    }
    return func_80027608(a0, a1, p, n);
}
