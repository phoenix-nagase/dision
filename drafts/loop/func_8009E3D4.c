/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 8 word(s) differ */
#include "common.h"

extern char D_800C7CB8[];

int func_8009E3D4(char *p)
{
    int i;
    int ret;
    char *q;

    i = 0;
    ret = 0x10;
    q = D_800C7CB8;

    do {
        if (p == q)
            return ret;
        ret += 0x10;
        i++;
        q += 0xF0;
    } while (i < 2);

    return 0xFF;
}
