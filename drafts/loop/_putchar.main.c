/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 252, built 248 (60 word(s) differ word by word) */
#include "common.h"

extern int D_80193108;
extern int D_8019310C;
extern char D_80193079[];
extern char D_801CB650[];
extern int write();

void _putchar(int c)
{
    if ((char)c == '\t') {
        do {
            _putchar(' ');
        } while (D_80193108 & 7);
        return;
    }
    if ((char)c == '\n') {
        _putchar('\r');
        D_80193108 = 0;
    } else {
        if (D_80193079[(unsigned char)c] & 0x97)
            D_80193108++;
    }
    if (D_8019310C >= 0x20) {
        write(1, D_801CB650, D_8019310C);
        D_8019310C = 0;
    }
    D_801CB650[D_8019310C] = c;
    D_8019310C++;
}
