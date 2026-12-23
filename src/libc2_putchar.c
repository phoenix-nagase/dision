#include "common.h"
#include "psyq/ctype.h"
#include "psyq/libapi.h"
#include "psyq/stdio.h"

int consoleColumn = 0;
int consolePending = 0;
extern char consoleBuffer[32];

inline void _putchar(int value)
{
    signed char c = value;
    switch (c) {
    case '\n':
        _putchar('\r');
        consoleColumn = 0;
        break;
    case '\t':
        do {
            _putchar(' ');
        } while (consoleColumn & 7);
        return;
    default:
        if (((signed char *)asciiFlags)[(unsigned char)c] & 0x97)
            consoleColumn++;
        break;
    }
    if (consolePending >= 32) {
        write(1, consoleBuffer, consolePending);
        consolePending = 0;
    }
    consoleBuffer[consolePending++] = c;
}

inline void _putchar_flash(void)
{
    if (consolePending > 0) {
        write(1, consoleBuffer, consolePending);
        consolePending = 0;
    }
}

void putchar(int c)
{
    _putchar(c);
    _putchar_flash();
}
