/* deepseek/deepseek-v4.1-flash-1214, round 3 of 6: 7 word(s) differ */
#include "common.h"

extern unsigned char D_80193079[];

int tolower(int c)
{
    int r = c;
    if (D_80193079[(unsigned char)r] & 1)
        r = c + 0x20;
    return (signed char)r;
}
