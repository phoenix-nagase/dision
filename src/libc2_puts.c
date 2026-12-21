#include "common.h"
#include "psyq/stdio.h"

extern void _putchar(signed char);
extern void _putchar_flash(void);

void puts(const char *s)
{
    signed char c;

    if (s == 0)
        s = "<NULL>";

    while ((c = *s++) != 0)
        _putchar(c);

    _putchar_flash();
}
