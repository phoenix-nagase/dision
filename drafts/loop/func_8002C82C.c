/* z-ai/glm-5.3-flash, round 1 of 4: 9 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

void func_8002C82C(int *p, int n, int seed, int arg)
{
    int *q;
    int i;
    int carry;
    int cnt;

    q = p;
    i = 0;
    carry = seed;
    cnt = n - 1;
    if (cnt > 0) {
        int lim = cnt;
        do {
            int old = *q;
            *q = carry;
            q++;
            carry = func_8002C7AC(old, carry, 0);
            i++;
        } while (i < lim);
    }
    *q = func_8002C7AC(*q, carry, arg);
}
