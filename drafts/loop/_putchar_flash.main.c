/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 60, built 64 (15 word(s) differ word by word) */
#include "common.h"

extern int D_8019310C;
extern char D_801CB650[];

void _putchar_flash(void)
{
    if (D_8019310C > 0) {
        write(1, D_801CB650, D_8019310C);
        D_8019310C = 0;
    }
}
