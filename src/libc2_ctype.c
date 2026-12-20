#include "common.h"

extern unsigned char D_80193079[];

int toupper(int c)
{
    signed char x = c;
    if (D_80193079[(unsigned char)x] & 2)
        x = c - 0x20;
    return x;
}

int tolower(int c)
{
    signed char x = c;
    if (D_80193079[(unsigned char)x] & 1)
        x = c + 0x20;
    return x;
}
