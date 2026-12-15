/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: 2 word(s) differ */
#include "common.h"

extern char D_80122FD8[];
extern int _putchar(int);
extern int _putchar_flash(void);

void puts(char *s)
{
    char *p;
    signed char c;

    p = s;
    if (p == 0)
        p = D_80122FD8;

    while ((c = *p++) != 0) {
        _putchar(c);
    }

    _putchar_flash();
}
