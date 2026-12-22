#include "common.h"
#include "psyq/libapi.h"
#include "psyq/stdio.h"

extern int D_80193108, D_8019310C;
extern unsigned char D_80193079[];
extern char consoleBuffer[32];

inline void _putchar(int value)
{
    signed char c = value;
    switch (c) {
    case '\n':
        _putchar('\r');
        D_80193108 = 0;
        break;
    case '\t':
        do {
            _putchar(' ');
        } while (D_80193108 & 7);
        return;
    default:
        if (((signed char *)D_80193079)[(unsigned char)c] & 0x97)
            D_80193108++;
        break;
    }
    if (D_8019310C >= 32) {
        write(1, consoleBuffer, D_8019310C);
        D_8019310C = 0;
    }
    consoleBuffer[D_8019310C++] = c;
}

inline void _putchar_flash(void)
{
    if (D_8019310C > 0) {
        write(1, consoleBuffer, D_8019310C);
        D_8019310C = 0;
    }
}

void putchar(int c)
{
    _putchar(c);
    _putchar_flash();
}
