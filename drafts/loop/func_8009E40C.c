/* claude-sonnet-5-5, round 1 of 2: size differs: retail 36, built 28 (8 word(s) differ word by word) (retail has 4 byte(s) of padding a */
#include "common.h"

extern char D_800C7CB8[];

char *func_8009E40C(int a)
{
    char *p = D_800C7CB8;
    if (a & 0xF0) {
        p += 0xF0;
    }
    return p;
}
