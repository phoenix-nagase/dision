/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: 7 word(s) differ */
#include "common.h"

extern unsigned char D_80193079[];

int toupper(int c)
{
    int x = c;
    int i = x & 0xFF;
    if (D_80193079[i] & 2)
        x = c - 0x20;
    return (signed char)x;
}
