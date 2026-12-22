#include "common.h"
#include "psyq/libapi.h"
#include "psyq/stdio.h"

extern int D_800BCAE4, D_800BCAE8;
extern unsigned char D_800BCA55[];
extern char consoleBuffer[32];

inline void _putchar(int value)
{
    signed char c = value;
    switch (c) {
    case '\n':
        _putchar('\r');
        D_800BCAE4 = 0;
        break;
    case '\t':
        do {
            _putchar(' ');
        } while (D_800BCAE4 & 7);
        return;
    default:
        if (((signed char *)D_800BCA55)[(unsigned char)c] & 0x97)
            D_800BCAE4++;
        break;
    }
    if (D_800BCAE8 >= 32) {
        write(1, consoleBuffer, D_800BCAE8);
        D_800BCAE8 = 0;
    }
    consoleBuffer[D_800BCAE8++] = c;
}

inline void _putchar_flash(void)
{
    if (D_800BCAE8 > 0) {
        write(1, consoleBuffer, D_800BCAE8);
        D_800BCAE8 = 0;
    }
}

void putchar(int c)
{
    _putchar(c);
    _putchar_flash();
}
