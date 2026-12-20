#include "common.h"

extern unsigned char D_800BCA55[];

int toupper(int c)
{
    signed char x = c;
    if (D_800BCA55[(unsigned char)x] & 2)
        x = c - 0x20;
    return x;
}

int tolower(int c)
{
    signed char x = c;
    if (D_800BCA55[(unsigned char)x] & 1)
        x = c + 0x20;
    return x;
}
