/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 5 word(s) differ */
#include "common.h"

int _padGetActSize(u8 *p)
{
    int a;
    int b;
    int c;

    a = p[0xE3];
    b = p[0xE9];
    c = *(int *)(p + 0xEC);

    return (((a + 1) >> 1) << 2) + (((b * 5 + 3) & 0xFFC) + 4) + c;
}
