#include "common.h"

extern int _putchar(int);
extern int _putchar_flash(void); /* PROTO: puts passes through the final register, unused by callers. */

int puts(const char *s)
{
    signed char c;

    if (s == 0)
        s = "<NULL>";

    while ((c = *s++) != 0)
        _putchar(c);

    return _putchar_flash();
}
