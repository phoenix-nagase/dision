#include "common.h"
#include "psyq/ctype.h"

int toupper(int c)
{
    signed char x = c;
    if (asciiFlags[(unsigned char)x] & ASCII_LOWER)
        x = c - 0x20;
    return x;
}

int tolower(int c)
{
    signed char x = c;
    if (asciiFlags[(unsigned char)x] & ASCII_UPPER)
        x = c + 0x20;
    return x;
}
