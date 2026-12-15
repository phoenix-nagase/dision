/* claude-sonnet-5-5, round 2 of 2: size differs: retail 160, built 176 (44 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern short D_800B6DD4[];

int func_80083F40(int a0, int a1, int a2)
{
    int sum;
    int e;
    int t;
    int n;
    short x = a0;
    short y = a1;
    short z = a2;

    sum = x * x + y * y + z * z;

    if (sum <= 0)
        return 0;

    n = 0;
    t = sum;
    while (t > 0) {
        t <<= 1;
        n++;
    }
    e = n & 0xFE;
    if (e < 0x18)
        t = sum >> (0x18 - e);
    else
        t = sum << (e - 0x18);

    sum = D_800B6DD4[t - 0x40];
    return (sum << ((0x1F - e) >> 1)) >> 12;
}
