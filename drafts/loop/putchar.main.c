/* deepseek/deepseek-v4.1-flash-1214, round 4 of 7: 67 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"

extern volatile int D_80193108;
extern int D_8019310C;
extern signed char D_80193079[];
extern char D_801CB650[];
extern void _putchar(int);
extern int write(int, char *, int);

void putchar(signed char c)
{
    if (c == '\t') {
        do {
            _putchar(' ');
        } while (D_80193108 & 7);
        goto flush;
    }
    if (c == '\n') {
        _putchar('\r');
        D_80193108 = 0;
    } else {
        if (D_80193079[(unsigned char)c] & 0x97)
            D_80193108 = D_80193108 + 1;
    }
    if (D_8019310C >= 0x20) {
        write(1, D_801CB650, D_8019310C);
        D_8019310C = 0;
    }
    D_801CB650[D_8019310C] = c;
    D_8019310C++;
flush:
    if (D_8019310C > 0) {
        write(1, D_801CB650, D_8019310C);
        D_8019310C = 0;
    }
}
